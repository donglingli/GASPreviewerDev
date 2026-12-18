#pragma once

#include "EditorViewportClient.h"

class FGASPreviewScene;
class SEditorViewport;

class FGASPreviewViewportClient : public FEditorViewportClient
{
public:
	FGASPreviewViewportClient(FGASPreviewScene& InPreviewScene, const TWeakPtr<SEditorViewport>& InViewportWidget);

	virtual ~FGASPreviewViewportClient() override;

	virtual FLinearColor GetBackgroundColor() const override;

	virtual void Tick(float DeltaSeconds) override;
};

