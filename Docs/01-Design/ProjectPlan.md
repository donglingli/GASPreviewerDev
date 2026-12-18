# GAS Previewer — UE 5.8 项目方案与实施路线

**文档版本：** 1.0  
**日期：** 2026-12-17  
**目标引擎：** Unreal Engine 5.8  
**产品阶段：** MVP → 完整产品  
**工作方式：** 单人开发 + AI 辅助学习与实现

---

## 0. 本文档的用途与项目约定

本文档是 GAS Previewer 项目的长期基准文档。更换聊天窗口、设备或开发环境时，优先提供本文件，以及后续维护的 `PROJECT_STATUS.md`、`DECISIONS.md` 和 `CHANGELOG.md`，即可恢复项目背景。

**重要约定：**
- 5.8 是第一开发基线；不在 MVP 阶段承诺兼容其他引擎版本。
- Sequencer 是主时间线技术；不重新实现一套完整时间线编辑器。
- 第一版只承诺视觉预览，不承诺完整 GAS Ability 执行、网络预测或服务器同步模拟。
- 原生 Gameplay Cue 优先；无法在 Preview World 中可靠运行的项目自定义 Cue，明确标记为部分支持或需要适配器。
- 录制、性能分析、自定义 AbilityTask 和跨版本兼容列入完整产品路线，但不挤占 MVP。
- 所有版本相关 API 必须在本机 UE 5.8 源码/头文件中核实，不凭其他版本示例直接照搬。

## 1. 产品定位

**GAS Previewer** 是一个面向 Unreal Engine Gameplay Ability System 项目的编辑器工具，用于理解 GAS 资产关系、组织技能表现、在不启动 PIE 的前提下预览技能视觉效果，并逐步扩展到录制、性能分析和运行时诊断。

核心工作流：

`Ability Asset → Preview Setup → Sequencer / MovieScene → Preview World → Visual Output`

GAS 资产是预览配置的来源和语义参考，不等于在编辑器里完整执行真实 Ability。

### 1.1 MVP 明确承诺

- 从 Content Browser / Asset Browser 选择 GA、GE、Gameplay Cue、Montage、Niagara 等资产。
- 分析一部分可静态读取的资产属性和直接引用。
- 配置 Source / Target 预览角色。
- 在独立 Editor Preview World 中预览 Montage、Niagara、音频及可支持的 Gameplay Cue。
- 使用 Sequencer / MovieScene 组织时间线。
- 保存项目内预览序列资产，并支持插件自带/插件提供的示例资产。
- 显示兼容性和预览限制提示。
- 关闭窗口时正确清理 Preview World、Actor、Component、音频和异步资源。

### 1.2 MVP 不承诺

- 完整执行任意 `UGameplayAbility`。
- 模拟 Client / Server、Prediction Key、预测回滚、复制和网络延迟。
- 自动理解任意 Blueprint 图和任意 C++ 动态调用。
- 无适配器运行所有项目自定义 AbilityTask。
- 将 Preview World 的性能数据等同于真实游戏性能。
- 完整替代 Sequencer、Niagara Editor、Animation Editor 或 Gameplay Debugger。

## 2. 技术决策

| 主题 | 决策 | 原因 / 约束 |
|---|---|---|
| 引擎 | UE 5.8 | 固定基线，先保证可编译、可测试 |
| UI | Slate + Editor Toolkit | 原生编辑器工作流、Docking、命令和布局 |
| 时间线 | Sequencer / MovieScene | 复用成熟编辑体验和时间管理 |
| 预览场景 | Editor Preview Scene + 自己的 Preview Controller | 不启动 PIE；生命周期由工具管理 |
| Cue | 原生 Gameplay Cue 优先 | 尽量复用 GAS 的 Cue 语义，不重写 Cue Manager |
| 数据 | 项目 DataAsset + 插件默认/示例资产 | 项目数据可版本控制、可分享；插件资产提供默认模板 |
| 扩展 | Adapter / Capability Registry | 让自定义 AbilityTask、Cue、项目组件以后可扩展 |
| 录制 | Movie Render Pipeline / Movie Render Queue 优先 | 输出可重复、高质量的图像序列/视频；不先做屏幕录制器 |
| 性能分析 | Unreal Insights、Stats、GPU Visualizer 等原生工具集成 | 不自行重造 profiler；负责采集入口、元数据、结果归档和报告 |
| 兼容性 | 版本适配层 + 能力检测 + 兼容矩阵 | 明确区分编译兼容、功能兼容和部分兼容 |

