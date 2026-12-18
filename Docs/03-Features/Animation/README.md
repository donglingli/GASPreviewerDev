# 角色与动画 · Animation

主项目迁移后两次单步均为 0.0000 → 0.0333 秒。[当前实现](../../../Plugins/GASPreviewer/Source/GASPreviewer/Private/Preview/GASPreviewScene.cpp)

## 当前实现

用户确认 Idle 在视口持续播放。仅由视口客户端推进其预览世界，保留命令场景的 TestIdleStep。

初始化已移入 FGASPreviewScene::CreatePreviewCharacter，单步验证拆为 TestIdleStep，仅由测试命令调用。

CreatePreviewCharacter 加载 /Game/Assets/HeroCharacter/SK_CharM_Barbarous 和同目录 Animations/Axe/Hero_Unarmed_Idle。注册后调用 SetUpdateAnimationInEditor(true)、PlayAnimation(Idle, true)，检查单节点实例及当前资产。

## 验证与边界

两轮 TickAnimation(1.f / 30.f, false) 与 RefreshBoneTransforms 后记录 0.0000 → 0.0333 秒。每轮只推进一次。Jog 已迁入，Montage 和轨道控制待测。

[功能索引](../../README.md) · [进度](../../STATUS.md)
