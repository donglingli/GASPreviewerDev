# 时间线与绑定 · Sequencer

待技术验证。[产品基线](../../01-Design/ProjectPlan.md)

## 计划职责

先以一个 Source 角色和最小序列验证 Playback Context、对象解析、求值与销毁。记录绑定在重新创建世界后的行为。

## 验证与边界

同一时刻重复求值不能重复生成对象。逐轨定义时间区间、进入、更新、退出、中途跳转重建与 Stop/Reset 清理。先动画和 Niagara，音频轨可延后。

[功能索引](../../README.md) · [进度](../../STATUS.md)
