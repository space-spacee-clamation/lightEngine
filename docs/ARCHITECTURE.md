# LightEngine 总体架构设计

> 本文档定义 LightEngine 的长期架构蓝图与模块依赖边界。
> **重要原则**：架构图展示的是“演进终点”的方向，**不要在第一天把所有目录和抽象层全建出来**。我们按 `docs/ROADMAP.md` 的垂直切片，逐层长出这套架构。

---

## 1. 设计目标

LightEngine 是一套面向学习与实践的轻量级现代化游戏引擎，核心特性包括：
1. **清晰的模块分层**：严格单向依赖，底层不感知上层。
2. **自定义渲染管线（Custom Render Pipeline）**：通过 RHI 薄封装 + RenderGraph（Frame Graph），支持用户自由编排渲染 Pass、管理中间渲染目标（Render Target）生命周期与依赖。
3. **组件化场景系统**：基于数据导向思维的 Entity-Component 架构，支持层级变换、反射检查与序列化。
4. **Lua 工具与脚本系统**：支持用 Lua 编写编辑器工具脚本（批处理资产、生成场景、自定义面板）与游戏逻辑脚本，支持热重载。
5. **内置可视化编辑器**：提供 Dockable 视口、场景树、属性检查器、资源浏览器、控制台与渲染管线调试视图。

---

## 2. 分层架构图

```mermaid
flowchart TB
    subgraph L5["Layer 5: Application & Editor (应用与编辑器层)"]
        Editor["LightEditor (ImGui Docking / Viewport / Inspector / Tool Panels)"]
        RuntimeApp["Runtime Sandbox (独立运行客户端)"]
    end

    subgraph L4["Layer 4: Scripting & Tooling (脚本与工具层)"]
        LuaVM["Lua 5.4 + sol2 绑定层"]
        ToolScripts["Lua 编辑器工具脚本 & 热重载"]
    end

    subgraph L3["Layer 3: Engine Subsystems (引擎核心子系统)"]
        Scene["Scene & ECS (实体 / 组件 / 反射 / 序列化)"]
        RenderPipeline["Custom Render Pipeline (RenderGraph / Material / Camera)"]
        Physics["Physics (碰撞 / 射线 / 刚体封装)"]
        Audio["Audio (音频子系统 - 后期)"]
    end

    subgraph L2["Layer 2: Resource & RHI (资源与图形硬件抽象层)"]
        AssetMgr["Asset Manager & VFS (句柄管理 / 异步加载 / 缓存)"]
        RHI["RHI (Render Hardware Interface: Device / Buffer / Texture / Pipeline)"]
    end

    subgraph L1["Layer 1: Core & Platform (基础与平台层)"]
        Platform["Platform (Window / Input / FileSystem / Time)"]
        Core["Core (Log / Assert / Memory / Handle / Event / Math / Profiler)"]
    end

    L5 --> L4
    L5 --> L3
    L4 --> L3
    L4 --> L2
    L3 --> L2
    L2 --> L1
    L3 --> L1
```

### 铁律：依赖只能向下流动
- `Core` 不能依赖任何其他引擎模块（甚至不依赖渲染 API、ImGui、Lua）。
- `RHI` 只认识 GPU 资源（Buffer、Texture、Shader、CommandList），**不认识** `Entity`、`Scene`、`Material` 或 `Camera`。
- `Scene / ECS` 只管理数据和组件，不直接写底层图形 API 调用（而是把可渲染数据提交给 `RenderPipeline`）。
- `Editor` 是引擎的“宿主应用”之一：**引擎运行库（`LightRuntime`）绝不能反向依赖 `LightEditor`**。这样将来打包游戏时，可以直接剥离编辑器。

---

## 3. 引擎主循环（Main Frame Loop）

游戏引擎本质上是一个**受严格时间预算（如 16.6ms @ 60FPS）约束的实时数据流管道**。

```mermaid
flowchart LR
    Poll["1. Poll Events<br/>(Window / Input)"] --> Fixed["2. Fixed Update Loop<br/>(Physics / 确定性逻辑)"]
    Fixed --> Update["3. Variable Update<br/>(Lua Scripts / Systems / Transform)"]
    Update --> Extract["4. Render Extract<br/>(收集场景渲染快照)"]
    Extract --> RG["5. RenderGraph Execute<br/>(Compile & Run Custom Passes)"]
    RG --> UI["6. Editor UI Pass<br/>(ImGui Overlay & Viewport)"]
    UI --> Present["7. Present & Frame End<br/>(SwapBuffers / 帧内存重置 / Profiler)"]
```

这里隐藏着几个经典的系统编程课题（我们会在对应 Phase 亲手实现并体会）：
- **固定时间步长（Fixed Timestep Accumulator）**：为什么物理模拟不能直接用不稳定的 `deltaTime`？
- **数据提取边界（Scene -> Renderer）**：渲染器为什么要消费轻量级的 `RenderPacket / DrawList`，而不是直接遍历庞大的场景树？
- **每帧瞬态内存（Frame Linear Allocator）**：为什么每帧产生的临时命令、排序数组不该反复 `new/delete`？