### 2.1 Sequencer 集成的关键技术判断

“复用 Sequencer”不是简单地把一个 Sequencer 窗口嵌进 Slate。

推荐路线：
1. 使用 `UMovieScene` / `ULevelSequence` 作为时间线数据基础。
2. 使用 Sequencer Editor API 创建/托管 Sequencer 实例和 UI。
3. 为 GAS Preview 的事件建立自定义 MovieScene Track / Section / Channel，或使用经过验证的现有轨道表达能力。
4. 建立明确的 Object Binding 和 Preview World 对象解析机制。
5. 让 Sequencer 的时间变化驱动 Preview Evaluator，而不是让 Slate Tick 自己播放事件。

**高风险验证点：** Sequencer 默认工作流常围绕 Level、Actor、Spawnable/Possessable 和 MovieScene Player 展开。独立 Preview World 中的对象绑定、播放上下文、对象生命周期和求值回调必须先做技术 Spike。若第一阶段无法稳定托管自定义 Preview World，应先采用 LevelSequence + 受控 Preview World 的最小桥接，不要在未经验证前承诺所有 Sequencer Track 都可直接使用。

## 3. 总体架构

```text
GASPreviewer Plugin
│
├── GASPreviewerCore (Editor module initially)
│   ├── Data Models
│   ├── Asset Analysis
│   ├── Dependency Resolver
│   ├── Validation
│   ├── Capability Registry
│   └── Version / Compatibility Model
│
├── GASPreviewerEditor (Editor module)
│   ├── Editor Toolkit / Slate
│   ├── Asset Browser / Inspector
│   ├── Preview Scene / Viewport
│   ├── Preview Controller
│   ├── Sequencer Integration
│   ├── GAS Adapters
│   ├── Capture Integration (future)
│   └── Profiling Integration (future)
│
└── Optional future modules
    ├── GASPreviewerRuntime (only if runtime tracing/adapter code requires it)
    └── GASPreviewerMoviePipeline (optional separation for render/capture dependencies)
```

### 3.1 分层职责

**Presentation Layer**
- Slate 主窗口、工具栏、Asset Browser、Inspector、兼容性面板、Sequencer 面板。
- 不直接创建/销毁 Preview Actor，不直接触发 Cue。

**Application Layer**
- Preview Session、Selection、Playback、Command、Load State。
- 将 UI 命令转换为 Preview Controller / Analyzer / Validator 请求。

**Preview Layer**
- Preview World、Source / Target Actor、Environment、Component、Tick、Cleanup。
- 统一管理预览对象生命周期。

**Sequencer Layer**
- MovieScene 数据、Track/Section、Object Binding、Evaluation。
- Sequencer 只负责时间线与求值；GAS Preview Evaluator 负责把求值结果解释成预览行为。

**GAS Integration Layer**
- GA/GE/Cue 资产分析。
- Cue Adapter。
- 未来 AbilityTask Adapter。
- 不在 MVP 复制 GAS 核心实现。

**Diagnostics Layer**
- 资产验证、兼容性诊断、预览能力报告。
- 未来接入 Insights、GPU/CPU 统计、录制报告。

### 3.2 模块策略

MVP 先使用两个 Editor 模块：
- `GASPreviewerCore`：纯数据、分析、验证、能力注册。
- `GASPreviewerEditor`：Slate、Preview Scene、Sequencer、Editor 集成。

