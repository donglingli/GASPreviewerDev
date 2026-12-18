# 编辑器窗口 · EditorIntegration

用户验证打开和停靠。[当前实现](../../../Plugins/GASPreviewer/Source/GASPreviewer/Private/GASPreviewer.cpp)

## 当前实现

模块通过 RegisterNomadTabSpawner 注册 GASPreviewer，OpenPreviewerWindow 调用 TryInvokeTab，SpawnPreviewerTab 返回含 STextBlock 的 SDockTab。ShutdownModule 注销生成器。

## 验证与边界

重复执行 GASPreviewer.OpenWindow，确认只激活一个标签页。关闭后重新打开，再正常退出。菜单入口待开发。

[功能索引](../../README.md) · [进度](../../STATUS.md)
