# 视口与摄像机 · Viewport

已规划。[产品基线](../../01-Design/ProjectPlan.md)

## 计划职责

计划由 SGASPreviewViewport 承载视口，FGASPreviewViewportClient 管理相机与更新。窗口只显示文本时不会绘制角色。

## 验证与边界

先确认空场景来自独立世界，再验证角色可见、循环、暂停和窗口重开。避免同时手动推进与世界 Tick。

[功能索引](../../README.md) · [进度](../../STATUS.md)
