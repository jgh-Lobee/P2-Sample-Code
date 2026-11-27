// Fill out your copyright notice in the Description page of Project Settings.


#include "NotifyStatePendingTransition.h"

#include "PlayerCharacter.h"


void UNotifyStatePendingTransition::NotifyBegin(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, float TotalDuration, const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyBegin(MeshComp, Animation, TotalDuration, EventReference);

	APlayerCharacter* PlayerCharacter = Cast<APlayerCharacter>(MeshComp->GetOwner());

	if (PlayerCharacter != nullptr)
	{
		PlayerCharacter->EnableMotionPendingTransition();
		UE_LOG(LogClass, Warning, TEXT("EnableMotionPendingTransition"));
	}


}

void UNotifyStatePendingTransition::NotifyTick(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, float FrameDeltaTime, const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyTick(MeshComp, Animation, FrameDeltaTime, EventReference);

	APlayerCharacter* PlayerCharacter = Cast<APlayerCharacter>(MeshComp->GetOwner());

	if (PlayerCharacter != nullptr && PlayerCharacter->GetMotionPendingTransitionEnabled())
	{
		PlayerCharacter->SetEnabledTransitionPendingMotionType(MotionType);
		PlayerCharacter->PlayPendingMotion(MotionType);
	}
}

void UNotifyStatePendingTransition::NotifyEnd(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyEnd(MeshComp, Animation, EventReference);

	APlayerCharacter* PlayerCharacter = Cast<APlayerCharacter>(MeshComp->GetOwner());

	if (PlayerCharacter != nullptr)
	{
		PlayerCharacter->DisableMotionPendingTransition();
		UE_LOG(LogClass, Warning, TEXT("DisableMotionPendingTransition"));
	}
}
