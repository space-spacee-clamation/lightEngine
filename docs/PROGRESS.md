# LightEngine 开发进度与会话日志

> 每次开启新会话时，AI 会先阅读本文件以快速恢复上下文。
> 每完成一个里程碑小切片，请在这里记录：**完成了什么、学到了什么系统编程思想、下一步要做什么、有哪些待确认决策**。

---

## 当前状态总览

- **当前阶段**：`Phase 0 · Slice 2 - Platform/Window 封装与 OpenGL 4.6 上下文`（Slice 1 已完成并推送）
- **语言与脚本**：`C++20` + `Lua 5.4 (sol2)`
- **图形 API 选型**：**已拍板 — OpenGL 4.6 (DSA) 起步**（后续在 RHI 稳定后可扩展 Vulkan 后端）
- **编译器工具链**：**已就绪并验证通过** — MSVC 19.38 (`O:\VS`) + CMake 4.0 + Ninja + VS Code 一键编译/F5 调试

---

## 待拍板的前置决策

1. [x] **图形 API 起步路线**：已确定使用 **OpenGL 4.6 (DSA)** 起步，引擎用 C++20，脚本用 Lua。
2. [x] **C++20 编译环境**：已定位 `O:\VS` 下的 MSVC 2022 + Ninja，配置好 `CMakePresets.json`、`tools/build.ps1` 与 `.vscode/*`。
3. [x] **Git 仓库初始化 & Phase 0 工程骨架**：已初始化 git、关联远端 `https://github.com/space-spacee-clamation/lightEngine.git`，验证 `spdlog` / `GLFW` / `GLM` / `GLAD (OpenGL 4.6 Core)` 编译运行通过。

---

## 会话日志

### 2026-12-13 — 完成 Phase 0 · Slice 1（Core/Log 与 Core/Assert）
- **完成内容**：
  - 用户亲手实现了双通道日志系统 `engine/include/LightEngine/Core/Log.h` & `engine/src/Core/Log.cpp`（`System` / `Game` 双通道、显式 `Init` / `Shutdown`、`spdlog::logger&` 零拷贝访问器、匿名命名空间格式模板、`<cassert>` 防呆检查）。
  - 用户亲手实现了断言头文件 `engine/include/LightEngine/Core/Assert.h`（跨编译器 `LE_DEBUGBREAK()`、Debug/Release 条件编译、`do { ... } while (false)` 宏封装）。
  - 在 `sandbox/src/main.cpp` 中完成编译与运行验证（零警告）。
- **学习收获**：
  - 理解了 CMake Target 与 `PUBLIC` / `PRIVATE` / `INTERFACE` 依赖防火墙机制。
  - 理解了 `unique_ptr` / `shared_ptr` / `weak_ptr` 所有权语义、引用计数开销与 `spdlog` 全局注册表释放细节。
  - 掌握了 C++ 头文件/源文件规范、`= delete`、可变参数宏 `__VA_ARGS__` 与 `#ifdef` 条件编译。
- **下一步计划**：
  - 开新会话先顺手修复 `Assert.h` 的 2 处 10 秒小细节（`#condition` 与 Release 分支宏名 `LE_ASSERT`）。
  - 正式进入 **Phase 0 · Slice 2**：对齐并实现 `Platform/Window` 封装（隐藏 GLFW）与 OpenGL 4.6 上下文 + Debug Callback。

### 2026-12-12 — 项目启动与架构文档初始化
- **完成内容**：
  - 建立了 `AGENTS.md`（AI 导师协作协议：严禁代写核心引擎代码、以系统编程思维教学和 Code Review 为核心、AI 代劳环境配置与构建脚手架）。
  - 建立了完整的设计文档库：
    - `docs/ARCHITECTURE.md`（分层架构、主循环数据流、Custom Render Pipeline / ECS / Lua 蓝图）
    - `docs/TECH_STACK.md`（C++20 技术栈与“自写 vs 用库”划分、本机环境检测结果）
    - `docs/SYSTEMS_THINKING_GUIDE.md`（游戏引擎系统编程 8 大思维转变手册）
    - `docs/ROADMAP.md`（Phase 0 ~ Phase 7 垂直切片路线图）
- **下一步计划**：
  - 和用户确认：图形 API 起步选择 & 本地编译器情况。
  - 由 AI 协助配好 CMake + C++20 编译器 + GLFW + spdlog 空白工程骨架。
  - 启动 **Phase 0 第一个编码任务**：设计并亲手实现 `Core` 的日志、断言（`LE_ASSERT`）和 `Window` / `Application` 生命周期闭环。
