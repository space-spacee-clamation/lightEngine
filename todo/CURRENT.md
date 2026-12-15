# 当前进行中任务（Current Focus）

> **每次打开 VS Code / 开启新会话，先看这一页！**
> 目标：保持每次只推进 **1 个 30~90 分钟可完成的微切片**，写完 → 自测 → AI Code Review → Git Commit → 勾选完成。

---

## 当前阶段：`Phase 0 · Slice 3` — `Core/Timer` 与 `Application` 显式生命周期主循环

- **状态**：`待启动（Slice 2 已验收并提交，本切片完成后宣告 Phase 0 毕业！）`
- **所属里程碑**：见 [PHASE_0.md](PHASE_0.md)

### 任务清单
- [ ] **微步 1 — 高精度计时器 `Core/Timer`**：
  - [ ] 与 AI 对齐 `Core/Timer.h` 接口设计（为什么选 `std::chrono::steady_clock` 而不是 `system_clock`？`float` vs `double` 精度权衡？）
  - [ ] 实现 `Timer`（支持计算单帧 `deltaTime`、总运行时间 `elapsed`，并思考防断点 `dt` 爆炸的 Clamping 应该放在 `Timer` 还是 `Application`）
- [ ] **微步 2 — `Application` 显式生命周期与主循环**：
  - [ ] 与 AI 对齐 `Core/Application.h` 接口契约与分层边界（`Init() -> Run() -> Shutdown()`，谁拥有 `Window`？`Sandbox` 如何把业务更新钩子 `OnUpdate(float dt)` 挂进引擎主循环？）
  - [ ] 实现 `engine/include/LightEngine/Core/Application.h` 与 `engine/src/Core/Application.cpp`：
    - [ ] 显式初始化与严格对称逆序销毁（`Log -> Window -> ... -> ~Window -> Log::Shutdown`）
    - [ ] 主循环框架：计时 + `dt` 上限钳制 → `OnUpdate(dt)` → 清屏与 `SwapBuffers` → `PollEvents`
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
