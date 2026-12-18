#include "GASPreviewViewportClient.h"

#include "Preview/GASPreviewScene.h"
#include "Engine/World.h"

#include "GASPreviewerLog.h"

FGASPreviewViewportClient::FGASPreviewViewportClient(FGASPreviewScene& InPreviewScene, const TWeakPtr<SEditorViewport>& InViewportWidget)
	: FEditorViewportClient(nullptr, &InPreviewScene, InViewportWidget)
{
	//开启实时更新
	SetRealtime(true);

	//禁用自动曝光
	EngineShowFlags.SetEyeAdaptation(false);

	//设置相机位置
	SetViewLocation(FVector(-300.f, 0.f, 150.f));

	//设置相机旋转
	SetViewRotation(FRotator(-15.f, 0.f, 0.f));

	UE_LOG(LogGASPreviewer, Display, TEXT("Viewport client constructed. World = %s"), *GetNameSafe(InPreviewScene.GetWorld()));
}

FGASPreviewViewportClient::~FGASPreviewViewportClient()
{
	UE_LOG(LogGASPreviewer, Display, TEXT("Viewport client destructing."));
}

FLinearColor FGASPreviewViewportClient::GetBackgroundColor() const
{
	return FLinearColor(0.025f, 0.045f, 0.080f, 1.f);
}

void FGASPreviewViewportClient::Tick(float DeltaSeconds)
{
	FEditorViewportClient::Tick(DeltaSeconds);

	if (!IsRealtime() || DeltaSeconds <= 0.f)
	{
		return;
	}

	FPreviewScene* Scene = GetPreviewScene();
	if (!Scene)
	{
		return;
	}

	UWorld* GASPreviewWorld = Scene->GetWorld();
	if (!GASPreviewWorld || GASPreviewWorld->bIsTearingDown || GASPreviewWorld->bInTick)
	{
		return;
	}

	GASPreviewWorld->Tick(LEVELTICK_All, DeltaSeconds);
}
