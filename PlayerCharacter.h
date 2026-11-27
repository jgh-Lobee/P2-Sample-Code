// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BaseCharacter.h"
#include "InputActionValue.h"
#include "EnhancedInputSubsystems.h"
#include "EnhancedInputComponent.h"
#include "EnemyTargetPointActor.h"

#include "PlayerCharacter.generated.h"

UCLASS()
class P2_API APlayerCharacter : public ABaseCharacter
{
	GENERATED_BODY()

public:
	APlayerCharacter();

	bool IsDamaged();

	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	void EnableMotionPending();
	void DisableMotionPending();
	bool GetMotionPendingEnabled();
	void EnableMotionPendingTransition();
	void DisableMotionPendingTransition();
	bool GetMotionPendingTransitionEnabled();
	void SetPendingMotion(UAnimMontage* PendedMotion);
	int GetPendedMotionType();

	TArray<int> GetEnabledTransitionPendingMotionType();
	void SetEnabledTransitionPendingMotionType(TArray<int>& MotionType);

	void PlayPendingMotion(TArray<int>& MotionType);

	void ResetPendingMotion();

	FRotator GetLastInputRotator();

	// Play Attack Animation
	virtual void Attack() override;
	virtual void PlayAttackMotion(UAnimMontage* AnimMontage) override;
	void PendedAttack();
	UFUNCTION(BlueprintCallable)
	void IncrementAttackCombo();

	// Play Dodge Animation
	virtual void Dodge() override;
	void PendedDodge();
	virtual void PlayDodgeMotion() override;


	bool IsDeflecting();

	virtual void TargetLock() override;
	virtual void RotateToTarget() override;
	virtual void RotateToTargetSmooth() override;

	void TargetLockedCamera(float DeltaTime);
	ABaseCharacter* GetTargetLockedActor();

	void Move(const FInputActionValue& Value);
	// Player Stopped Move
	void MoveComplete(const FInputActionValue& Value);
	bool GetIsMoving();

	virtual void Idle() override;

	// Move Camera
	void Look(const FInputActionValue& Value);
	void SetCameraMovementValue(FVector2D Value);
	FVector2D GetCameraMovementValue();

	void SetIsTargetChanging(bool bIsChanging);
	bool GetIsTargetChanging();

	// Enable player to cancle motion
	UFUNCTION(BlueprintCallable, Category = "PlayerCharacter | Input")
	void SetMoveCancleState(bool State);
	bool GetMoveCancleState();

	// player is acting
	UFUNCTION(BlueprintPure, Category = "PlayerCharcter | Acting")
	virtual bool IsCharacterActing() override;

	virtual void ResetActingState() override;

	void EnableInvincible(bool hasDuration, float Time);
	void DisableInvincible();

	virtual void SetInputRotateEnable(bool Rotate) override;

	virtual void InputRotate(float DeltaTime) override;

private:

	int attackCombo = 0;
	int idx_dodge = 0;

	UPROPERTY(EditAnywhere, Category = "PlayerCharacter | Health")
	TArray<UAnimMontage*> DamagedMontages;

	UPROPERTY(EditAnywhere, Category = "PlayerCharacter | Input")
	class UInputMappingContext* DefaultMappingContext;

	UPROPERTY(EditAnywhere, Category = "PlayerCharacter | Input")
	class UInputAction* AttackAction;

	UPROPERTY(EditAnywhere, Category = "PlayerCharacter | Input")
	class UInputAction* DodgeAction;

	UPROPERTY(EditAnywhere, Category = "PlayerCharacter | Input")
	class UInputAction* MoveAction;

	UPROPERTY(EditAnywhere, Category = "PlayerCharacter | Input")
	class UInputAction* LookAction;
	UPROPERTY(EditAnywhere, Category = "PlayerCharacter | Input")
	class UInputAction* TargetLockAction;

	FTimerHandle InvincibleTimer;
	
	UCharacterMovementComponent* PlayerMovementComponent;
	APlayerController* PlayerController;
	APlayerCameraManager* PlayerCameraManager;

	UEnhancedInputComponent* Input;

	bool bCanMoveCancle;

	bool bIsMoving;

	bool bIsPendingMotion;
	
	bool bIsPendingMotionTranstionEnable;

	TArray<UAnimMontage*> pendingMotion;

	float RotateInterpSpeed = 10.f;

	TArray<TEnumAsByte<EObjectTypeQuery>> ObjectTypes;
	float LockedCameraRotInterp = 5.f;

	FVector2D CameraMovementValue;
	bool bIsTargetChanging = false;

	TArray<int> EnabledMotionType;
	


protected:	
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;

};