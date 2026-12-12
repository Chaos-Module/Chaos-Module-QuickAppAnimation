/* SPDX-License-Identifier: Apache-2.0 */
#include "cube_development.h"
static const cube_development_host *api;
static const cube_host_v1 *host;
static int error;
#define config (api->base.input.terminal.settings)
static void status_row(const cube_ui_v1 *ui) {
  if (error)
    ui->row(ui->parent, "操作失败", "请检查设置后重试", 0, CUBE_ROW_INFO);
}
static uint8_t mask;
static uint32_t last_app, last_event, last_time;
static uint32_t transition(uint32_t app, uint32_t kind, uint32_t now) {
  if (!host || !app || (kind != 1 && kind != 2))
    return 0;
  if (app == last_app && kind == last_event && now - last_time < 240)
    return 0;
  last_app = app;
  last_event = kind;
  last_time = now;
  return mask & kind ? 200 : 0;
}
static int32_t activate(const cube_host_v1 *h) {
  api = cube_dev(h);
  if (!api || !api->transitions)
    return -71;
  int n = config.read_config(h->owner, &mask, 1);
  if (n == -2)
    mask = 0;
  else if (n != 1 || mask > 3)
    return -22;
  host = h;
  error = 0;
  last_event = 0;
  if (mask && api->transitions(h->owner, transition)) {
    host = NULL;
    return -16;
  }
  return 0;
}
static int32_t deactivate(void) {
  if (host && mask && api->transitions(host->owner, NULL))
    return -16;
  host = NULL;
  return 0;
}
static const char *title(uint32_t p) { return p ? NULL : "快应用动画"; }
static int32_t render(uint32_t p, const cube_ui_v1 *u) {
  if (!host || p || cube_layout(u, host->owner, 2, 2))
    return -22;
  u->row(u->parent, "开启动画", NULL, 1,
         CUBE_ROW_SWITCH | (mask & 1 ? CUBE_ROW_CHECKED : 0));
  u->row(u->parent, "关闭动画", NULL, 2,
         CUBE_ROW_SWITCH | (mask & 2 ? CUBE_ROW_CHECKED : 0));
  status_row(u);
  return 0;
}
static int32_t event(uint32_t p, uint32_t a) {
  if (!host || p || (a != 1 && a != 2))
    return -22;
  uint8_t next = mask ^ a;
  int change = !next || !mask;
  error = change ? api->transitions(host->owner, next ? transition : NULL) : 0;
  if (!error) {
    error = config.write_config(host->owner, &next, 1);
    if (error && change)
      api->transitions(host->owner, mask ? transition : NULL);
    if (!error) {
      mask = next;
      last_event = 0;
    }
  }
  host->redraw(host->owner);
  return 0;
}
const cube_plugin_v1 cube_plugin = {sizeof(cube_plugin_v1),
                                    CUBE_DESCRIPTOR_MAGIC,
                                    1,
                                    "quick_app_animation",
                                    1,
                                    activate,
                                    deactivate,
                                    title,
                                    render,
                                    event};