---

## 4. 关键子系统设计蓝图

### 4.1 自定义渲染管线（Custom Render Pipeline）
为了实现“自定义渲染管线”，我们把渲染分成三层：
1. **RHI（硬件抽象层）**：用句柄（`TextureHandle`, `BufferHandle`, `PipelineHandle`）屏蔽具体图形 API 的对象管理细节。
2. **RenderGraph（帧图 / DAG 编排器）**：
   - 每个渲染步骤是一个 **Pass**（例如 `ShadowPass`、`GBufferPass`、`LightingPass`、`TonemapPass`、`GizmoPass`）。
   - 每个 Pass 声明自己 **读（Read）哪些虚拟资源**、**写（Write）哪些虚拟资源**。
   - RenderGraph 在每帧（或拓扑变化时）自动完成：
     - 拓扑排序（确定执行顺序）
     - 无用 Pass 剔除（Dead Pass Culling）
     - 临时 RenderTarget 复用（Transient Resource Aliasing）
     - 资源状态转换（在 Vulkan 下即自动插入 Barrier）
3. **Pipeline 资产 / Lua 编排（高阶扩展）**：
   - 用户不仅可以在 C++ 注册自定义 Pass，后续还可以通过配置文件或 Lua 脚本组装/开关一条管线（例如在编辑器里实时切换 Forward 与 Deferred，或插入自定义后处理 Pass）。

### 4.2 组件与反射系统（Scene / ECS + Reflection）
编辑器需要做到：**给一个组件加了新字段，Inspector 面板自动显示可编辑控件，且自动支持场景保存/加载和 Lua 访问**。
实现思路：
- **ECS 存储**：使用 Sparse Set（稀疏集合）按组件类型连续存储，保证系统遍历时的 CPU 缓存命中率。
- **轻量级静态反射（Type Registry）**：不引入庞大的外部代码生成器，先用简洁的 C++ 宏/模板注册类型元数据（字段名、偏移、类型、范围约束），同时服务于：
  1. Editor Inspector 自动绘制 UI
  2. JSON/YAML 场景序列化与反序列化
  3. Lua 属性绑定（可选自动暴露）

### 4.3 Lua 脚本与工具系统
Lua 在 LightEngine 中承担双重角色：
1. **Editor Tool Scripts（工具脚本）**：
   - 放置于 `scripts/tools/`，启动时自动扫描加载。
   - 可向编辑器菜单栏注册自定义工具项、批量修改选中实体属性、程序化生成测试场景、一键导出/检查资源规范。
   - 支持**脚本热重载（Hot Reload）**：改完 `.lua` 保存即生效，无需重新编译 C++。
2. **Gameplay / Component Scripts（逻辑脚本）**：
   - 实体挂载 `ScriptComponent`，驱动 `OnCreate` / `OnUpdate(dt)` / `OnDestroy` 生命周期回调。
   - 通过安全句柄（`EntityHandle`）操作 C++ 引擎能力，避免脚本持有野指针导致引擎崩溃。

---

## 5. 规划目录结构（随阶段演进创建）

> 以下为目标目录结构，实际建目录时按 Phase 按需创建，避免空文件夹泛滥。

```text
lightEngine/
├── AGENTS.md                 # AI 导师协作协议（自动生效）
├── CMakeLists.txt            # 顶层构建配置
├── docs/                     # 设计文档、技术栈、路线图、进度日志
├── engine/                   # 引擎核心库 (LightEngine Runtime)
│   ├── core/                 # Log, Assert, Memory, Handle, Math, Event, Time
│   ├── platform/             # Window, Input, FileSystem
│   ├── rhi/                  # 图形硬件抽象层 (OpenGL/Vulkan 后端)
│   ├── renderer/             # RenderGraph, Material, Mesh, Camera, Built-in Passes
│   ├── resource/             # VFS, AssetManager, Loaders
│   ├── scene/                # ECS, Components, Reflection, Serializer
│   ├── scripting/            # Lua VM, sol2 Bindings, HotReload
│   └── physics/              # Physics Abstraction / Jolt Integration
├── editor/                   # LightEditor 可视化编辑器 (依赖 engine + ImGui)
│   ├── panels/               # Viewport, Hierarchy, Inspector, Console, AssetBrowser
│   └── tools/                # 编辑器工具桥接 (与 Lua 工具脚本交互)
├── sandbox/                  # 最小测试 App（脱离编辑器验证纯运行时）
├── assets/                   # 着色器、材质、模型、测试场景
├── scripts/                  # Lua 工具脚本与示例逻辑脚本
├── tests/                    # 核心模块单元测试 (Handle, ECS, RenderGraph DAG 等)
└── third_party/              # 第三方依赖（或交由 vcpkg / FetchContent 管理）
```
