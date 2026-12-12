# LightEngine 分阶段开发路线图（Vertical Slice 驱动）

> **核心原则：永远沿着“垂直切片（Vertical Slice）”前进，而不是“水平铺摊子”。**
> 不要花两个月把一个完美的“内存池 + 事件系统 + 反射库 + 抽象工厂”全部写完却连一个窗口都还没弹出来。
> 每一个 Phase 都必须产出**可运行、可观测、能看到明显进步的成果**，并且只引入当前阶段**真正感受到痛点**的抽象。

---

## Phase 0：地基与最小心跳（1~2 周）
**里程碑目标**：双击/命令行运行程序，弹出一个流畅响应关闭与缩放的窗口，控制台打印带颜色和源码行号的引擎日志，稳定输出帧率与 `deltaTime`。

- **你要亲手实现的内容**：
  1. `Core`：分级日志封装、断言宏 `LE_ASSERT`、高精度计时器（`Timer` / `DeltaTime`）。
  2. `Platform`：`Window` 抽象类（基于 GLFW）与轮询/事件分发基础。
  3. `Application`：显式生命周期 `Init() -> Run() -> Shutdown()` 主循环骨架。
- **AI 代劳部分**：配置现代 C++20 编译器、Ninja、CMakeLists.txt、接入 GLFW 与 spdlog、配置一键构建与调试。
- **本阶段重点修炼的系统思维**：
  - 显式生命周期管理与对称销毁顺序
  - 平台层与核心层的头文件隔离（Pimpl 或前向声明，不把 `<GLFW/glfw3.h>` 泄露到全局）
  - 断言（Assert）与错误处理的边界
- **本阶段禁止做的事（防过度设计）**：不要写多线程消息队列、不要写插件热加载系统、不要写自定义内存分配器。

---

## Phase 1：最小可见渲染 + 调试视野（2 周）
**里程碑目标**：在窗口中渲染出一个可自由飞行观察的 3D 旋转立方体（带贴图、基础光照），同时窗口上叠加一个 ImGui 调试面板，能实时拖动颜色、光源方向、相机速度并看到帧耗时。

- **你要亲手实现的内容**：
  1. 图形上下文初始化与清屏循环。
  2. 最小可用渲染封装：`Shader` 加载与编译报错捕获、`VertexBuffer/IndexBuffer`、`Texture2D`。
  3. `Camera`（透视投影、View 矩阵、键鼠 WASD 自由漫游控制）。
  4. 将 Dear ImGui 集成到主循环中，打造你的第一个“引擎显微镜”面板。
- **本阶段重点修炼的系统思维**：
  - **可观测性优先**：先有 ImGui 实时调参和报错反馈，再往复杂渲染走。
  - **CPU -> GPU 数据流**：理解顶点内存布局（Stride / Offset / Alignment）和 Uniform 传输。
- **本阶段禁止做的事**：不要一开始就设计支持 OpenGL+Vulkan+DX12 的大一统 RHI，先让单一后端跑出清晰画面。

---

## Phase 2：系统骨架——句柄、离屏渲染与编辑器壳子（2~3 周）
**里程碑目标**：引擎长出真正“像编辑器”的样子！场景不再直接画在主窗口，而是渲染到一张离屏 Framebuffer 纹理中，显示在 **ImGui Docking 的 Viewport 窗口**里；支持拖拽停靠布局、控制台面板、渲染参数调整。

- **你要亲手实现的内容**：
  1. **Generational Handle & Resource Pool（SlotMap）**：用 `Handle<T>` 替代裸指针管理 GPU 资源（Buffer / Texture / Shader），并写单元测试验证悬垂句柄检测。
  2. **薄 RHI 抽象**：将 Phase 1 的零散图形 API 调用收拢到 `RHIDevice` 接口后面，上层代码不再直接 `#include` 底层图形 API 头文件。
  3. **Framebuffer / RenderTarget**：离屏渲染 + 视口缩放时安全重建纹理，并在 ImGui `ViewportPanel` 中展示。
  4. **独立 `LightEditor` 工程目标**：把 `engine` 编译为静态库，`editor` 和 `sandbox` 分别链接它，强制执行单向依赖。
- **本阶段重点修炼的系统思维**：
  - 句柄（Index + Generation）与 SlotMap 内存池
  - CMake Target 级别的模块依赖防火墙（让编译器帮你守住架构边界）
  - GPU 资源重建与生命周期安全

---

## Phase 3：场景、ECS 组件系统与基础编辑器（3 周）
**里程碑目标**：在编辑器里可以新建/删除实体、编辑层级父子关系（Scene Hierarchy）、在 Inspector 面板中动态修改组件属性（Transform、MeshRenderer、Light、Camera），并能将整个场景保存为 JSON 文件再重新加载！

- **你要亲手实现的内容**：
  1. **极简 Sparse-Set ECS**：`Registry`、Entity（Generational ID）、`ComponentPool<T>`（连续数组存储 + swap-and-pop 删除 + View 遍历），附完整单元测试。
  2. **基础组件与层级变换**：`TagComponent`、`TransformComponent`（本地矩阵 -> 世界矩阵层级传播）、`MeshRendererComponent`、`CameraComponent`。
  3. **轻量级反射与编辑器面板**：
     - `HierarchyPanel`（实体树与选中状态）
     - `InspectorPanel`（基于反射元数据自动绘制组件编辑 UI）
     - `SceneSerializer`（场景保存与加载）
