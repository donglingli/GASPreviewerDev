# 预览世界 · PreviewScene

已验证独立创建与销毁。[当前实现](../../../Plugins/GASPreviewer/Source/GASPreviewer/Private/GASPreviewer.cpp)

## 当前实现

GPreviewScene 是文件内 TUniquePtr。CreatePreviewScene 创建 [FGASPreviewScene](../../../Plugins/GASPreviewer/Source/GASPreviewer/Private/Preview/GASPreviewScene.cpp)，从 GetWorld 生成 AActor。Body 以 Actor 为 Outer，加入实例组件列表并设为根，设置 Mesh 后注册。失败分支及 DestroyPreviewScene 调用 Reset。

## 验证与边界

第二步已实现。FGASPreviewScene 创建角色并通过弱引用访问，初始化失败时请求销毁 Actor。截图确认两轮单步、显式销毁与模块重复命令保护。失败回收尚未实测。判空和 SpawnActor 已统一使用 GASPreviewWorld。

0.4.2.3.1.1 第一步已接入。主项目日志确认构造、重复创建保护、析构进入、World_0 CleanupWorld、销毁返回及重复销毁保护。UE 5.8 的 Engine/Public/PreviewScene.h 支持默认构造参数和虚析构。Engine/Private/PreviewScene.cpp 中基类析构调用 Uninitialize。FGASPreviewScene 继承该行为，模块仍独占持有。派生类析构日志只代表进入析构，不能证明世界已完成清理。

用户补测确认销毁后可以重建。ShutdownModule 有清理分支，持有场景退出仍须单独验证。迁移前看 [所有权](../../02-Architecture/Overview.md)。

[功能索引](../../README.md) · [进度](../../STATUS.md)