暂不创建 Runtime Module。只有当运行时 Trace 或必须进入游戏运行时的 Adapter 出现明确需求时，才增加 `GASPreviewerRuntime`。避免 Editor-only 类型泄漏到 Runtime。

## 4. 建议目录结构

```text
GASPreviewer/
├── GASPreviewer.uplugin
├── Config/
├── Resources/
├── Content/
│   ├── PreviewEnvironments/
│   ├── Materials/
│   ├── Meshes/
│   └── Examples/
├── Source/
│   ├── GASPreviewerCore/
│   │   ├── GASPreviewerCore.Build.cs
│   │   ├── Public/
│   │   │   ├── Data/
│   │   │   │   ├── GASPreviewTypes.h
│   │   │   │   ├── GASPreviewProfile.h
│   │   │   │   ├── GASPreviewAssetReference.h
│   │   │   │   └── GASPreviewCapability.h
│   │   │   ├── Analysis/
│   │   │   │   ├── GASAbilityAnalyzer.h
│   │   │   │   └── GASDependencyResolver.h
│   │   │   ├── Validation/
│   │   │   │   ├── GASValidationResult.h
│   │   │   │   └── GASPreviewValidator.h
│   │   │   └── Compatibility/
│   │   │       ├── GASPreviewCompatibility.h
│   │   │       └── GASPreviewFeatureSet.h
│   │   └── Private/
│   │       ├── GASPreviewerCoreModule.cpp
│   │       ├── Analysis/
│   │       ├── Validation/
│   │       └── Compatibility/
│   │
│   └── GASPreviewerEditor/
│       ├── GASPreviewerEditor.Build.cs
│       ├── Public/
│       └── Private/
│           ├── GASPreviewerEditorModule.cpp
│           ├── Framework/
│           │   ├── GASPreviewerEditorToolkit.h/.cpp
│           │   ├── GASPreviewerCommands.h/.cpp
│           │   └── GASPreviewerTabManager.h/.cpp
│           ├── Slate/
│           │   ├── Main/
│           │   ├── Browser/
│           │   ├── Inspector/
│           │   └── Compatibility/
│           ├── Preview/
│           │   ├── Scene/
│           │   ├── Viewport/
│           │   ├── Actors/
│           │   ├── Components/
│           │   └── Environment/
│           ├── Sequencer/
│           │   ├── GASPreviewSequencerController.h/.cpp
│           │   ├── GASPreviewMovieScenePlayer.h/.cpp
│           │   ├── Tracks/
│           │   ├── Sections/
│           │   ├── Channels/
│           │   └── Evaluation/
│           ├── Playback/
│           │   ├── GASPreviewController.h/.cpp
│           │   ├── GASPreviewSession.h/.cpp
│           │   └── GASPreviewLoadManager.h/.cpp
│           ├── GAS/
│           │   ├── Adapters/
│           │   ├── Cue/
│           │   └── Metadata/
│           ├── Validation/
│           ├── Settings/
│           └── Tests/
├── Docs/
│   ├── PROJECT_OVERVIEW.md
│   ├── ARCHITECTURE.md
│   ├── ROADMAP.md
│   ├── PROJECT_STATUS.md
│   ├── DECISIONS.md
│   ├── COMPATIBILITY_MATRIX.md
│   ├── KNOWN_LIMITATIONS.md
│   └── CHANGELOG.md
└── TestProject/
```

`.h/.cpp` 在目录树中合并展示仅为节省篇幅，实际每个类仍按 Unreal 习惯拆分文件。不要一次性创建全部目录和空文件；按里程碑逐步引入。

## 5. 核心数据资产

### 5.1 Preview Profile

建议项目内 DataAsset：
- Source Mesh / Anim Class / Actor Class。
- Target Mesh / Anim Class / Actor Class。
- Transform、朝向、间距。
- 环境预设、Camera、Lighting。
- 可选 Preview Tag / Attribute 初始值（只作为预览上下文数据，不代表真实 GAS 状态）。

### 5.2 Preview Sequence

