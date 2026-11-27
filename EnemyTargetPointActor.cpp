// Fill out your copyright notice in the Description page of Project Settings.


#include "EnemyTargetPointActor.h"
#include "Components/WidgetComponent.h"
#include <Subsystems/PanelExtensionSubsystem.h>

// Sets default values
AEnemyTargetPointActor::AEnemyTargetPointActor()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	TargetPointWidget = CreateDefaultSubobject<UWidgetComponent>(TEXT("WidgetComponent"));

	RootComponent = TargetPointWidget;
}

// Called when the game starts or when spawned
void AEnemyTargetPointActor::BeginPlay()
{
	Super::BeginPlay();

	TargetPointWidget->SetVisibility(false);
}

// Called every frame
void AEnemyTargetPointActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void AEnemyTargetPointActor::SetTargetPointOwner(ABaseCharacter* Character)
{
	TargetPointOwner = Character;
}

void AEnemyTargetPointActor::TargetLockedPointVisibility(bool Visibility)
{
	if (TargetPointWidget)
	{
		TargetPointWidget->SetVisibility(Visibility);
	}
}

ABaseCharacter* AEnemyTargetPointActor::GetTargetPointOwner()
{
	return TargetPointOwner;
}

