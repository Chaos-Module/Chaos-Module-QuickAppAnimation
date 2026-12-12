/* SPDX-License-Identifier: Apache-2.0 */
#include "src/main.c"
#include <assert.h>
#include <string.h>
static uint8_t saved[512];
static uint32_t length, rows;
static int fail;
static int32_t load(uint32_t o, uint8_t *out, uint32_t n) {
  assert(o == 7);
  if (!length)
    return -2;
  if (length > n)
    return -28;
  memcpy(out, saved, length);
  return length;
}
static int32_t save(uint32_t o, const uint8_t *in, uint32_t n) {
  assert(o == 7 && n <= 512);
  if (fail)
    return -5;
  memcpy(saved, in, n);
  length = n;
  return 0;
}
static void redraw(uint32_t o) { assert(o == 7); }
static int32_t layout(uint32_t o, int32_t x, uint32_t y) {
  assert(o == 7 && x >= -24 && x <= 24 && y <= 64);
  return 0;
}
static uint32_t row(uint32_t p, const char *t, const char *v, uint32_t a,
                    uint32_t f) {
  (void)p;
  (void)t;
  (void)v;
  (void)a;
  (void)f;
  return ++rows;
}
static cube_development_host h;
static cube_preference_ui_v1 ui;
static cube_ui_v1 *view;
static cube_host_v1 *setup(void) {
  cube_settings_host_v1 *s = &h.base.input.terminal.settings;
  s->read_config = load;
  s->write_config = save;
  cube_host_v1 *b = &s->display.calendar.host;
  b->owner = 7;
  b->abi = 1;
  b->redraw = redraw;
  assert(cube_plugin.activate(b) < 0);
  b->size = sizeof(h);
  cube_page_layout_ui_v1 *l =
      &ui.candidates.navigation.list.controls.input.chinese.keyboard.layout;
  l->configure_page = layout;
  view = &l->file.file.directory.ui;
  view->size = sizeof(ui);
  view->owner = 7;
  view->abi = 1;
  view->row = row;
  return b;
}
static uint32_t (*notify)(uint32_t, uint32_t, uint32_t);
static int32_t subscribe(uint32_t o,
                         uint32_t (*f)(uint32_t, uint32_t, uint32_t)) {
  assert(o == 7);
  notify = f;
  return 0;
}
int main(void) {
  cube_host_v1 *b = setup();
  h.transitions = subscribe;
  assert(!activate(b) && !render(0, view) && rows == 2 && !notify);
  fail = 1;
  assert(!event(0, 1) && error && !notify && !mask);
  fail = 0;
  assert(!event(0, 1) && notify && notify(1, 1, 0xfffffff0) == 200);
  assert(notify(1, 1, 3) == 200 && !notify(1, 2, 6));
  assert(!event(0, 2) && notify(1, 2, 7) == 200 && notify(2, 2, 8) == 200);
  assert(!event(0, 1) && !notify(1, 1, 9) && notify(1, 2, 10) == 200);
  assert(!deactivate() && !notify && !activate(b) && mask == 2);
  assert(!event(0, 2) && !notify && !deactivate());
}
