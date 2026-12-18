#include "GASPreviewScene.h"
#include "Components/SkeletalMeshComponent.h"
#include "Engine/SkeletalMesh.h"
#include "Animation/AnimSequence.h"
#include "Animation/AnimSingleNodeInstance.h"
#include "Engine/World.h"
#include "GameFramework/Actor.h"

#include "GASPreviewerLog.h"


FGASPreviewScene::FGASPreviewScene()
	: FPreviewScene(FPreviewScene::ConstructionValues())
{
	UE_LOG(LogGASPreviewer, Display, TEXT("Preview scene constructed. World = %s"), *GetNameSafe(GetWorld()));
}

FGASPreviewScene::~FGASPreviewScene()
{
	UE_LOG(LogGASPreviewer, Display, TEXT("Preview scene destructing. World = %s"), *GetNameSafe(GetWorld()));

	if (GetWorld())
	{
		DestroyPreviewCharacter();
	}
}

bool FGASPreviewScene::CreatePreviewCharacter()
{
	if (PreviewActor.IsValid())
	{
		UE_LOG(LogGASPreviewer, Warning, TEXT("Preview character already exists."));
		
		return false;
	}

	UWorld* GASPreviewWorld = GetWorld();

	if (!GASPreviewWorld)
	{
		UE_LOG(LogGASPreviewer, Error, TEXT("Preview world is invalid"));

		return false;
	}

	USkeletalMesh* SkeletalMesh = LoadObject<USkeletalMesh>(
		nullptr,
		TEXT("/Game/Assets/HeroCharacter/SK_CharM_Barbarous.SK_CharM_Barbarous")
	);

	UAnimSequence* AnimIdle = LoadObject<UAnimSequence>(
		nullptr,
		TEXT("/Game/Assets/HeroCharacter/Animations/Axe/Hero_Unarmed_Idle.Hero_Unarmed_Idle")
	);

	if (!SkeletalMesh || !AnimIdle)
	{
		UE_LOG(LogGASPreviewer, Error, TEXT("Load failed. SkeletalMesh = %s, AnimIdle = %s"), *GetNameSafe(SkeletalMesh), *GetNameSafe(AnimIdle));
		return false;
	}

	AActor* Actor = GASPreviewWorld->SpawnActor<AActor>(
		AActor::StaticClass(),
		FTransform::Identity
	);
	if (!Actor)
	{
		UE_LOG(LogGASPreviewer, Error, TEXT("Failed to spawn preview actor."));
		return false;
	}

	//将刚创建的Actor保存到成员弱引用中
	PreviewActor = Actor;

	//创建SkeletalMeshComponent
	USkeletalMeshComponent* SMComp = NewObject<USkeletalMeshComponent>(Actor);
	Actor->AddInstanceComponent(SMComp);

	if (!Actor->SetRootComponent(SMComp))
	{
		UE_LOG(LogGASPreviewer, Error, TEXT("Failed to set preview root component."));
		
		DestroyPreviewCharacter();

		return false;
	}

	SMComp->SetSkeletalMeshAsset(SkeletalMesh);
	SMComp->RegisterComponent();

	if (!SMComp->IsRegistered())
	{
		UE_LOG(LogGASPreviewer, Error, TEXT("Preview mesh registration failed."));

		DestroyPreviewCharacter();

		return false;
	}

	PreviewMesh = SMComp;

	SMComp->SetUpdateAnimationInEditor(true);
	SMComp->PlayAnimation(AnimIdle, true);

	UAnimSingleNodeInstance* AnimInstance = SMComp->GetSingleNodeInstance();
	if (!AnimInstance || !SMComp->IsPlaying() || AnimInstance->GetCurrentAsset() != AnimIdle)
	{
		UE_LOG(LogGASPreviewer, Error, TEXT("Idle animation initialization failed."));

		DestroyPreviewCharacter();

		return false;
	}

	UE_LOG(LogGASPreviewer, Display, TEXT("Preview character created. Actor = %s, SkeletalMesh = %s, AnimIdle = %s."), *Actor->GetName(), *SkeletalMesh->GetName(), *AnimIdle->GetName());
	return true;
}

void FGASPreviewScene::DestroyPreviewCharacter()
{
	if (AActor* Actor = PreviewActor.Get())
	{
		UE_LOG(LogGASPreviewer, Display, TEXT("Destroying preview character: %s."), *Actor->GetName());

		if (!Actor->Destroy())
		{
			UE_LOG(LogGASPreviewer, Error, TEXT("Failed to destroy preview character."));
			return;
		}
	}

	PreviewMesh.Reset();
	PreviewActor.Reset();

}

bool FGASPreviewScene::TestIdleStep()
{
	USkeletalMeshComponent* SMComp = PreviewMesh.Get();
	if (!SMComp || !SMComp->IsPlaying())
	{
		UE_LOG(LogGASPreviewer, Error, TEXT("Preview mesh or animation is invalid."));
		return false;
	}

	const float Start = SMComp->GetPosition();
	SMComp->TickAnimation(1.f / 30.f, false);
	SMComp->RefreshBoneTransforms();

	const float End = SMComp->GetPosition();
	UE_LOG(LogGASPreviewer, Display, TEXT("Idle manual step %.4f -> %.4f."), Start, End);

	return End > Start;
}
