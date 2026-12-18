# 预览世界 · PreviewScene

已验证独立创建与销毁。[当前实现](../../../Plugins/GASPreviewer/Source/GASPreviewer/Private/GASPreviewer.cpp)

## 当前实现

GPreviewScene 是文件内 TUniquePtr。CreatePreviewScene 创建 FPreviewScene，从 GetWorld 生成 AActor。Body 以 Actor 为 Outer，加入实例组件列表并设为根，设置 Mesh 后注册。失败分支及 DestroyPreviewScene 调用 Reset。

## 验证与边界

重复创建不能叠加角色。销毁后能重建。ShutdownModule 有清理分支，持有场景退出仍须单独验证。迁移前看 [所有权](../../02-Architecture/Overview.md)。

[功能索引](../../README.md) · [进度](../../STATUS.md)