建议基于 `ULevelSequence` / `UMovieScene` 保存时间线。另建一个轻量 `UGASPreviewSequenceMetadata` 或关联 DataAsset 保存：
- Source Ability Soft Reference。
- Preview Profile Soft Reference。
- 工具版本和创建引擎版本。
- 预览能力要求。
- 资产依赖摘要。
- 用户自定义备注和限制说明。

避免在第一版重复实现一个完整的自定义 Timeline Asset。自定义 GAS Track 数据尽可能使用 MovieScene Track / Section。

### 5.3 插件自带资产与项目资产

- 插件 Content：默认灯光、地面、材质、示例环境、图标和示例模板。
- 项目 Content：用户自己的 Preview Profile、Sequence、Preset。
- 用户可复制插件模板到项目内容目录再修改。
- 不把用户编辑数据保存进插件安装目录，避免插件升级覆盖。

## 6. Sequencer Track 规划

MVP 优先做少量、价值明确的 Track：

| Track | MVP | 说明 |
|---|---:|---|
| Montage / Animation | 是 | 角色动画和 Montage 播放 |
| Niagara | 是 | System、参数、Transform、Attach |
| Gameplay Cue | 是，需验证 | 原生 Cue 优先，显示不支持的情况 |
| Audio | 可选 | 若时间允许；否则 MVP.1 |
| Spawn Preview Actor | 否/后续 | Projectile、召唤物、目标标记 |
| Camera | 后续 | 镜头编排 |
| AbilityTask Event | 后续 | 由自定义 Adapter 提供事件 |
| Attribute / Tag Change | 后续 | 预览状态变化，不冒充网络预测 |

每个 Track 应有明确的：
- Section 数据结构。
- 时间范围。
- Object Binding 规则。
- Begin / Update / End 语义。
- Seek / Scrub 时的重建策略。
- Stop / Reset 时的清理策略。

**禁止在 Slate Tick 中重复 Spawn。** 时间线跳转、循环、倒放和重新求值必须有幂等处理。对于持续型效果，要支持进入、更新、退出和销毁；对于跳转到中间时间点，要定义是否能重建当前状态。

## 7. Preview World 与渲染

### 7.1 Preview Scene

先验证 `FAdvancedPreviewScene` / 适合的 Editor Preview Scene 和 `SEditorViewport` 组合。Preview Controller 统一拥有：
- Preview Scene / World。
- Source Actor / Target Actor。
- 预览环境 Actor。
- 临时 Niagara / Audio / Cue 实例。
- 异步资源加载句柄。
- Tick 和 Cleanup。

不要假设 Preview World 自动拥有项目的 GameMode、PlayerController、GameInstance 子系统、输入、碰撞规则或自定义运行时服务。

### 7.2 Nanite / Lumen

Nanite 和 Lumen 不应被视为 GAS 功能，而是 Preview World 的渲染能力和性能维度。

MVP：
- 以目标项目实际渲染设置为参考。
- 提供默认 Studio 环境和基础灯光。
- 允许用户检查 Preview Mesh / Material / Niagara 的视觉结果。
- 明确显示 Preview World 使用的渲染路径和已知限制。
- 不承诺 Preview Scene 的所有渲染设置与真实 Level 完全一致。

完整版：
- 对 Nanite 使用情况、实例/几何复杂度等可获得指标做诊断。
- 对 Lumen 相关设置、反射/间接光表现和成本提供可观测信息。
- 对比不同 Preview Preset / Scalability / Screen Percentage。
- 对具体 GPU Pass 使用 Unreal 原生 GPU Visualizer / Insights / 外部图形调试工具深入分析。
- 报告必须注明硬件、驱动、分辨率、Screen Percentage、引擎版本、渲染设置和场景配置，避免把不同环境的测量直接比较。

## 8. Gameplay Cue 与自定义 AbilityTask

### 8.1 Gameplay Cue

