// Fill out your copyright notice in the Description page of Project Settings.


#include "NotifyStatePendingMotion.h"

#include "PlayerCharacter.h"



void UNotifyStatePendingMotion::NotifyBegin(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, float TotalDuration, const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyBegin(MeshComp, Animation, TotalDuration, EventReference);	

	APlayerCharacter* PlayerCharacter = Cast<APlayerCharacter>(MeshComp->GetOwner());
	if (PlayerCharacter != nullptr) 
	{
		PlayerCharacter->EnableMotionPending();
		UE_LOG(LogClass, Warning, TEXT("EnableMotionPending"));
	}
}

void UNotifyStatePendingMotion::NotifyEnd(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyEnd(MeshComp, Animation, EventReference);

	APlayerCharacter* PlayerCharacter = Cast<APlayerCharacter>(MeshComp->GetOwner());
	
	if (PlayerCharacter != nullptr)
	{
		PlayerCharacter->DisableMotionPending();
		UE_LOG(LogClass, Warning, TEXT("DisableMotionPending"));
	}
}
