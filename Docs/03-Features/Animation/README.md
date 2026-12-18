# 角色与动画 · Animation

独立副本验证单步。[当前实现](../../../Plugins/GASPreviewer/Source/GASPreviewer/Private/GASPreviewer.cpp)

## 当前实现

CreatePreviewScene 加载 /Game/Assets/HeroCharacter/SK_CharM_Barbarous 和同目录 Animations/Axe/Hero_Unarmed_Idle。注册后调用 SetUpdateAnimationInEditor(true)、PlayAnimation(Idle, true)，检查单节点实例及当前资产。

## 验证与边界

两轮 TickAnimation(1.f / 30.f, false) 与 RefreshBoneTransforms 后记录 0.0000 → 0.0333 秒。每轮只推进一次。保留测试入口到迁移完成。Jog 已迁入，持续循环、Montage 和轨道控制待测。

[功能索引](../../README.md) · [进度](../../STATUS.md)
