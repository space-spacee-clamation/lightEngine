# LightEngine 技术栈选型与环境规划

> **核心选型哲学**：自己写**有学习价值的系统架构与核心机制**，用成熟库处理**繁琐但无核心成长意义的底层胶水与文件格式解码**。

---

## 1. 哪些自己写 vs 哪些用现成库？

| 领域 | 推荐方案 | 自己写还是用库？ | 选型理由（面向学习与实用平衡） |
| :--- | :--- | :--- | :--- |
| **编程语言** | **C++20** | 核心语言 | 行业标准；支持 `std::span`、`concepts`、`designated initializers`，内存控制力最强，最适合学系统编程。 |
| **构建系统** | **CMake 3.25+ & Ninja** | AI 协助配置 | 跨平台事实标准；Ninja 编译速度远快于 MSBuild；AI 负责把环境与构建脚本配顺。 |
| **依赖管理** | **CMake FetchContent** 或 **vcpkg** | AI 协助配置 | 前期少量纯 C/C++ 库用 `FetchContent` 或 `third_party` 子模块最透明；后期依赖多时可切 `vcpkg` manifest 模式。 |
| **窗口与输入** | **GLFW** + 自写 `Window/Input` 封装 | 用库 + 自己封装 | 没必要手写 Win32 `WndProc` 消息循环，但**事件抽象与输入状态机**自己写很有价值。 |
| **图形 API** | **OpenGL 4.6 (DSA) + GLAD**（已拍板） | 自己写 RHI & RenderGraph | 最快跑通完整引擎、编辑器与 RenderGraph 架构；DSA 风格接近现代图形模型，后期可在 RHI 下扩展 Vulkan 后端。 |
| **数学库** | **GLM**（可选前期手写微型练习） | 用库 | 与 GLSL 语法高度一致；可单独抽一晚手写 `Vec3/Mat4` 理解列主序和投影矩阵，引擎里用 GLM 保证稳定与 SIMD 优化。 |
| **编辑器 UI** | **Dear ImGui (`docking` 分支) + ImGuizmo** | 用库 + 自己搭编辑器架构 | 即时模式 UI 是独立引擎编辑器标配；让你把精力放在**编辑器架构、反射面板、工具系统**而非造按钮轮子。 |
| **脚本系统** | **Lua 5.4 + sol2** | 用库 + 自己设计引擎脚本 API | Lua 极其轻量、嵌入只需几分钟、非常适合做工具脚本；`sol2` 是现代 C++ 最优雅的绑定库。 |
| **ECS 场景系统** | **自写极简 Sparse-Set ECS**（后期可参考 EnTT） | **强烈建议自己写** | 约 300~500 行就能写出核心！这是学习 **DOD（数据导向设计）、内存连续性、Handle 句柄** 的最佳练手场。 |
| **反射与序列化** | **自写轻量级静态反射 + `nlohmann/json`** | 反射自己写，JSON 解析用库 | 理解“一份元数据驱动 Inspector + 序列化 + 脚本”的元编程思想。 |
| **物理引擎** | **前期自写射线/AABB/简易积分 -> 后期接 Jolt Physics** | 先简写学原理，再接工业库 | 先手写射线拾取（编辑器点选物体必备）与基础碰撞；复杂刚体/约束接入现代 C++ 多线程物理库 **Jolt Physics**。 |
| **资产加载** | **`stb_image` + `tinygltf` / `fastgltf`** | 用库 | 图像解码和 glTF 解析属于脏活累活；自己写的是 **AssetManager、异步加载与句柄缓存系统**。 |
| **日志与断言** | **`spdlog`**（或自写轻量 Logger）+ 自写 `LE_ASSERT` | 混合 | `spdlog` 足够快且支持多 Sink（同时输出到控制台 + 文件 + 编辑器 Console 面板）。 |
| **性能剖析** | **Tracy Profiler** | 用库（强烈推荐） | 系统编程神器！肉眼看到每帧 CPU/GPU 每个函数的微秒级耗时、锁竞争与内存分配。 |
| **单元测试** | **Catch2** 或 **GoogleTest** | 用库 | 非常适合测无窗口的纯系统模块：Handle 池、Arena 分配器、SparseSet ECS、RenderGraph DAG 拓扑排序。 |

---

## 2. 图形 API 选型决策记录（已拍板：OpenGL 4.6 DSA 起步）

已确认采用 **方案 A：OpenGL 4.6 (Direct State Access, DSA) + GLAD 起步**，核心考量：
- **极快正反馈**：先跑通「窗口 → 渲染 → ImGui 编辑器 → ECS → Lua 工具脚本 → 自定义 RenderGraph」完整系统闭环，把精力优先投入到**引擎架构与系统编程思维**本身。
- **现代风格**：严格使用 OpenGL 4.6 DSA API（`glCreateBuffers`、`glNamedBufferStorage`、`glTextureSubImage2D`、`glCreateVertexArrays`），避免老式全局绑定状态机的坏习惯，概念上更平滑过渡到现代 GPU 模型。
- **留好演进接口**：通过 Phase 2 的 RHI 薄抽象隔离 OpenGL 调用，未来架构成熟后可将本机已装好的 **Vulkan SDK**（`D:\Code\Graphic\VulkanSDK`）作为第二后端无缝接入，亲身对比两种图形 API 的底层差异。

---

## 3. 本机已验证开发环境

已完成本地开发环境配置与冒烟测试验证（全部编译链接通过）：
- **OS**: Windows x64
- **IDE**: VS Code（已配置 `.vscode/settings.json`、`tasks.json`、`launch.json`、`extensions.json`）
- **C++20 编译器**: Visual Studio 2022 MSVC `19.38`（位于 `O:\VS`，`__cplusplus = 202002`）
- **构建系统**: CMake 4.0 + Ninja（内置于 `O:\VS`），通过 `CMakePresets.json` 与 `tools/build.ps1` 一键驱动
- **已接入并验证的 Phase 0/1 依赖（CMake FetchContent）**:
  - `spdlog v1.15.1`
  - `GLFW 3.4`（仅 `PRIVATE` 链接在 `LightEngine` 内部）
  - `GLAD v0.1.36`（OpenGL 4.6 Core Profile，仅 `PRIVATE` 链接在 `LightEngine` 内部）
  - `GLM 1.0.1`（C++20 模式）
- **辅助工具**: Git、Python 3.11、Vulkan SDK（`D:\Code\Graphic\VulkanSDK`，留作未来多后端扩展）
