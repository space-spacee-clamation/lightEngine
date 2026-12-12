# 当前进行中任务（Current Focus）

> **每次打开 VS Code / 开启新会话，先看这一页！**
> 目标：保持每次只推进 **1 个 30~90 分钟可完成的微切片**，写完 → 自测 → AI Code Review → Git Commit → 勾选完成。

---

## 当前阶段：`Phase 0 · Slice 1` — Core 日志与断言系统

- **状态**：`待动手实现`（设计与架构已对齐）
- **所属里程碑**：见 [PHASE_0.md](PHASE_0.md)

### 任务清单
- [ ] 创建 `engine/include/LightEngine/Core/Log.h`
  - 声明 `Log::Init()`、`Log::Shutdown()`
  - 提供 `GetCoreLogger()`、`GetClientLogger()`（基于 `spdlog`）
  - 定义引擎内部日志宏：`LE_CORE_TRACE / INFO / WARN / ERROR / CRITICAL`
  - 定义上层应用日志宏：`LE_TRACE / INFO / WARN / ERROR / CRITICAL`
- [ ] 创建 `engine/src/Core/Log.cpp`
  - 实现 `Log::Init()`：配置带颜色和时间戳的输出格式，初始化 `Core` 与 `Client` 双通道，设级别为 `trace`
  - 实现 `Log::Shutdown()`：显式置空释放两个 logger 指针
- [ ] 创建 `engine/include/LightEngine/Core/Assert.h`
  - 定义平台断点宏 `LE_DEBUGBREAK()`（MSVC 下使用 `__debugbreak()`）
  - 定义 `LE_ASSERT(condition, ...)`（使用 `do { ... } while (false)` 包裹，失败时打印 `#condition`、`__FILE__`、`__LINE__` 与自定义消息并触发断点）
  - 支持 Debug 启用、Release 关闭（例如基于 `#ifndef NDEBUG` 或 CMake 宏）
- [ ] 更新 `engine/CMakeLists.txt`：将 `src/Core/Log.cpp` 加入 `LightEngine` 源文件列表
- [ ] 更新 `sandbox/src/main.cpp`：调用 `Log::Init()` → 测试各级别日志宏 → 故意触发一次 `LE_ASSERT` 验证 VS Code F5 断点停在出事行 → 注释掉失败断言 → `Log::Shutdown()`

### 完成标准（Definition of Done）
1. 按 `Ctrl+Shift+B` **零警告**编译通过。
2. 运行 `Sandbox.exe` 能清晰看到区分 `LIGHT`（Core）和 `APP`（Client）颜色格式的日志输出。
3. 触发 `LE_ASSERT(false, "...")` 时打印精确的文件/行号/表达式，并在 F5 调试下准确中断。
4. 通过 AI Code Review 后，做一次干净的 Git Commit（例如 `feat(core): add Log and LE_ASSERT`）。

### 本切片重点修炼的系统思维
- **显式生命周期**：为什么必须有对称的 `Log::Init()` / `Log::Shutdown()`，而不是隐式局部 `static` 单例？
- **Fail-Fast 原则**：哪些情况该用 `LE_ASSERT` 直接炸停，哪些情况该打 `LE_ERROR` 并优雅恢复？
- **头文件最小依赖**：`Assert.h` 与 `Log.h` 避免引入无关头文件，防止编译时间雪球越滚越大。

---

## 下一个待解锁切片
- `Phase 0 · Slice 2`：`Platform/Window`（用 Pimpl 或前向声明隔离 GLFW，创建窗口并初始化 OpenGL 4.6 上下文）
