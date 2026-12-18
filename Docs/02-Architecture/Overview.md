# 模块、数据流与生命周期

[插件描述](../../Plugins/GASPreviewer/GASPreviewer.uplugin) 定义单一 Editor 模块，Default 加载。[构建文件](../../Plugins/GASPreviewer/Source/GASPreviewer/GASPreviewer.Build.cs) 公开 Core，私有依赖 CoreUObject、Engine、Slate、SlateCore。

## 当前两条调用路径

[模块入口](../../Plugins/GASPreviewer/Source/GASPreviewer/Private/GASPreviewer.cpp) 实现 [模块接口](../../Plugins/GASPreviewer/Source/GASPreviewer/Public/GASPreviewer.h)。

- StartupModule 注册生成器 → OpenWindow 请求标签页 → SpawnPreviewerTab 创建文本。注销生成器与关闭已有标签页是两件事。
- CreatePreviewScene → 文件静态 GPreviewScene → UWorld → Actor → 骨骼组件 → 单节点动画。DestroyPreviewScene 或模块退出分支释放场景。关闭文本标签页不会释放这套独立测试场景。

## 拟议迁移顺序

1. Private/Preview 下新增 FGASPreviewScene，先由命令持有。迁移创建、失败回收和角色销毁，保留单步测试。
2. Private/UI 下逐步引入视口和客户端。拟由视口持有场景，客户端只在场景有效时访问。切换前验证销毁顺序，避免旧销毁命令释放正在绘制的场景。
3. 停止驱动并解除回调后再释放对象。后续时间线需能重新解析绑定，避免缓存上一轮世界的对象。

长期按 UI、应用调度、预览、Sequencer、GAS 集成和诊断分责。物理拆模块按 [决策](../04-Decisions/README.md) 执行。