优先尝试原生 GAS Cue 路径。建立 Cue Preview Adapter，负责：
- Cue Tag / Notify 解析。
- 构造 Cue Parameters。
- Source / Target / Instigator / Effect Causer 映射。
- Execute / Add / WhileActive / Remove 生命周期。
- Cue 实例和组件清理。
- 对 Preview World 不支持的依赖给出具体诊断。

不在 MVP 重新实现 Gameplay Cue Manager。原生机制在独立 Preview World 中能否完整工作必须以 UE 5.8 源码和真实项目测试为准。

### 8.2 自定义 AbilityTask（完整产品）

不承诺自动运行任意自定义 Task。建议建立显式 Adapter 协议：
- `IGASPreviewAbilityTaskAdapter`：描述支持的 Task 类型和预览行为。
- `FGASPreviewTaskContext`：提供 Preview World、Source/Target、参数、时间和日志接口。
- `FGASPreviewCapabilityRegistry`：注册可用适配器。
- `FGASPreviewTaskResult`：成功、部分支持、不支持、执行失败及原因。

支持策略：
1. 内置适配器覆盖常见、可视觉化的 Task。
2. 项目通过插件扩展模块注册自己的适配器。
3. 对依赖真实网络、输入、服务器权威、复杂碰撞或项目子系统的 Task，要求项目显式提供 Preview Adapter。
4. Adapter 不应直接伪造 Prediction Key 或声称验证了网络同步。

## 9. 技能录制与导出（完整产品）

优先研究 Movie Render Pipeline / Movie Render Queue，而不是先做屏幕录制器。

目标工作流：
1. 用户选择 Preview Sequence。
2. 选择分辨率、帧率、输出格式、抗锯齿和质量预设。
3. 建立可重复的 Preview Render Job。
4. 使用 Movie Render Pipeline 输出图像序列或视频。
5. 保存 Render Preset、日志、引擎版本和场景元数据。
6. 将导出结果关联回 Preview Sequence。

注意：
- MRQ 适合可重复的高质量渲染输出；实时交互式“录屏”是另一种需求，后续再决定是否支持。
- 视频编码器、容器格式、音频混合和平台依赖需在 UE 5.8 本机验证。
- Sequencer 中的自定义 Track 必须能在 MRQ/评估流程中正确求值，否则需要 Render Pipeline 专用桥接。
- 第一版只做架构预留，不实现完整导出 UI。

## 10. 性能分析（完整产品）

性能分析要分成三类，不应混成一个“分数”：

### 10.1 预览工具自身开销
- Preview Controller / Evaluator CPU 时间。
- Slate / Sequencer UI 开销。
- Preview World Tick。
- Actor / Component 数量。
- 资源加载时间。
- 内存占用与缓存。
- 预览器导致的额外开销。

### 10.2 场景运行与渲染开销
- Frame / Game / Draw / GPU / RHIT 时间。
- Draw Calls、Primitive、Nanite 相关可获得统计。
- GPU Pass：Base Pass、Shadow、Lumen、Translucency、Post Process 等。
- Niagara 粒子/系统规模和组件数。
- Skeletal Mesh、动画评估和骨骼数量等可获得指标。
- 内存、纹理和资源加载。

### 10.3 真实游戏运行性能
这通常需要在 PIE、Standalone 或目标构建中采集，不能由纯编辑器 Preview World 代替。完整版可提供“采集真实运行 Trace”的工作流，但报告要清楚区分 Preview 数据与 Runtime 数据。

推荐复用：
- `stat unit` / `stat gpu` 等 Stats。
- Unreal Insights Trace / Timing Insights / Memory Insights。
- GPU Visualizer / `profilegpu`。
- 必要时 RenderDoc 或平台图形分析器。

报告至少包含：
- Engine Version / Plugin Version。
- CPU / GPU / RAM / OS / Driver。
- Resolution / Screen Percentage / Scalability。
- Render Path / Nanite / Lumen 配置。
- 场景与预览资产清单。
- 平均值、中位数、P95、峰值（适用时）。
- CPU / GPU / Draw Thread 瓶颈判断。
- 对比基线和差异。
- 数据采集方法、采样时长和限制。
- 自动建议必须标记为“诊断线索”，不能把相关性写成确定原因。

