#pragma once

#include "SEditorViewport.h"

class SGASPreviewViewport : public SEditorViewport
{
public:
	SLATE_BEGIN_ARGS(SGASPreviewViewport)
		{ }
	SLATE_END_ARGS()

	void Construct(const FArguments& InArgs);

protected:
	virtual TSharedRef<FEditorViewportClient> MakeEditorViewportClient() override;
};

