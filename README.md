# 快应用动画

CH-QUICK-001/002，Figma 80:1281。开启动画与关闭动画独立保存。
Cube 提供偏好与开关页面，宿主负责合并生命周期事件、原生过渡和资源回收。

构建目标为 `p67-3.101.043` 和 `p67-4.103.053`。对应 Core 适配器先播放图标启动动画，等待内容首帧后淡出。
退出前截图，回到桌面后播放原生退出动画。重复打开、深链接透传、停用恢复和
延迟释放由主仓状态机及编译 ARM 回调测试覆盖。Mirage 实际渲染和真机稳定性待复测。

Apache-2.0，使用公开的 `sdk/include/cube_development.h` 可选尾表。
主机检查命令如下。

```sh
clang -Wall -Wextra -Werror -I../../sdk/include tests.c -o /tmp/quick_app_animation
/tmp/quick_app_animation
```
