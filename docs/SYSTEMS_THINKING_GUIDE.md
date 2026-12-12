# Systems Programming 思维训练手册（面向游戏引擎开发）

> 写业务代码关注的是：**“这个功能能不能跑通？”**
> 写系统代码（游戏引擎）关注的是：**“数据在内存里怎么排？生命周期谁负责？每帧代价多少？模块边界在哪？坏了怎么第一时间知道？”**

这份手册是我们整个开发过程中反复回顾的思维框架。你在后续每一个 Phase 写代码时，我们都会拿这里的原则来做设计讨论和 Code Review。

---

## 思维转变 1：数据与内存布局先于类层次结构（Data-Oriented Thinking）

- **常见误区**：一上来就画庞大的 OOP 继承树：`GameObject -> RenderableObject -> PhysicsObject -> Player`，到处是 `virtual` 函数和 `std::shared_ptr`。
- **系统编程思维**：
  - CPU 算得极快，**真正慢的是等内存（Cache Miss）**。一次 L1 Cache 命中约 1ns，一次主存读取约 100ns（相差 100 倍）。
  - 把“每帧要一起遍历的数据”**连续平铺在数组里**（`std::vector` / Sparse Set / SoA），比分散在堆上用指针互相指着走快一个数量级。
  - **写代码前先问自己**：*我这块数据占多少字节？在内存里是不是连续的？遍历它时有没有不必要的指针跳转？*

## 思维转变 2：显式生命周期与唯一所有权（Ownership & Explicit Lifetime）

- **常见误区**：到处用全局静态变量（`static Manager instance;`）、随意 `new` / `shared_ptr` 到处传，程序退出时因为析构顺序不确定而莫名其妙崩溃。
- **系统编程思维**：
  - **谁创建，谁负责销毁**。引擎子系统的启动与关闭顺序必须是**严格显式且对称的**：
    ```text
    Init:     Core -> Platform -> RHI -> Resource -> Renderer -> Scene -> Script -> Editor
    Shutdown: Editor -> Script -> Scene -> Renderer -> Resource -> RHI -> Platform -> Core
    ```
  - 优先使用值语义和 `std::unique_ptr`（明确唯一所有者）；只有真正存在共享所有权时才谨慎使用 `std::shared_ptr`。
  - GPU 资源尤其不能依赖析构顺序“碰运气”释放，必须在图形设备销毁前显式释放完毕。

## 思维转变 3：用“带版本号的句柄”替代裸指针（Generational Handles）

- **常见误区**：把 `Texture*` 或 `Entity*` 存到材质、脚本或编辑器选中状态里。一旦资源重载或实体被删除，这些指针就变成悬垂指针（Use-After-Free），导致随机崩溃。
- **系统编程思维**：
  - 对外只暴露一个 32 位或 64 位的轻量值对象：`Handle { uint32_t index; uint32_t generation; }`。
  - 真正的数据存放在内部连续数组（Pool / SlotMap）中。每次槽位复用时 `generation++`。
  - 外部拿旧句柄来查时，一比对 `generation` 不一致，立刻安全返回“无效句柄”而不是崩溃！
  - 这套思想同时适用于：**Entity ID、TextureHandle、BufferHandle、MeshHandle、AssetHandle**。

## 思维转变 4：边界、不变量与 Fail-Fast（Contracts & Invariants）

- **常见误区**：函数里到处写防御性的 `if (ptr == nullptr) return;` 掩盖错误，导致 Bug 在 5 帧之后一个毫不相干的模块里爆炸。
- **系统编程思维**：
  - 区分 **“外部不可信输入（用户输入、损坏的文件、Lua 传错参数）”** 与 **“内部程序逻辑错误（违反契约）”**。
  - 外部输入要优雅报错并恢复（返回 `std::expected` / Error Code + 打日志）。
  - 内部契约用断言 **`LE_ASSERT(condition, msg)`** 立刻在出事第一现场停下来（Fail-Fast）！
  - **不变量（Invariant）思维**：比如一个 `SparseSet` 的不变量是 `sparse[dense[i]] == i`。清晰写出不变量，你对代码的掌控力会瞬间提升。

## 思维转变 5：严格的单向依赖与“机制 vs 策略”分离

- **常见误区**：渲染器里 `#include "Editor.h"`，ECS 组件里直接调 `glDrawElements`，所有头文件互相包含，改一行代码整个工程重编译。
- **系统编程思维**：
  - 画依赖图（DAG），绝对禁止循环依赖。底层提供**机制（Mechanism，怎么画、怎么存）**，上层或 Lua 决定**策略（Policy，画什么、按什么顺序画）**。
  - 跨模块通信用**纯数据结构（POD / Struct）**、**句柄**或**事件队列**，不要直接暴露内部实现细节。

## 思维转变 6：帧时间预算与零热路径分配（Frame Budget）

- **常见误区**：每帧渲染循环里拼 `std::string`、频繁创建销毁 `std::vector`、每帧读取磁盘文件。
- **系统编程思维**：
  - 60 FPS = **每帧只有 16.67 毫秒**（含物理、脚本、场景更新、渲染提交、UI）。
  - **热路径（Hot Path，每帧执行成千上万次的代码）**尽量做到 **Zero Heap Allocation**：提前 `reserve()`、复用帧缓冲数组，或使用每帧末 O(1) 重置指针的 **Frame Linear Allocator（帧线性分配器）**。
  - **不要盲猜性能**：先测量（Tracy 火焰图），再优化。

## 思维转变 7：可观测性优先（Observability First）

- **常见误区**：闷头写 3000 行复杂算法，运行后屏幕一片黑，完全不知道是矩阵错了、视口错了、着色器没编过还是物体在相机后面。
- **系统编程思维**：
  - **先建显微镜，再建大楼**：越早有分级日志、断言、帧率统计、ImGui 实时变量调节面板、Debug Draw（画线/画包围盒）、RenderTarget 预览窗口，你后面写渲染和物理的效率就越高 10 倍。

## 思维转变 8：数据驱动与迭代速度（Data-Driven & Hot Reload）

- **常见误区**：调一个光照参数、改一个管线顺序、加一个批量生成按钮都要改 C++ 代码 -> 重新编译 -> 重启引擎。
- **系统编程思维**：
  - 引擎是用来**创造内容**的工具。把易变的逻辑（Shader、材质参数、RenderGraph 配置、Lua 工具脚本）做成**数据驱动 + 热重载**，你会真正理解为什么商业引擎都极度重视工具链体验。