## 11. 引擎版本兼容策略

UE 5.8 为首发唯一承诺版本。以后按需扩展 5.7 / 5.9 / 更高版本。

建立 `GASPreviewCompatibility`：
- 编译时版本宏处理明确的 API 差异。
- 运行时/编辑器启动时能力检测。
- 每项功能独立状态：Supported / Partial / Unsupported / Failed。
- 对关键 API 变化记录适配实现。
- 不只看版本号：插件依赖、项目是否启用 GAS、Niagara、Movie Render Pipeline 等也影响能力。

兼容矩阵字段：
- Engine Version。
- Plugin Version。
- Build Result。
- Preview Scene。
- Sequencer Integration。
- Montage。
- Niagara。
- Gameplay Cue。
- MRQ Export。
- Profiling Integration。
- Known Issues。

提示例子：
“当前引擎版本为 5.9；本插件仅在 5.8 完整验证。Montage / Niagara 已通过冒烟测试，Gameplay Cue Adapter 尚未验证。请勿将此状态视为完整兼容。”

## 12. MVP 排期与每日投入估算

建议采用**每周 5 天，每天 2.5 小时有效投入**，每周约 12.5 小时。考虑学习成本、编译/调试和返工，MVP 规划为 **14–18 周，约 175–225 小时**。若每天只有 1 小时，按约 2.5 倍日历时间规划；若每天 4 小时，也不要简单按线性缩短，因为引擎调试和验证存在固定成本。

每天建议拆分：
- 20–30 分钟：学习当前所需 API / 阅读源码。
- 90–120 分钟：实现一个小目标。
- 20–30 分钟：编译、运行、记录问题和更新文档。

### 12.1 分阶段计划

| 周次 | 阶段 | 目标 | 预计投入 |
|---|---|---|---:|
| 1 | 环境与技术 Spike | UE 5.8 C++ 插件、模块、Slate Tab、源码定位 | 12.5h |
| 2 | Preview Scene Spike | Preview World、Viewport、Source/Target、清理 | 12.5h |
| 3 | 动画预览 | Skeletal Mesh、Anim Instance、Montage 播放 | 12.5h |
| 4 | Niagara / Audio | Niagara 播放、参数、生命周期；Audio 可先简化 | 12.5h |
| 5 | Sequencer Spike | 创建 LevelSequence/MovieScene，托管 Sequencer UI | 12.5h |
| 6 | Sequencer Preview Bridge | Preview World Object Binding、Playback Context、求值回调 | 12.5h |
| 7 | Montage Track | 自定义 Track/Section 或验证可复用轨道 | 12.5h |
| 8 | Niagara Track | 自定义 Niagara Track、参数和 Seek 清理 | 12.5h |
| 9 | GAS Asset Analysis | GA/GE/Cue 基础信息、引用、Tag 查找 | 12.5h |
| 10 | Gameplay Cue Spike | 原生 Cue 在 Preview World 的执行/清理验证 | 12.5h |
| 11 | Cue Track / Adapter | Cue 参数面板、状态、错误诊断 | 12.5h |
| 12 | Profile / Persistence | Preview Profile、项目数据资产、保存加载 | 12.5h |
| 13 | UI / Validation | Asset Browser、Inspector、兼容性和资产检查 | 12.5h |
| 14 | 稳定性 | Seek、Loop、重复打开关闭、资源清理 | 12.5h |
| 15–16 | 集成与测试 | 真实项目测试、修复、文档、打包 | 25h |
| 17–18 | 缓冲 | API 变化、项目特有依赖、意外问题 | 25h |

这是一份包含学习和返工缓冲的计划，不是保证 14 周交付。最可能导致延期的是 Sequencer 与独立 Preview World 的绑定/求值，以及原生 Gameplay Cue 对项目上下文的依赖。

### 12.2 每日学习/开发节奏

