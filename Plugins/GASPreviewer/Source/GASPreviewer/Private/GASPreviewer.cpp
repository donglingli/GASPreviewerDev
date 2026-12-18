// Copyright Epic Games, Inc. All Rights Reserved.

#include "GASPreviewer.h"

#include "Preview/GASPreviewScene.h"
#include "HAL/IConsoleManager.h"

#include "Framework/Docking/TabManager.h"
#include "Widgets/Docking/SDockTab.h"
#include "Widgets/Text/STextBlock.h"

#include "GASPreviewerLog.h"

#define LOCTEXT_NAMESPACE "FGASPreviewerModule"

static TUniquePtr<FGASPreviewScene> GPreviewScene;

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
		UE_LOG(LogGASPreviewer, Warning, TEXT("Preview scene already exists."));
		return;
	}

	GPreviewScene = MakeUnique<FGASPreviewScene>();

	if (!GPreviewScene->CreatePreviewCharacter())
	{
		UE_LOG(LogGASPreviewer, Error, TEXT("Failed to create preview character"));

		GPreviewScene.Reset();
		return;
	}

	if (!GPreviewScene->TestIdleStep())
	{
		UE_LOG(LogGASPreviewer, Error, TEXT("Idle step test failed"));

		GPreviewScene.Reset();
		return;
	}

	UE_LOG(LogGASPreviewer, Display, TEXT("Preview scene created"));
}

static void DestroyPreviewScene()
{
	if (!GPreviewScene)
	{
		UE_LOG(LogGASPreviewer, Warning, TEXT("No preview scene exists."));
		return;
	}

	GPreviewScene.Reset();

	UE_LOG(LogGASPreviewer, Display, TEXT("Preview scene destroyed."));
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
	UE_LOG(LogGASPreviewer, Display, TEXT("Startup Module"));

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
	UE_LOG(LogGASPreviewer, Display, TEXT("Shutdown Module"));
}

#undef LOCTEXT_NAMESPACE
	
IMPLEMENT_MODULE(FGASPreviewerModule, GASPreviewer)