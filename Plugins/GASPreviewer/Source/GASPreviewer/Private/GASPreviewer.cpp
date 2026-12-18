// Copyright Epic Games, Inc. All Rights Reserved.

#include "GASPreviewer.h"

#include "Components/SkeletalMeshComponent.h"
#include "Engine/SkeletalMesh.h"
#include "Animation/AnimSequence.h"
#include "Animation/AnimSingleNodeInstance.h"
#include "PreviewScene.h"
#include "Engine/World.h"
#include "GameFramework/Actor.h"
#include "HAL/IConsoleManager.h"

#include "Framework/Docking/TabManager.h"
#include "Widgets/Docking/SDockTab.h"
#include "Widgets/Text/STextBlock.h"

#include "GASPreviewerLog.h"

#define LOCTEXT_NAMESPACE "FGASPreviewerModule"

static TUniquePtr<FPreviewScene> GPreviewScene;

static const FName GASPreviewerTabName(TEXT("GASPreviewer"));

DEFINE_LOG_CATEGORY(LogGASPreviewer);

static TSharedRef<SDockTab> SpawnPreviewerTab(const FSpawnTabArgs& Args)
{
	return SNew(SDockTab)
		.TabRole(ETabRole::NomadTab)
		[
			SNew(STextBlock)
				.Text(LOCTEXT(
					"PreviewerWelcomeText",
					"GAS Previewer"
				))
		];
}

static void OpenPreviewerWindow()
{
	FGlobalTabmanager::Get()->TryInvokeTab(FTabId(GASPreviewerTabName));
}

static void CreatePreviewScene()
{
	if (GPreviewScene.IsValid())
	{
		UE_LOG(LogTemp, Warning, TEXT("GAS Previewer: Preview scene already exists."));
		return;
	}

	GPreviewScene = MakeUnique<FPreviewScene>(FPreviewScene::ConstructionValues());

	UWorld* PreviewWorld = GPreviewScene->GetWorld();
	if (!PreviewWorld)
	{
		UE_LOG(LogTemp, Error, TEXT("GAS Previewer: Failed to create preview world"));

		GPreviewScene.Reset();
		return;
	}

	//创建简单测试的Actor
	AActor* TestActor = PreviewWorld->SpawnActor<AActor>(AActor::StaticClass(), FTransform::Identity);
	if (!TestActor)
	{
		UE_LOG(LogTemp, Error, TEXT("GAS Previewer: Failed to spawn test actor"));

		GPreviewScene.Reset();
		return;
	}

	USkeletalMesh* Mesh = LoadObject<USkeletalMesh>(nullptr, TEXT("/Game/Assets/HeroCharacter/SK_CharM_Barbarous.SK_CharM_Barbarous"));
	UAnimSequence* Idle = LoadObject<UAnimSequence>(nullptr, TEXT("/Game/Assets/HeroCharacter/Animations/Axe/Hero_Unarmed_Idle.Hero_Unarmed_Idle"));
	if (!Mesh || !Idle)
	{
		UE_LOG(LogTemp, Error, TEXT("GAS Previewer: Load failed Mesh=%s Idle=%s"), *GetNameSafe(Mesh), *GetNameSafe(Idle));
		GPreviewScene.Reset();
		return;
	}

	USkeletalMeshComponent* Body = NewObject<USkeletalMeshComponent>(TestActor);
	TestActor->AddInstanceComponent(Body);
	TestActor->SetRootComponent(Body);
	Body->SetSkeletalMeshAsset(Mesh);
	Body->RegisterComponent();
	if (!Body->IsRegistered())
	{
		UE_LOG(LogTemp, Error, TEXT("GAS Previewer: Mesh registration failed"));
		GPreviewScene.Reset();
		return;
	}

	Body->SetUpdateAnimationInEditor(true);
	Body->PlayAnimation(Idle, true);
	if (!Body->IsPlaying() || !Body->GetSingleNodeInstance() || Body->GetSingleNodeInstance()->GetCurrentAsset() != Idle)
	{
		UE_LOG(LogTemp, Error, TEXT("GAS Previewer: Idle playback failed"));
		GPreviewScene.Reset();
		return;
	}

	// One explicit step tests playback without a viewport driving the world.
	const float Start = Body->GetPosition();
	Body->TickAnimation(1.f / 30.f, false);
	Body->RefreshBoneTransforms();
	UE_LOG(LogTemp, Display, TEXT("GAS Previewer: Mesh=%s Idle=%s manual step %.4f -> %.4f"),
		*Mesh->GetName(), *Idle->GetName(), Start, Body->GetPosition());

	UE_LOG(LogTemp, Display, TEXT("GAS Previewer: Preview scene created"));

	UE_LOG(LogTemp, Display, TEXT("GAS Previewer: Preview World: %s"), *PreviewWorld->GetName());

	UE_LOG(LogTemp, Display, TEXT("GAS Previewer: Preview World Type: %d"), static_cast<int32>(PreviewWorld->WorldType));

	UE_LOG(LogTemp, Display, TEXT("GAS Previewer: Test Actor: %s"), *TestActor->GetName());
}

static void DestroyPreviewScene()
{
	if (!GPreviewScene)
	{
		UE_LOG(LogTemp, Warning, TEXT("GAS Previewer: No preview scene exist."));
		return;
	}

	GPreviewScene.Reset();

	UE_LOG(LogTemp, Display, TEXT("GAS Previewer: Preview scene destroyed."));
}

static FAutoConsoleCommand CreatePreviewSceneCommand(
	TEXT("GASPreviewer.CreatePreviewScene"),
	TEXT("Create a GAS Previewer test preview scene"),
	FConsoleCommandDelegate::CreateStatic(&CreatePreviewScene)
);

static FAutoConsoleCommand DestroyPreviewSceneCommand(
	TEXT("GASPreviewer.DestroyPreviewScene"),
	TEXT("Destroy a GAS Previewer test preview scene"),
	FConsoleCommandDelegate::CreateStatic(&DestroyPreviewScene)
);

static FAutoConsoleCommand OpenPreviewerWindowCommand(
	TEXT("GASPreviewer.OpenWindow"),
	TEXT("Open the GAS Previewer window"),
	FConsoleCommandDelegate::CreateStatic(&OpenPreviewerWindow)
);

void FGASPreviewerModule::StartupModule()
{
	// This code will execute after your module is loaded into memory; the exact timing is specified in the .uplugin file per-module
	UE_LOG(LogTemp, Display, TEXT("GAS Previewer Startup Module"));

	FGlobalTabmanager::Get()->RegisterNomadTabSpawner(
		GASPreviewerTabName,
		FOnSpawnTab::CreateStatic(&SpawnPreviewerTab)
	).SetDisplayName(LOCTEXT("GASPreviewerTabTitle", "GAS Previewer")).SetMenuType(ETabSpawnerMenuType::Hidden);
}

void FGASPreviewerModule::ShutdownModule()
{
	// This function may be called during shutdown to clean up your module.  For modules that support dynamic reloading,
	// we call this function before unloading the module.

	FGlobalTabmanager::Get()->UnregisterNomadTabSpawner(GASPreviewerTabName);

	if (GPreviewScene)
	{
		DestroyPreviewScene();
	}
	UE_LOG(LogTemp, Display, TEXT("GAS Previewer Shutdown Module"));
}

#undef LOCTEXT_NAMESPACE
	
IMPLEMENT_MODULE(FGASPreviewerModule, GASPreviewer)