- **本阶段重点修炼的系统思维**：
  - **DOD（Data-Oriented Design）**：亲手写出 Sparse Set，对比内存连续访问与指针跳转的差异。
  - **数据驱动 UI**：一份组件结构定义，同时驱动 Inspector 与序列化，拒绝重复的胶水代码。

---

## Phase 4：Lua 脚本与工具扩展系统（2~3 周）
**里程碑目标**：不重新编译 C++，写一个 `.lua` 脚本就能：
1. 在编辑器菜单栏注册一个自定义工具（如“一键生成 10×10 灯光矩阵场景”或“批量重命名选中物体”）；
2. 挂载到实体上驱动物体每帧运动，并且修改 `.lua` 保存后**热重载即时生效**！

- **你要亲手实现的内容**：
  1. 嵌入 Lua 5.4 + `sol2`，建立 `ScriptEngine` 子系统（Init / Shutdown / 沙盒错误处理，脚本出错绝不让 C++ 引擎崩溃）。
  2. 暴露核心引擎 API 给 Lua：`Entity` 句柄、`Transform`、日志输出、场景查询、编辑器菜单/按钮注册回调。
  3. 实现文件监听与 **Lua 热重载（Hot Reload）**。
  4. 亲手用 Lua 写 2~3 个实用的编辑器工具脚本放进 `scripts/tools/`。
- **本阶段重点修炼的系统思维**：
  - **机制与策略分离**：C++ 写高效稳定的“机制”，Lua 写灵活多变的“工具策略与游戏逻辑”。
  - **跨语言边界安全**：如何在脚本层优雅处理失效句柄、类型错误和异常堆栈？

---

## Phase 5：自定义渲染管线——RenderGraph 与现代着色（3~4 周）
**里程碑目标**：把硬编码的渲染流程升级为**可编程自定义渲染管线（RenderGraph）**！能在编辑器里可视化查看每个 Pass 的执行顺序与中间纹理（如 Depth、ShadowMap、GBuffer Albedo/Normal、Bloom），并支持自定义插入或替换 Pass（甚至用 Lua 编排管线开关）。

- **你要亲手实现的内容**：
  1. **RenderGraph（Frame Graph）核心**：
     - `RenderGraphBuilder`：声明 Pass、虚拟资源（`RGTexture`）、Read/Write 依赖边。
     - **DAG 编译器**：拓扑排序、引用计数裁剪无用 Pass（Dead Pass Culling）、瞬态 RenderTarget 缓存复用（写单元测试验证纯逻辑）。
  2. **多 Pass 实战**：实现 Shadow Map Pass -> Geometry/Lighting Pass（PBR 或 Blinn-Phong 升级 PBR）-> Post-Process Pass（Tonemapping / FXAA / Bloom）-> Debug Draw Pass。
  3. **管线可定制化**：允许用户注册自定义 RenderPass，并暴露 Pass 调试查看器（在编辑器里随时把 Viewport 切到任意中间 RT 预览）。
  4. *(可选进阶)*：如果 Phase 1 选的是 OpenGL，本阶段或之后可以把 **Vulkan 后端** 接入同一套 RHI + RenderGraph，体验“自动 Barrier 推导”的威力！
- **本阶段重点修炼的系统思维**：
  - 图论（DAG）在系统调度中的实际应用
  - 资源生命周期分析与内存/显存别名复用（Resource Aliasing）
  - 声明式架构 vs 命令式代码

---

## Phase 6：物理、交互与资产管线（3 周）
**里程碑目标**：在编辑器视口中可以直接鼠标点选 3D 物体、用 Gizmo 拖拽移动/旋转/缩放；按下 Play 按钮进入运行时模拟，方块带有重力、碰撞与弹跳，按下 Stop 一键回滚到编辑前的场景状态！

- **你要亲手实现的内容**：
  1. **编辑器交互**：屏幕坐标 -> 世界射线（Raycasting）与 AABB/BVH 相交检测 + 集成 ImGuizmo 变换操作。
  2. **固定时间步长（Fixed Timestep Accumulator）**与 Play/Edit 场景快照隔离。
  3. **物理子系统**：先手写简单刚体与碰撞检测理解积分/冲量，再抽象 `PhysicsWorld` 接入 **Jolt Physics**，通过 `RigidBodyComponent` / `ColliderComponent` 与 ECS 同步。
  4. **资产加载**：接入 `tinygltf` 加载真实 3D 模型与 PBR 材质，建立 `AssetManager`（缓存 + 异步加载队列）。
- **本阶段重点修炼的系统思维**：
  - 确定性模拟与时间步长解耦
  - 编辑器态与运行态的数据隔离（Copy-on-Play 快照设计）
  - 第三方重型库（Jolt）如何通过薄封装隔离在引擎边界之外

---

## Phase 7：性能剖析与进阶优化（长期演进）
**里程碑目标**：接入 **Tracy Profiler**，在真实数千物体场景中用数据说话，一步步把帧时间压下来。

- **可选修炼专题**（按兴趣自由挑着做）：
  - Frame Linear Allocator（帧线性分配器）消除每帧热路径堆分配
  - 视锥剔除（Frustum Culling）+ Instancing 批渲染 + 渲染排序（Sort Key）
  - Job System（多线程任务调度器）用于并行动画/视锥剔除/资产解码
  - GPU Driven Rendering / Compute Shader 粒子或剔除
  - 音频子系统（miniaudio）
