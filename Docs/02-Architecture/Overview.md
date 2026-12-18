# 模块、数据流与生命周期

[插件描述](../../Plugins/GASPreviewer/GASPreviewer.uplugin) 定义单一 Editor 模块，Default 加载。[构建文件](../../Plugins/GASPreviewer/Source/GASPreviewer/GASPreviewer.Build.cs) 公开 Core，私有依赖 CoreUObject、Engine、Slate、SlateCore、UnrealEd。

项目约定文件名省略类型前缀，类名保留 UE 前缀。例如 GASPreviewViewport.h 对应 SGASPreviewViewport。

## 当前两条调用路径

[模块入口](../../Plugins/GASPreviewer/Source/GASPreviewer/Private/GASPreviewer.cpp) 实现 [模块接口](../../Plugins/GASPreviewer/Source/GASPreviewer/Public/GASPreviewer.h)。

- StartupModule 注册生成器 → OpenWindow 请求标签页 → SGASPreviewViewport → FGASPreviewViewportClient 和独立场景。
- CreatePreviewScene → 文件静态 GPreviewScene → UWorld → Actor → 骨骼组件 → 单节点动画。DestroyPreviewScene 或模块退出分支释放命令场景。

## 拟议迁移顺序

1. Private/Preview 的 FGASPreviewScene 由模块静态指针持有。角色创建、失败回收、销毁与独立单步测试已迁移。
2. Private/UI 已接入自定义客户端，删除器持有场景引用。手动关闭时已验证客户端先析构，再清理场景。
3. 停止驱动并解除回调后再释放对象。后续时间线需能重新解析绑定，避免缓存上一轮世界的对象。

长期按 UI、应用调度、预览、Sequencer、GAS 集成和诊断分责。物理拆模块按 [决策](../04-Decisions/README.md) 执行。
