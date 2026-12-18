#include "GASPreviewViewport.h"

#include "GASPreviewViewportClient.h"
#include "Preview/GASPreviewScene.h"

#include "GASPreviewerLog.h"

void SGASPreviewViewport::Construct(const FArguments& InArgs)
{
	UE_LOG(LogGASPreviewer, Display, TEXT("Construction GAS preview viewport."));

	//调用父类视口初始化逻辑
	SEditorViewport::Construct(SEditorViewport::FArguments());
}

TSharedRef<FEditorViewportClient> SGASPreviewViewport::MakeEditorViewportClient()
{
	//创建PreviewScene
	TSharedPtr<FGASPreviewScene> GASPreviewScene = MakeShared<FGASPreviewScene>();

	if (!GASPreviewScene->CreatePreviewCharacter())
	{
		UE_LOG(LogGASPreviewer, Error, TEXT("Failed to create viewport preview character."));
	}

	//创建ViewportClient对象
	TSharedRef<FGASPreviewViewportClient> ViewportClient(
		new FGASPreviewViewportClient(*GASPreviewScene, SharedThis(this)),
		[GASPreviewScene](FGASPreviewViewportClient* ClientToDelete) mutable
		{
			delete ClientToDelete;

			//手动管理释放时机
			GASPreviewScene.Reset();
		}
	);

	UE_LOG(LogGASPreviewer, Display, TEXT("GAS preview viewport client created."));

	return ViewportClient;
}