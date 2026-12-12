# Backlog — 后续阶段任务池与灵感箱

> 用于存放 **Phase 1 ~ Phase 7** 的待拆解里程碑，以及平时冒出来的“以后想做的酷功能”。
> **规则**：遇到不在当前 Phase 的灵感，先记到这里，**不要打断当前切片的主线进度**！

---

## 里程碑总览（详细设计见 `docs/ROADMAP.md`）

### Phase 1：最小可见渲染 + 调试视野
- [ ] 封装最小图形对象：Shader（含编译/链接错误日志）、VAO/VBO/EBO（OpenGL 4.6 DSA 风格）、Texture2D（接入 `stb_image`）
- [ ] 3D 透视相机 + WASD/鼠标漫游控制
- [ ] 渲染带贴图和基础光照的 3D 旋转立方体
- [ ] 接入 Dear ImGui（`docking` 分支），打造第一个实时调参 & 帧率监控面板

### Phase 2：系统骨架 — 句柄、薄 RHI 与编辑器壳子
- [ ] 引入单元测试框架（Catch2 / GTest）
- [ ] 手写 Generational Handle (`Index + Generation`) + `SlotMap` 资源池 + 单元测试
- [ ] 收拢 OpenGL 调用到薄 RHI 接口（`RHIDevice`）后面
- [ ] 离屏渲染（Framebuffer）接入 ImGui Docking Viewport（支持视口动态缩放重建）
- [ ] 拆分独立可执行目标 `LightEditor`（强制单向依赖：`Editor -> Engine`）

### Phase 3：场景、手写 Sparse-Set ECS 与组件编辑器
- [ ] 手写 Sparse-Set ECS（`Entity` / `Registry` / `ComponentPool` / `View`）+ 单元测试
- [ ] 基础组件（`Tag`、`Transform` 层级传播、`MeshRenderer`、`Light`、`Camera`）
- [ ] 轻量级静态反射元数据注册
- [ ] `HierarchyPanel` + `InspectorPanel` + `SceneSerializer`（JSON 场景保存与加载）

### Phase 4：Lua 脚本与工具扩展系统
- [ ] 接入 Lua 5.4 + `sol2`（由 AI 协助配好 CMake）
- [ ] 设计 `ScriptEngine`（安全错误捕获 + 句柄隔离）
- [ ] 暴露实体/场景/编辑器菜单 API 给 Lua
- [ ] 文件监听 + Lua 热重载（Hot Reload）
- [ ] 用 Lua 编写首批编辑器工具脚本（放置于 `scripts/tools/`）

### Phase 5：自定义渲染管线（RenderGraph）
- [ ] 设计并实现 RenderGraph 核心（虚拟资源、Pass 声明、DAG 拓扑排序、无用 Pass 剔除、临时 RT 复用 + 单元测试）
- [ ] 实现多 Pass 管线（Shadow Map → PBR/Lighting → Post-Processing → Debug Draw）
- [ ] 编辑器内置 RenderGraph 视图与中间 RenderTarget 实时预览切换
- [ ] 支持通过配置/Lua 自定义扩展与编排管线 Pass

### Phase 6：物理、交互与资产管线
- [ ] 鼠标射线拾取（Raycasting）+ ImGuizmo 拖拽编辑
- [ ] 固定时间步长（Fixed Timestep Accumulator）+ Play/Edit 场景快照回滚
- [ ] 基础碰撞/刚体积分练习 → 抽象 `PhysicsWorld` 接入 Jolt Physics
- [ ] 接入 `tinygltf` 加载模型 + `AssetManager` 缓存与异步加载

### Phase 7：性能剖析与进阶优化
- [ ] 接入 Tracy Profiler 进行帧剖析
- [ ] Frame Linear Allocator 消除每帧热路径堆分配
- [ ] 视锥剔除 / Instancing / 渲染排序 / Job System

---

## 灵感记录箱（Ideas）
- *(随时在这里追加你的新想法)*
