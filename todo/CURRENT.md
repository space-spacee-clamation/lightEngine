# 当前进行中任务（Current Focus）

> **每次打开 VS Code / 开启新会话，先看这一页！**
> 目标：保持每次只推进 **1 个 30~90 分钟可完成的微切片**，写完 → 自测 → AI Code Review → Git Commit → 勾选完成。

---

## 开工前 10 秒热身小修（Slice 1 收尾细节）
- [ ] `engine/include/LightEngine/Core/Assert.h` 第 22 行：把 `condition` 改成 `#condition`（打印表达式源码字符串，且避免断言失败时二次求值）
- [ ] `engine/include/LightEngine/Core/Assert.h` 第 28 行：把 Release 分支宏名 `LE_CORE_ASSERT` 改成 `LE_ASSERT`（与 Debug 分支一致，保证 Release 模式也能正常编译）

---

## 当前阶段：`Phase 0 · Slice 2` — Platform/Window 封装与 OpenGL 4.6 上下文

- **状态**：`待设计讨论`（下一会话从对齐 `Window.h` 契约与依赖隔离方案开始）
- **所属里程碑**：见 [PHASE_0.md](PHASE_0.md)

### 任务清单
- [ ] 与 AI 对齐 `Platform/Window.h` 接口契约（`WindowProps` 结构体、构造函数/析构函数、禁用拷贝 `= delete`、`PollEvents`、`SwapBuffers`、`ShouldClose`、宽高查询）
- [ ] 拍板 GLFW 隐藏方式（**Pimpl `std::unique_ptr<Impl>`** 或 **前向声明 `struct GLFWwindow;`**），确保 `Window.h` **绝对不 `#include <GLFW/glfw3.h>`**
- [ ] 创建 `engine/include/LightEngine/Platform/Window.h` 和 `engine/src/Platform/Window.cpp`
  - 初始化 GLFW（配置错误回调路由到 `LE_CORE_ERR`）
  - 声明 OpenGL 4.6 Core Profile + Debug Context
  - 创建窗口并绑定当前上下文、加载 GLAD（`gladLoadGLLoader`）
  - 打印 GPU 信息（`GL_VENDOR` / `GL_RENDERER` / `GL_VERSION`）
  - 开启 OpenGL 4.6 调试回调（`glDebugMessageCallback`），将驱动警告/错误自动接入 `LE_CORE_*`
  - 实现析构清理（销毁窗口并按需终止 GLFW）
- [ ] 将 `src/Platform/Window.cpp` 加入 `engine/CMakeLists.txt`
- [ ] 在 `sandbox/src/main.cpp` 中创建窗口并跑起最小清屏循环，亲眼看到带背景色的窗口弹出并能流畅关闭与缩放

### 完成标准（Definition of Done）
1. `Window.h` 中无任何 GLFW / OpenGL 头文件泄露，且 `Window` 不可拷贝（`= delete`）。
2. 编译 **零警告**，运行 `Sandbox.exe` 弹出窗口，控制台打印出本机显卡与 OpenGL 4.6 版本信息。
3. 窗口响应关闭按钮（`X`），退出时按 `~Window -> Log::Shutdown()` 逆序干净释放无报错。
4. 通过 AI Code Review 后提交 Git（例如 `feat(platform): add Window wrapper and OpenGL 4.6 context`）。

### 本切片重点修炼的系统思维
- **编译期边界防火墙**：亲手落地 Pimpl 或前向声明，把 `GLFW` 与 `GLAD` 锁死在引擎 `.cpp` 内部。
- **RAII 与禁止拷贝（Rule of Five）**：为什么持有 OS/GPU 资源的类必须显式 `= delete` 拷贝构造与拷贝赋值？
- **可观测性前置**：为什么第一时间接入 `glDebugMessageCallback`，而不是等以后黑屏了再猜 OpenGL 哪里报错？

---

## 下一个待解锁切片
- `Phase 0 · Slice 3`：`Core/Timer` 与 `Application` 显式生命周期主循环
