# 当前进行中任务（Current Focus）

> **每次打开 VS Code / 开启新会话，先看这一页！**
> 目标：保持每次只推进 **1 个 30~90 分钟可完成的微切片**，写完 → 自测 → AI Code Review → Git Commit → 勾选完成。

---

## 当前阶段：`Phase 0 · Slice 3` — `Core/Time` 与 `Application` 显式生命周期主循环

- **状态**：`进行中（微步 1 Core/Time 已完成并双配置零警告编译通过；下一步启动微步 2 Application 主循环！）`
- **所属里程碑**：见 [PHASE_0.md](PHASE_0.md)

### 任务清单
- [x] **微步 1 — 高精度硬件时钟门面 `Core/Time`**：
  - [x] 梳理引擎三层时间数据流模型（硬件时钟测量 → 主循环策略与固定步长累加器 → 上层消费 `dt`），明确定时回调注册表属于未来 `Scene` 层而非全局 `Core/Time`
  - [x] 拍板 `Core/Time` 架构边界：全局只读静态门面 + `private` + `friend class Application;` 锁死写权限，严格分离机制与策略（`GetRawDeltaTime()` 只给原始硬件耗时，钳制策略交由 `Application`）
  - [x] 实现 `engine/include/LightEngine/Core/Time.h` 与 `engine/src/Core/Time.cpp`（基于 `std::chrono::steady_clock`、`s_Initialized` Fail-Fast 断言、`using` 类型别名），接入 `engine/CMakeLists.txt` 并通过 Debug + Release 零警告编译
  - [ ] *(下次顺手微调，可选)*：`GetTime()` 升级为 `double` 防长时运行精度漂移、补齐 `Shutdown()` 对称契约与 `Reset()` 的 `LE_ASSERT(s_Initialized, ...)`、`Tick()` 缓存 `s_RawDeltaTime`、类型别名去全大写宏风格
- [ ] **微步 2 — `Application` 显式生命周期与主循环**：
  - [ ] 与 AI 对齐 `Core/Application.h` 接口契约与分层边界（`Init() -> Run() -> Shutdown()`，谁拥有 `Window`？`Sandbox` 如何把业务更新钩子 `OnUpdate(float dt)` 挂进引擎主循环？是否顺手收紧 `Log::Init/Shutdown` 权限？）
  - [ ] 实现 `engine/include/LightEngine/Core/Application.h` 与 `engine/src/Core/Application.cpp`：
    - [ ] 显式初始化与严格对称逆序销毁（`Log -> Time -> Window -> ... -> ~Window -> Time::Shutdown -> Log::Shutdown`）
    - [ ] 主循环框架：`Time::Tick()` + `Application` 层 `dt` 上限钳制 → `OnUpdate(dt)` → 清屏与 `SwapBuffers` → `PollEvents`
    - [ ] 定期输出 FPS / 帧耗时统计（控制台日志或窗口标题）
- [ ] **微步 3 — Phase 0 毕业收尾**：
  - [ ] 重构 `sandbox/src/main.cpp` 使用 `Application` 骨架
  - [ ] 清理 Phase 0 初期的占位文件 `Version.h` / `Version.cpp`（并同步 `engine/CMakeLists.txt`）
  - [ ] Debug + Release 双配置零警告编译、运行验证与 AI Code Review
  - [ ] 更新 `docs/PROGRESS.md` 并提交 Git，宣告 **Phase 0 毕业**！

### 完成标准（Definition of Done）
1. 运行 `Sandbox.exe` 弹出窗口，日志（或标题）稳定输出 FPS 与 `deltaTime`，拖拽缩放与最小化流畅无异常。
2. 调试器命中断点暂停 5 秒再继续时，`dt` 不会爆炸（已被上限钳制）。
3. 关闭窗口退出时，严格按逆序干净释放所有子系统，Debug + Release 双配置 **0 警告**。
4. 通过 AI Code Review 并提交 Git。

### 本切片重点修炼的系统思维
- **单调时钟（Monotonic Clock）与时间步长保护**：为什么游戏引擎绝不用系统墙上时钟算 `deltaTime`？为什么必须做 `dt` 上限钳制（Clamping）？
- **显式生命周期管理与所有权**：为什么 `Application` 要掌控全局子系统的初始化顺序与严格逆序销毁，而不是靠 C++ 全局静态变量析构“碰运气”？
- **控制反转（IoC）边界**：引擎掌控主循环，应用层（`Sandbox` / 未来的 `LightEditor`）只通过清晰边界挂入自己的生命周期钩子。

---

## 上一个已完成切片
- [x] `Phase 0 · Slice 2`：`Platform/Window` 封装、OpenGL 4.6 上下文、缩放回调、GPU 信息打印与驱动级 Debug Callback（Debug + Release 双配置零警告，已提交 Git）

## 下一个待解锁阶段
- `Phase 1`：最小可见渲染 + 调试视野（`Shader`、`Buffer`、`Texture2D`、`Camera` + Dear ImGui 调试面板）
