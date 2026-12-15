# LightEngine 开发进度与会话日志

> 每次开启新会话时，AI 会先阅读本文件以快速恢复上下文。
> 每完成一个里程碑小切片，请在这里记录：**完成了什么、学到了什么系统编程思想、下一步要做什么、有哪些待确认决策**。

---

## 当前状态总览

- **当前阶段**：`Phase 0 · Slice 3 - Core/Time 与 Application 显式生命周期主循环`（进行中：`微步 1 Core/Time` 已完成并双配置零警告编译通过；下一步推进 `微步 2 Application`）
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

### 2026-12-15（晚）— 推进 Phase 0 · Slice 3（Core/Time 系统架构设计与落地）
- **完成内容**：
  - 从第一性原理梳理了游戏引擎**三层时间数据流模型**（Layer 1 硬件单调时钟测量 → Layer 2 主循环策略与固定步长累加器 → Layer 3 只消费 `dt` 的物理/动画/场景定时调度器），明确未来“注册定时回调”的 `TimerManager` 必须归属 `Scene` 层而非全局 `Core/Time`。
  - 拍板采用**全局只读静态门面 `Core/Time` + 严格机制与策略分离**方案：对外只暴露原始硬件时间 `GetRawDeltaTime()` 与 `GetTime()`，不做业务级 `dt` 钳制（将钳制策略明确留给 `Application`）；将 `Init()` / `Reset()` / `Tick()` 锁进 `private:` 并通过前向声明 + `friend class Application;` 限定写入权限。
  - 亲手实现 `engine/include/LightEngine/Core/Time.h` 与 `engine/src/Core/Time.cpp`（隐藏 `<chrono>` 到 `.cpp` 匿名命名空间、基于 `std::chrono::steady_clock` 存整数 `TimePoint` 先相减再转浮点、`s_Initialized` 配合 `LE_ASSERT` 做 Fail-Fast 检查）。
  - 将 `src/Core/Time.cpp` 接入 `engine/CMakeLists.txt`，验证 **Debug + Release 双配置 0 警告编译通过**。
- **学习收获**：
  - 理解了游戏引擎中**单一权威时间源 + 向下分发 `dt`**的价值，以及物理 `FixedUpdate`（**固定步长累加器 Fixed Timestep Accumulator** 与 **死亡螺旋 Spiral of Death**）如何与渲染帧解耦。
  - 厘清了为什么不能把 Gameplay 定时回调塞进全局 `Core/Time`（4 大雷区：切场景野指针 Use-After-Free、暂停与编辑器冲突、帧内执行时序失控与重入迭代器失效、静态析构顺序崩溃）。
  - 掌握了 C++ `<chrono>` 核心三要素（`steady_clock` vs `system_clock`、`time_point`、`duration`）、**“存 64 位整数时刻，先相减再转浮点”**防止 IEEE 754 精度坍塌的铁律，以及 C++20 日历/时区 API（`zoned_time`、`year_month_day`、`hh_mm_ss`）。
  - 掌握了 C++ `friend` 权限控制（单向性、不可传递、**不可继承**——子类 `SandboxApp` 无法越权调用 `Time` 私有方法）、`using` / `constexpr` 替代 `#define`，以及值类型 `TimePoint` 与指针 `nullptr` 的语义区别。
- **下一步计划**：
  - *(可选顺手微调 `Core/Time`)*：`GetTime()` 返回值升级为 `double`、`Reset()` 补 `LE_ASSERT(s_Initialized, ...)`、补齐对称 `Shutdown()`、`Tick()` 缓存 `s_RawDeltaTime`、类型别名去全大写宏风格。
  - 开启 **Slice 3 · 微步 2**：从系统设计视角对齐并亲手实现 `Core/Application`（显式 `Init -> Run -> Shutdown`、子系统严格逆序销毁、主循环 `dt` 上限钳制与 `OnUpdate(float dt)` 控制反转边界，顺便决定是否收紧 `Log::Init/Shutdown` 权限）。
  - 开启 **Slice 3 · 微步 3**：重构 `sandbox/src/main.cpp`，清理占位 `Version.h/cpp`，完成 Phase 0 毕业验收。