每周建议：
- 周一：阅读概念、确认本周验收目标，做最小实现。
- 周二：完成核心 API 调用和数据结构。
- 周三：集成到编辑器窗口/Preview World。
- 周四：处理边界条件、错误和生命周期。
- 周五：回归测试、提交代码、更新 `PROJECT_STATUS.md` 和 `CHANGELOG.md`。

不要把“看完一套 Slate 教程”当作阶段成果。每周必须有一个可运行的验证结果。

## 13. MVP 验收标准

MVP 只有满足以下条件才算完成：
- UE 5.8 项目可编译并启用插件。
- 编辑器菜单可打开独立 Toolkit，Tab 可 Dock。
- Preview Viewport 能显示 Source / Target。
- 不进入 PIE 可播放 Montage。
- 不进入 PIE 可播放 Niagara。
- Sequencer 时间线可驱动至少 Montage 和 Niagara 两种 Track。
- Gameplay Cue 有明确的验证结论：支持哪些原生路径，哪些需要适配器。
- Preview Profile 和 Sequence 能保存、重新打开。
- 失效资产、缺失依赖、未支持功能有可读提示。
- Seek、Stop、Reset、关闭窗口和重复打开不会导致明显重复 Spawn 或资源泄漏。
- 在一个真实项目角色/动画资源上通过冒烟测试。

## 14. 完整产品路线（MVP 之后）

| 版本 | 主题 | 主要交付 |
|---|---|---|
| 1.0 | Visual Preview MVP | Profile、Preview World、Sequencer、Montage、Niagara、Cue 基础 |
| 1.1 | Workflow | 更多 Track、Audio、Snapshot、预览模板、验证规则 |
| 1.2 | Custom Adapter | 项目扩展 API、自定义 Cue / AbilityTask Preview Adapter |
| 1.3 | Capture | Movie Render Pipeline / MRQ 视频导出、Preset、批量渲染 |
| 1.4 | Profiling | Insights/Stats/GPU Visualizer 工作流、性能数据归档和报告 |
| 1.5 | Compatibility | 版本适配层、自动能力检测、跨版本 CI/冒烟测试 |
| 2.0 | Runtime Diagnostics | PIE/Standalone Trace、真实网络运行数据关联、可选 Sandbox |

## 15. 风险清单与处理原则

| 风险 | 优先级 | 处理 |
|---|---|---|
| Sequencer 不易直接驱动独立 Preview World | 极高 | 第 1–2 周做 Spike；未验证前不铺大量 Track |
| UE 5.8 API 与网上旧教程不一致 | 高 | 以 5.8 API 文档和本机源码为准 |
| Anim BP 依赖 Character/Subsystem | 高 | Preview Anim Mode + 依赖诊断 |
| Cue 依赖 ASC / World / 项目上下文 | 高 | 原生 Cue Spike + Adapter |
| Seek 导致重复生成特效 | 高 | 确定性 Evaluate、状态重建、统一清理 |
| MRQ 无法正确评估自定义 Track | 中高 | 录制功能阶段专门验证 Pipeline 集成 |
| Preview 性能与 Runtime 性能混淆 | 高 | 报告严格分开 Preview 与 Runtime |
| Nanite/Lumen 统计口径不统一 | 中高 | 使用引擎原生工具并记录场景/硬件/设置 |
| 兼容性工作量扩大 | 高 | 5.8 单版本 MVP；后续按需求扩展 |
| 用户项目私有依赖 | 高 | Capability Registry + 自定义 Adapter |

## 16. 项目文档维护机制

在插件仓库根目录维护：

- `Docs/PROJECT_OVERVIEW.md`：产品定位、范围、术语。
- `Docs/ARCHITECTURE.md`：模块、依赖、数据流、生命周期。
- `Docs/ROADMAP.md`：阶段、任务、估算、验收。
- `Docs/PROJECT_STATUS.md`：当前阶段、已完成、正在做、阻塞、下一步。
- `Docs/DECISIONS.md`：每个重要架构决策及原因。
- `Docs/COMPATIBILITY_MATRIX.md`：引擎版本和功能兼容情况。
- `Docs/KNOWN_LIMITATIONS.md`：当前不支持的能力和绕过方法。
- `Docs/CHANGELOG.md`：每次可见变更。

