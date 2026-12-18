# 编辑器窗口 · EditorIntegration

用户验证打开和停靠。[当前实现](../../../Plugins/GASPreviewer/Source/GASPreviewer/Private/GASPreviewer.cpp)

## 当前实现

模块通过 RegisterNomadTabSpawner 注册 GASPreviewer，OpenPreviewerWindow 调用 TryInvokeTab，SpawnPreviewerTab 返回含 SGASPreviewViewport 的 SDockTab。ShutdownModule 注销生成器。

## 验证与边界

2026-12-19 本地时间，停靠页拖出松手时 VS 在 SceneViewport.cpp:555 中断。绘制窗口与 FindWindow 查得的宿主不同。用户按 F5 后恢复，日志第 568 帧两条记录对应同次 ensure，后续推进至 576 帧。怀疑拖动装饰窗口迁移时序，具体视口和窗口身份未确定。复现时检查客户端动态类型及两个窗口标题，对照原生资产视口。与闪烁关系未知。

重复执行 GASPreviewer.OpenWindow，确认只激活一个标签页。关闭后重新打开，再正常退出。菜单入口待开发。

[功能索引](../../README.md) · [进度](../../STATUS.md)
