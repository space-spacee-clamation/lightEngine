# Phase 0 任务清单：地基与最小心跳

> **Phase 0 最终交付标准**：运行 `Sandbox.exe` 弹出窗口，标题/日志实时显示帧率与 `deltaTime`，支持关闭与窗口缩放，关闭时按严格逆序干净释放所有子系统，零警告、零内存/句柄泄漏。
> **架构护栏**：本阶段不做多线程、不做内存分配器、不做复杂事件总线、不做 ImGui。

---

## Slice 0：工程与开发环境搭建（已完成）
- [x] 确定技术栈：C++20 + Lua 5.4 (sol2) + OpenGL 4.6 (DSA)
- [x] 定位 MSVC 2022 + Ninja 工具链并配置 `CMakePresets.json`、`tools/build.ps1`
- [x] 配置 VS Code 一键构建（`Ctrl+Shift+B`）与 F5 调试（`.vscode/*`）
- [x] 通过 `FetchContent` 接入 `spdlog`、`GLFW`、`GLM`、`GLAD (GL 4.6 Core)`
- [x] 验证静态库 `LightEngine` 与可执行程序 `Sandbox` 零警告编译并跑通冒烟测试
- [x] 做一次初始基线提交并关联远程仓库（`https://github.com/space-spacee-clamation/lightEngine.git`）

---

## Slice 1：Core — 日志与 Fail-Fast 断言（已完成）
- [x] 设计并实现 `Core/Log.h` & `Core/Log.cpp`（双通道 `System` / `Game` + 显式 `Init` / `Shutdown` + 返回引用零拷贝）
- [x] 设计并实现 `Core/Assert.h`（`LE_ASSERT` + `__debugbreak()` + 源码位置打印）
- [x] 在 `Sandbox` 中验证日志输出与断言编译运行通过
- [x] 完成 AI Code Review 并提交 Git

---

## Slice 2：Platform — Window 封装与 OpenGL 4.6 上下文（已完成）
- [x] 设计 `Platform/Window.h` 接口（`WindowInfo`、宽高/活跃查询、`PollEvents`、`SwapBuffers`、`Clear`）
- [x] 选定依赖隐藏方式（**前向声明 `struct GLFWwindow;`**），确保 `Window.h` 中**零 `#include <GLFW/glfw3.h>`**
- [x] 在 `Platform/Window.cpp` 中实现 GLFW 初始化、OpenGL 4.6 Core Profile 创建、GLAD 加载、运行时致命错误处理与窗口缩放回调
- [x] 打印显卡驱动信息（Vendor / Renderer / OpenGL Version）并设置清屏颜色验证画面
- [x] 开启 OpenGL 4.6 Debug Callback（`glDebugMessageCallback`），让驱动错误自动路由到 `LE_CORE_*`
- [x] 完成 AI Code Review（Debug + Release 双配置零警告）并提交 Git

---

## Slice 3：Core/Time 与 Application 显式生命周期主循环（进行中）
- [x] 实现高精度硬件时钟门面 `Core/Time.h` & `Time.cpp`（基于 `std::chrono::steady_clock`，`friend class Application;` 锁死写权限，提供未钳制的 `GetRawDeltaTime()` 与 `GetTime()`，双配置零警告编译通过）
- [ ] 实现 `Core/Application.h` & `Application.cpp`：
  - 严格对称的 `Init() -> Run() -> Shutdown()`
  - 统一管理子系统初始化与逆序销毁（`Log -> Time -> Window -> ... -> ~Window -> ~Time -> ~Log`）
  - 主循环框架：计时 → `dt` 上限钳制 → `OnUpdate(dt)` → 清屏与 `SwapBuffers` → `PollEvents`
  - 防止调试断点回来时 `dt` 爆炸（`dt` 上限钳制 Clamping 留在 `Application` 策略层）
- [ ] 清理占位文件 `Version.h` / `Version.cpp`
- [ ] 完成 AI Code Review，更新 `docs/PROGRESS.md`，宣告 **Phase 0 毕业**！