每次开发结束更新：
1. 修改了哪些文件。
2. 完成了什么。
3. 如何验证。
4. 当前错误/阻塞。
5. 下一次从哪一步开始。
6. 是否改变架构决策。

**跨聊天恢复提示词：**

“请先阅读我提供的 GAS Previewer 项目文档，尤其是 PROJECT_STATUS、ARCHITECTURE、DECISIONS 和 ROADMAP。不要重新设计已经确定的内容。先总结当前阶段、已完成事项、未解决问题和下一步最小任务；如文档与代码不一致，以当前代码和我提供的最新状态记录为准，并指出差异。”

## 17. 第一周的具体任务

第一周不要写 GAS 逻辑，也不要先做漂亮 UI。先验证开发链路：

**Day 1（约 2.5h）**
- 确认 UE 5.8 安装路径和源码是否可用。
- 创建 C++ 测试项目。
- 创建空 Editor Plugin。
- 编译一次，记录环境和编译器版本。

**Day 2（约 2.5h）**
- 建立 `GASPreviewerCore`、`GASPreviewerEditor`。
- 配置 Build.cs。
- 注册 Editor 模块和菜单入口。
- 编译、打开菜单。

**Day 3（约 2.5h）**
- 创建 Editor Tab / Toolkit。
- 打开独立 Slate 窗口。
- 验证 Dock / 关闭 / 再打开。

**Day 4（约 2.5h）**
- 创建 Preview Scene 和 Viewport。
- 显示一个静态 Mesh 或 Skeletal Mesh。
- 验证 World 和 Actor 清理。

**Day 5（约 2.5h）**
- 添加 Source / Target 两个预览对象。
- 记录 Preview Scene 生命周期。
- 整理本周问题，更新项目状态文档。

第二周再集中处理 Montage、Niagara 和 Sequencer 技术 Spike。

## 18. 官方资料与技术依据

以下以 UE 5.8 官方资料为主。不同小版本的 API 签名和模块依赖仍需本机核验。

1. [Unreal Engine 5.8 Documentation](https://dev.epicgames.com/documentation/en-us/unreal-engine/unreal-engine-5-8-documentation)
2. [UE 5.8 Editor API Modules](https://dev.epicgames.com/documentation/unreal-engine/API/Editor?application_version=5.8)
3. [UE 5.8 ISequencer API](https://dev.epicgames.com/documentation/unreal-engine/API/Editor/Sequencer/ISequencer?application_version=5.8)
4. [Movie Render Pipeline in UE 5.8](https://dev.epicgames.com/documentation/en-us/unreal-engine/movie-render-pipeline-in-unreal-engine)
5. [Unreal Insights](https://dev.epicgames.com/documentation/unreal-engine/unreal-insights-in-unreal-engine)
6. [Performance Profiling and Configuration](https://dev.epicgames.com/documentation/unreal-engine/introduction-to-performance-profiling-and-configuration-in-unreal-engine)
7. [Stat Commands](https://dev.epicgames.com/documentation/unreal-engine/stat-commands-in-unreal-engine)
8. [UE 5.8 release notes](https://www.unrealengine.com/news/unreal-engine-5-8-is-now-available)

---

## 当前项目状态（创建文档时）

**状态：** 方案确认，尚未进入代码实现。  
**目标引擎：** UE 5.8。  
**下一步：** 建立 UE 5.8 C++ 测试项目和双 Editor Module 插件骨架；随后验证 Preview Scene 与 Sequencer 的集成可行性。  
**首个关键风险：** Sequencer 对独立 Preview World 的对象绑定和求值驱动方式。  
**每日投入建议：** 2.5 小时，每周 5 天。  
**MVP 预计：** 14–18 周（约 175–225 小时，含学习与缓冲）。
