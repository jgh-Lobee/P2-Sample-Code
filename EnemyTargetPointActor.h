// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"

#include "EnemyTargetPointActor.generated.h"

UCLASS()
class P2_API AEnemyTargetPointActor : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AEnemyTargetPointActor();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	void SetTargetPointOwner(ABaseCharacter* Character);

	void TargetLockedPointVisibility(bool Visibility);

	UFUNCTION(BlueprintPure, Category = "EnemyTargetPointActor", meta = (AllowPrivateAccess = "true"))
	ABaseCharacter* GetTargetPointOwner();

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = UI)
	TSubclassOf<class UUserWidget> TargetPointWidgetClass;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<class UWidgetComponent> TargetPointWidget;
private:
	ABaseCharacter* TargetPointOwner;
};
