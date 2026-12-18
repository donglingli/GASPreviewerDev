# 技术经验与排障

## 插件日志分类（已验证）

Private/GASPreviewerLog.h 声明 LogGASPreviewer，GASPreviewer.cpp 文件作用域定义一次。模块与场景输出均已验证，重复前缀已删除。

## 派生类成员隐藏

UE 5.8 PreviewScene.h 第 128 行定义 PreviewWorld，第 92 行 GetWorld() 返回该成员。自由函数迁为成员函数时应核对基类名称。局部变量改名后也要检查使用点，旧名称可能仍解析为基类成员。

## Slate 编译失败

用户看到 StaticAssertCompleteType.h 的 IntelliSense E0842。实际 UBT 报 C2440、C2664，SpawnPreviewerTab 将 TSharedRef 误写成 TShaderRef。FOnSpawnTab 要求返回 TSharedRef<SDockTab>。C2143、C2059 来自 OpenPreviewerWindowCommand 的分号写在外层右括号之前。用户修正后成功开窗。

优先查看 VS 输出的生成日志和首个编译错误。没有证据表明需要修改引擎头文件。声明可查 Runtime/Slate/Public/Framework/Docking/TabManager.h。

## 动画没有持续播放

在 Runtime/Engine/Private/Components/SkeletalMeshComponent.cpp 查 SetUpdateAnimationInEditor 的注册条件，以及 PlayAnimation 的单节点模式。注册后再启用编辑器更新。播放标志不会自行提供时间，手动更新一次只能证明单步推进。详见 [动画](../03-Features/Animation/README.md)。

## 对象归属

Slate 控件用 TSharedRef 表示有效共享引用，当前 FPreviewScene 用 TUniquePtr 管理。UObject 的 Outer 表示归属，不能单靠它推断 GC 保活。迁移时核对 Actor、组件的引用链以及销毁后引用是否有效。
