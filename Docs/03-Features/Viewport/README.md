# 视口与摄像机 · Viewport

0.4.2.3.2 用户编译运行，截图确认左下角坐标轴，日志确认视口及客户端创建。[视口实现](../../../Plugins/GASPreviewer/Source/GASPreviewer/Private/UI/GASPreviewViewport.cpp)

0.4.2.3.3 已接入 [FGASPreviewViewportClient](../../../Plugins/GASPreviewer/Source/GASPreviewer/Private/UI/GASPreviewViewportClient.cpp)。背景色及坐标轴可见。删除器先删除客户端，再释放场景引用。日志显示 World_0 按序清理，重开为 World_1，命令场景 World_2、World_3 分别销毁。

## 计划职责

0.4.2.3.4 已接入 CreatePreviewCharacter，控件重复配置已移除。截图确认角色可见，日志显示 World_0 关闭后 World_1 重建，每个场景只记录一次角色创建。

## 自动曝光对照 · 2026-12-19

D3D11 / SM5 下，加入世界 Tick 前后均持续闪烁。录屏 9.305、9.338、9.377 秒构图基本固定，蓝色背景暗、亮、暗，标题栏与坐标轴未见同步变化。

用户在 FGASPreviewViewportClient 构造函数中设置 `EngineShowFlags.SetEyeAdaptation(false);` 后确认闪烁和中心光晕均消失。保留此视口级设置及实时 Tick，无需同时关闭 LocalExposure。当前测试验证了有效处理方式，未定位自动曝光内部异常机制。回归时观察固定镜头、缩放和角色出入画面时的背景亮度。

## 验证与边界

0.4.2.3.5 已实现，用户确认 Idle 播放。先调用父类 Tick，再从 GetPreviewScene() 取独立世界，实时模式下推进 LEVELTICK_All。客户端 GetWorld() 可能回退 GWorld，不用作推进目标。拖出问题见 [窗口记录](../EditorIntegration/README.md)。

先确认空场景来自独立世界，再验证角色可见、循环、暂停和窗口重开。避免同时手动推进与世界 Tick。

[功能索引](../../README.md) · [进度](../../STATUS.md)
