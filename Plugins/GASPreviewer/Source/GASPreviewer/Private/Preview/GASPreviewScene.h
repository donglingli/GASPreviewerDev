#pragma once

#include "PreviewScene.h"
#include "UObject/WeakObjectPtrTemplates.h"

class AActor;
class USkeletalMeshComponent;

class FGASPreviewScene : public FPreviewScene
{
public:
	FGASPreviewScene();

	virtual ~FGASPreviewScene() override;

	bool CreatePreviewCharacter();

	void DestroyPreviewCharacter();

	bool TestIdleStep();

private:
	TWeakObjectPtr<AActor> PreviewActor;
	TWeakObjectPtr<USkeletalMeshComponent> PreviewMesh;
};