### 2026-12-15 — 完成 Phase 0 · Slice 2（Platform/Window 完整闭环、缩放回调与 OpenGL 4.6 可观测性）
- **完成内容**：
  - 补齐 `Window.h` / `Window.cpp` 全部核心方法：`IsActive`、`GetWidth`、`GetHeight`（全补 `const` 限定符）、`PollEvents`、`SwapBuffers`、`Clear`，并将 `src/Platform/Window.cpp` 加入 `engine/CMakeLists.txt`。
  - 亲手实现 GLFW 窗口缩放回调桥接：`glfwSetWindowUserPointer(m_Handle, this)` + `private static Window::OnBufferSizeChange` + `glfwSetFramebufferSizeCallback`，同步高 DPI 真实像素尺寸与 `glViewport`（附带最小化 `0x0` 保护）。
  - 接入启动时本机 GPU 信息打印（`GL_VENDOR` / `GL_RENDERER` / `GL_VERSION`）与 Debug 模式下的 OpenGL 4.6 同步调试回调（`glDebugMessageCallback` 分流到 `LE_CORE_*`，过滤 `NOTIFICATION`）。
  - 在 `sandbox/src/main.cpp` 用独立局部作用域 `{ ... }` 保证 `~Window()` 先于 `Log::Shutdown()` 执行，成功弹出并运行首个 OpenGL 4.6 窗口。
  - 根据 Release 构建实测捕获的 `C4189` 警告，将 `glfwInit` / `glfwCreateWindow` / `gladLoadGLLoader` 等关键外部依赖初始化检查升级为 Release 同样生效的运行时致命检查（`LE_CORE_CRITICAL` + 清理 + `std::abort()`），实现 **Debug + Release 双配置 0 警告**，完成 Code Review 并提交 Git。
- **学习收获**：
  - 理解了 C++ **Const-Correctness**（成员函数尾部 `const` 修饰隐藏 `this` 指针及其对上层 `const T&` 的传染性）。
  - 踩坑并彻底掌握了 **Most Vexing Parse** 与 **C++17 强制复制消除（Guaranteed Copy Elision）**。
  - 彻底打通了 **C 回调函数对接 C++ 对象的经典 UserPointer 桥接模式**（为什么非静态成员函数指针 `void (Window::*)(...)` 无法直接传给 C 回调、为什么需要 `static` 成员函数 + `void*` 寄存与 `static_cast` 还原，以及为什么这进一步证明了 `Window` 必须禁用移动语义）。
  - 亲身验证了 **Assert（抓逻辑 Bug，Release 裁剪）与运行时致命错误处理（外部环境/硬件初始化失败，Release 必须保留）** 的工程边界。
- **下一步计划**：
  - 开启 **Phase 0 · Slice 3**：设计并亲手实现 `Core/Timer`（单调时钟高精度计时）与 `Application`（显式 `Init -> Run -> Shutdown` 主循环 + `dt` 钳制），清理占位 `Version` 文件，宣告 **Phase 0 毕业**！

### 2026-12-13（晚）— 推进 Phase 0 · Slice 2（Platform/Window 设计与 OpenGL 4.6 初始化主干）
- **完成内容**：
  - 修复 `engine/include/LightEngine/Core/Assert.h` 遗留的 2 处细节（`#condition` 与 Release 分支宏名 `LE_ASSERT`）。
  - 升级 `AGENTS.md` 导师协作协议：明确“禁止以教学/示例名义变相代写”与“用户先设计、AI 后挑刺”的节奏。
  - 完成 `Platform/Window` 的架构边界讨论与接口设计，拍板采用**前向声明 `struct GLFWwindow;`** 守住编译期防火墙，并明确 `Window` 仅承担“窗口 + 纯呈现（Presentation）”、绝不反向依赖 `Renderer`、在 Phase 0 避免过早拆分 `GraphicsContext`。
  - 创建 `engine/include/LightEngine/Platform/Window.h` 与 `engine/src/Platform/Window.cpp`，亲手实现了 `Window` 构造函数（GLFW 引用计数初始化、OpenGL 4.6 Core + Debug Context Hint、创建窗口、绑定上下文、加载 GLAD、开启 VSync、初始 `glViewport`）和对称析构函数（`glfwDestroyWindow` + 计数归零 `glfwTerminate`）。
- **学习收获**：
  - 理解了编译期边界防火墙（前向声明 vs Pimpl、`std::unique_ptr<Impl>` 与不完整类型析构原理）。
  - 掌握了 C++ 拷贝/移动语义与 Rule of Five（`= delete`）、`explicit` 防隐式转换、成员初始化列表 `: m_info(info)`、结构体 `const` 字段导致不可赋值的原因、以及 `std::string::c_str()` 跨 C API 零拷贝传参。
  - 理解了 GLFW / GLAD / OpenGL 4.6 三者分工、双缓冲呈现（Presentation）与渲染器（Renderer）的架构边界、`glfwPollEvents` 操作系统消息队列模型，以及 `glfwInit` / `glfwTerminate` 成对生命周期管理。
- **下一步计划**：
  - 顺手修完 `Window.h` / `Window.cpp` 几处小细节（getter 加 `const`、`m_Handle = nullptr;`、`GLFWErrorCallback` 用 `LE_CORE_ERR`）。
  - 补齐 `Window.cpp` 剩余 6 个短方法，加入 `engine/CMakeLists.txt` 并在 `sandbox/src/main.cpp` 中编译弹出第一个带背景色的窗口。
  - 接入窗口缩放回调、GPU 信息打印与 OpenGL 4.6 Debug Callback，完成 Slice 2 Code Review。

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
