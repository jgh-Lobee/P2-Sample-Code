// Fill out your copyright notice in the Description page of Project Settings.

#include "PlayerCharacter.h"

#include "BaseCharacter.h"
#include "InputMappingContext.h"
#include "EnhancedInputSubsystems.h"
#include "EnhancedInputComponent.h"
#include "GameFramework/Controller.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Camera/CameraComponent.h"
#include "Blueprint/WidgetLayoutLibrary.h"

#include <Kismet/KismetMathLibrary.h>
#include <Kismet/KismetSystemLibrary.h>
#include <Kismet/GameplayStatics.h>

APlayerCharacter::APlayerCharacter()
{
	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
}

void APlayerCharacter::BeginPlay()
{
	Super::BeginPlay();

	/* Set Camera */
	PlayerController = Cast<APlayerController>(Controller);

	PlayerMovementComponent = Cast<UCharacterMovementComponent>(GetCharacterMovement());

	if (PlayerController != nullptr)
	{
		PlayerCameraManager = Cast<APlayerCameraManager>(PlayerController->PlayerCameraManager);

		UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem< UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer());
		
		if (Subsystem != nullptr)
		{
			Subsystem->AddMappingContext(DefaultMappingContext, 0);
		}

		if (PlayerCameraManager)
		{
			GetCamera()->SetWorldLocation(GetMesh()->GetSocketLocation("CameraSocket"));

		}

	}

	TEnumAsByte<EObjectTypeQuery> Pawn = UEngineTypes::ConvertToObjectType(ECollisionChannel::ECC_Pawn);
	ObjectTypes.Add(Pawn);

}

void APlayerCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	
	// Tick Event

	if (GetTargetLocked())
	{
		TargetLockedCamera(DeltaTime);
	}

	if (GetInputRotateEnable() && GetIsMoving())
	{
		InputRotate(DeltaTime);
	}


}


void APlayerCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	Input = Cast<UEnhancedInputComponent>(PlayerInputComponent);

	if (Input != nullptr) 
	{


		Input->BindAction(AttackAction, ETriggerEvent::Started, this, &APlayerCharacter::Attack);

		Input->BindAction(DodgeAction, ETriggerEvent::Started, this, &APlayerCharacter::Dodge);

		Input->BindAction(TargetLockAction, ETriggerEvent::Started, this, &APlayerCharacter::TargetLock);

		Input->BindAction(MoveAction, ETriggerEvent::Triggered, this, &APlayerCharacter::Move);
		Input->BindAction(MoveAction, ETriggerEvent::Completed, this, &APlayerCharacter::MoveComplete);

		Input->BindAction(LookAction, ETriggerEvent::Triggered, this, &APlayerCharacter::Look);
	}
	
}

void APlayerCharacter::EnableMotionPending()
{
	bIsPendingMotion = true;
}

void APlayerCharacter::DisableMotionPending()
{
	bIsPendingMotion = false;
}

bool APlayerCharacter::GetMotionPendingEnabled()
{
	return bIsPendingMotion;
}

void APlayerCharacter::EnableMotionPendingTransition()
{
	bIsPendingMotionTranstionEnable = true;
}

void APlayerCharacter::DisableMotionPendingTransition()
{
	bIsPendingMotionTranstionEnable = false;
	ResetPendingMotion();
}

bool APlayerCharacter::GetMotionPendingTransitionEnabled()
{
	return bIsPendingMotionTranstionEnable;
}

void APlayerCharacter::SetPendingMotion(UAnimMontage* PendedMotion)
{
	if (IsCharacterActing())
	{
		if (pendingMotion.IsEmpty())
		{
			pendingMotion.Add(PendedMotion);
		}
	}
}

int APlayerCharacter::GetPendedMotionType()
{

	if (!pendingMotion.IsEmpty())
	{
		if (GetAttackMontages().Contains(pendingMotion[0]))
		{
			return 0;
		}
		else if (GetDodgeMontages().Contains(pendingMotion[0]))
		{
			return 1;
		}
		else if (GetGuardMontages().Contains(pendingMotion[0]))
		{
			return 2;
		}
	}

	return -1;
}

TArray<int> APlayerCharacter::GetEnabledTransitionPendingMotionType()
{
	return EnabledMotionType;
}

void APlayerCharacter::SetEnabledTransitionPendingMotionType(TArray<int>& MotionType)
{
	EnabledMotionType = MotionType;
}

void APlayerCharacter::PlayPendingMotion(TArray<int>& MotionType)
{
	if (bIsPendingMotionTranstionEnable)
	{
		if (!pendingMotion.IsEmpty())
		{
			int PendedMotiontype = GetPendedMotionType();

			for (int type : MotionType)
			{
				if (type == PendedMotiontype)
				{
					switch (type)
					{
					case 0:
						PendedAttack();
						break;

					case 1:
						PendedDodge();
						break;
					default:
						StopAnimMontage();
						break;
					}
					ResetPendingMotion();
				}
			}
		}
	}
}

void APlayerCharacter::ResetPendingMotion()
{
	pendingMotion.Reset();
}


FRotator APlayerCharacter::GetLastInputRotator()
{
	PlayerMovementComponent = Cast<UCharacterMovementComponent>(GetCharacterMovement());

	FRotator Rotator = UKismetMathLibrary::MakeRotator(0, 0, 0);

	if (PlayerMovementComponent != nullptr)
	{
		FVector LastInputVector = PlayerMovementComponent->GetLastInputVector();
		float LastInputYaw = UKismetMathLibrary::Conv_VectorToRotator(LastInputVector).Yaw;
		Rotator = UKismetMathLibrary::MakeRotator(0, 0, LastInputYaw);
		return Rotator;

	}
	else
	{
		return Rotator;
	}
}

bool APlayerCharacter::IsCharacterActing()
{
	if (IsAttacking() || IsDodging() || IsDeflecting() || IsDamaged())
	{
		return true;
	}
	else
	{
		return false;
	}
}

void APlayerCharacter::ResetActingState()
{
	Super::ResetActingState();

	attackCombo = 0;
}

void APlayerCharacter::Attack()
{	
	UAnimMontage* attackMontage = GetAttackMontage(attackCombo);


	if (!CheckCharacterStaminaEmpty())
	{
		if (!IsCharacterActing())
		{
			PlayAttackMotion(attackMontage);
			Super::Attack();
		}
		else
		{
			if (GetMotionPendingEnabled())
			{
				if (GetMotionPendingTransitionEnabled() && GetEnabledTransitionPendingMotionType().Contains(0))
				{
					
					PlayAttackMotion(attackMontage);
				}
				else
				{
					SetPendingMotion(attackMontage);
				}
			}
		}
	}
	
}

void APlayerCharacter::PlayAttackMotion(UAnimMontage* AnimMontage)
{
	Super::PlayAttackMotion(AnimMontage);

	SetMoveCancleState(false);
	SetAttackState(true);

	PlayAnimMontage(AnimMontage);
	
	UpdateCurrStamina(-10.f);
}

void APlayerCharacter::PendedAttack()
{
	SetMoveCancleState(false);
	PlayAttackMotion(pendingMotion[0]);
}
void APlayerCharacter::IncrementAttackCombo()
{
	attackCombo++;

	if (attackCombo > 1)
	{
		attackCombo = 0;
	}
}

void APlayerCharacter::Dodge()
{
	UAnimMontage* DodgeMontage = GetDodgeMontage(idx_dodge);
	
	if (!CheckCharacterStaminaEmpty())
	{
		if (GetIsMoving() && !IsCharacterActing())
		{	
			PlayDodgeMotion();
			Super::Dodge();
		}
		else
		{
			if (GetMotionPendingEnabled())
			{
				if (GetMotionPendingTransitionEnabled() && GetEnabledTransitionPendingMotionType().Contains(1))
				{
					PlayDodgeMotion();

				}
				else
				{
					SetPendingMotion(DodgeMontage);
				}
			}
		}	
	}
	
}

void APlayerCharacter::PendedDodge()
{
	PlayDodgeMotion();

}

void APlayerCharacter::PlayDodgeMotion()
{
	Super::PlayDodgeMotion();

	if (GetIsMoving())
	{
		UAnimMontage* DodgeMontage = GetDodgeMontage(idx_dodge);

		SetMoveCancleState(false);
		SetDodgeState(true);

		SetInputRotateEnable(true);

		PlayAnimMontage(DodgeMontage);
		EnableInvincible(true, GetDodgeInvincibleTime());

	}
	else
	{
		SetDodgeState(false);
	}
}

void APlayerCharacter::EnableInvincible(bool hasDuration, float Time)
{
	SetCharacterInvincible(true);
	if (hasDuration)
	{
 		GetWorldTimerManager().SetTimer(InvincibleTimer, this, &APlayerCharacter::DisableInvincible, Time, false);
	}
}

void APlayerCharacter::DisableInvincible()
{
	SetCharacterInvincible(false);	
	SetInputRotateEnable(false);
}

void APlayerCharacter::SetInputRotateEnable(bool Rotate)
{
	Super::SetInputRotateEnable(Rotate);
}

void APlayerCharacter::InputRotate(float DeltaTime)
{
	Super::InputRotate(DeltaTime);

	SetActorRotation(UKismetMathLibrary::RInterpTo(GetActorRotation(), GetLastInputRotator(), DeltaTime, RotateInterpSpeed));

}

bool APlayerCharacter::IsDeflecting()
{
	bool bIsDeflecting = false;

	for (UAnimMontage* GuardDeflectedMontage : GetGuardMontages())
	{
		if (GetMesh()->GetAnimInstance()->Montage_IsPlaying(GuardDeflectedMontage))
		{
			bIsDeflecting = true;
			break;

		}
		else
		{
			bIsDeflecting = false;
		}
	}

	return bIsDeflecting;
}

void APlayerCharacter::TargetLock()
{
	TArray<AActor*> IgnoreActors;
	TArray<AActor*> FoundActorArray;
	TMap<AEnemyTargetPointActor*, float> Targets;

	IgnoreActors.Add(this);

	if (!GetTargetLocked() || GetIsTargetChanging())
	{
		bool bIsActorFound = UKismetSystemLibrary::SphereOverlapActors(GetWorld(), GetActorLocation(), 3000.f, ObjectTypes, nullptr, IgnoreActors, FoundActorArray);

		if (bIsActorFound)
		{
			for (AActor* FoundActor : FoundActorArray)
			{
				ABaseCharacter* TargetBaseCharacter;
				TargetBaseCharacter = Cast<ABaseCharacter>(FoundActor);

				AEnemyTargetPointActor* EnemyTargetPoint = Cast<AEnemyTargetPointActor>(TargetBaseCharacter->GetThisTargetLockPoint());

				if (EnemyTargetPoint)
				{
					FVector2D ScreenLocation;
					bool bIsSuccess = PlayerController->ProjectWorldLocationToScreen(EnemyTargetPoint->GetActorLocation(), ScreenLocation, false);

					if (bIsSuccess)
					{
						FVector2D ViewportSize = UWidgetLayoutLibrary::GetViewportSize(GetWorld());

						double SizeXMin = ViewportSize.X * .1f;
						double SizeXMax = ViewportSize.X * .9f;

						double SizeYMin = ViewportSize.Y * .1f;
						double SizeYMax = ViewportSize.Y * .9f;

						if (UKismetMathLibrary::InRange_FloatFloat(ScreenLocation.X, SizeXMin, SizeXMax, false, false) && UKismetMathLibrary::InRange_FloatFloat(ScreenLocation.Y, SizeYMin, SizeYMax, false, false))
						{
							if (GetTargetLocked())
							{
								if (GetTargetLockedPoint())
								{
									GetTargetLockedPoint()->TargetLockedPointVisibility(false);
								}

								float CenterPointX = ViewportSize.X * .5f;
								float CenterPointY = ViewportSize.Y * .5f;

								FVector2D CenterPointXY = UKismetMathLibrary::MakeVector2D(CenterPointX, CenterPointY);

								FVector2D LastCameraMovementValue = GetCameraMovementValue();

								double TargetPointX = ScreenLocation.X - CenterPointXY.X;
								double TargetPointY = ScreenLocation.Y - CenterPointXY.Y;
								
								FVector2D TargetPointXY = UKismetMathLibrary::MakeVector2D(TargetPointX, TargetPointY);

								float DistanceFromCameraMovementValue = UKismetMathLibrary::DotProduct2D(LastCameraMovementValue.GetSafeNormal(), TargetPointXY.GetSafeNormal());
								Targets.Add(EnemyTargetPoint, DistanceFromCameraMovementValue);

							}
							else
							{
								float DistanceFromScreenCenter = UKismetMathLibrary::Abs(((ViewportSize.X * .5f) - ScreenLocation.X));

								Targets.Add(EnemyTargetPoint, DistanceFromScreenCenter);
							}
						}
					}
				}
				else
				{
					continue;
				}
			}
			if (GetTargetLocked())
			{
				if (!Targets.IsEmpty())
				{
					Targets.ValueSort([](float A, float B)
						{
							return A > B;
						});
					TArray<AEnemyTargetPointActor*> EnemyTargetPointArr;
					Targets.GenerateKeyArray(EnemyTargetPointArr);
					SetTargetLockedPoint(EnemyTargetPointArr[0]);
					GetTargetLockedPoint()->TargetLockedPointVisibility(true);
					SetTargetLocked(true);
				}
			}
			else
			{
				if (!Targets.IsEmpty())
				{
					Targets.ValueSort([](float A, float B)
						{
							return A < B;
						});
					TArray<AEnemyTargetPointActor*> EnemyTargetPointArr;
					Targets.GenerateKeyArray(EnemyTargetPointArr);
					SetTargetLockedPoint(EnemyTargetPointArr[0]);
					GetTargetLockedPoint()->TargetLockedPointVisibility(true);
					SetTargetLocked(true);
				}
			}

		}	
	}
	else
	{
		SetTargetLocked(false);
		GetTargetLockedPoint()->TargetLockedPointVisibility(false);
		Targets.Empty();
		SetTargetLockedPoint(nullptr);
	}
}

void APlayerCharacter::RotateToTarget()
{
	if (!IsDodging() && GetTargetLockedActor())
	{
		FRotator Target = UKismetMathLibrary::FindLookAtRotation(GetActorLocation(), GetTargetLockedActor()->GetActorLocation());

		// Don't Make Character Tilted To Front
		FRotator RotateTarget = UKismetMathLibrary::MakeRotator(Target.Roll, 0, Target.Yaw);

		SetActorRotation(RotateTarget);
	}
}

void APlayerCharacter::RotateToTargetSmooth()
{
	if (!IsDodging() && GetTargetLockedActor())
	{
		FRotator Target = UKismetMathLibrary::FindLookAtRotation(GetActorLocation(), GetTargetLockedActor()->GetActorLocation());

		FRotator RotateInterp = UKismetMathLibrary::RInterpTo(GetActorRotation(), Target, UGameplayStatics::GetWorldDeltaSeconds(GetWorld()), RotateInterpSpeed);

		// Don't Make Character Tilted To Front
		FRotator RotateTarget = UKismetMathLibrary::MakeRotator(RotateInterp.Roll, 0, RotateInterp.Yaw);

		SetActorRotation(RotateTarget);
	}	
}

void APlayerCharacter::TargetLockedCamera(float DeltaTime)
{
	if (GetTargetLocked() && GetTargetLockedPoint())
	{
		if (PlayerController)
		{
			FVector ActorTargetLocation = UKismetMathLibrary::MakeVector(GetTargetLockedPoint()->GetActorLocation().X, GetTargetLockedPoint()->GetActorLocation().Y, GetTargetLockedPoint()->GetActorLocation().Z - 130);

			FRotator Target = UKismetMathLibrary::FindLookAtRotation(GetActorLocation() , ActorTargetLocation);

			FRotator TaragetInterpYaw= UKismetMathLibrary::RInterpTo(PlayerController->K2_GetActorRotation(), Target, DeltaTime, LockedCameraRotInterp);

			FRotator TaragetInterpPitch = UKismetMathLibrary::RInterpTo(PlayerController->K2_GetActorRotation(), Target, DeltaTime, 2.f);

			FRotator TargetRotation = UKismetMathLibrary::MakeRotator(PlayerController->K2_GetActorRotation().Roll, TaragetInterpPitch.Pitch, TaragetInterpYaw.Yaw);

			PlayerController->SetControlRotation(TargetRotation);
		}
	}
}

ABaseCharacter* APlayerCharacter::GetTargetLockedActor()
{
	if (GetTargetLockedPoint())
	{
		return GetTargetLockedPoint()->GetTargetPointOwner();
	}
	else
	{
		return nullptr;
	}
}

void APlayerCharacter::Move(const FInputActionValue& Value)
{
	if (GetMoveCancleState())
	{
		StopAnimMontage();
		SetMoveCancleState(false);
		ResetActingState();
	}

	if (PlayerController && GetIsMovingEnable())
	{
		float ActionValueX = Value.Get<FVector2D>().X;
		float ActionValueY = Value.Get<FVector2D>().Y;

		const FRotator Rotation = PlayerController->GetControlRotation();
		const FRotator YawRotation(0, Rotation.Yaw, 0);
		const FRotator ForwardRotation(0, Rotation.Yaw, Rotation.Roll);

		FVector RightVector = UKismetMathLibrary::GetRightVector(YawRotation);
		FVector ForwardVector = UKismetMathLibrary::GetForwardVector(ForwardRotation);

		AddMovementInput(ForwardVector, ActionValueY);
		AddMovementInput(RightVector, ActionValueX);
	}

	bIsMoving = true;

}

void APlayerCharacter::MoveComplete(const FInputActionValue& Value)
{
	bIsMoving = false;
}

bool APlayerCharacter::GetIsMoving()
{
	return bIsMoving;
}

void APlayerCharacter::Idle()
{
	SetMoveCancleState(false);
	SetAttackState(false);
	SetDodgeState(false);
}

void APlayerCharacter::Look(const FInputActionValue& Value)
{
	if (PlayerController)
	{
		float ActionValueX = Value.Get<FVector2D>().X;
		float ActionValueY = Value.Get<FVector2D>().Y;

		if (!GetTargetLocked()) 
		{
			AddControllerYawInput(ActionValueX);
			AddControllerPitchInput(ActionValueY);

		}
		else
		{
			// Switching Target When Target Locked
			if (UKismetMathLibrary::Abs(ActionValueX) > 0.9 || UKismetMathLibrary::Abs(ActionValueY) > 0.9)
			{
				
				FVector2D InputValue = UKismetMathLibrary::MakeVector2D(ActionValueX, ActionValueY);

				SetCameraMovementValue(InputValue);
								
				if (!GetIsTargetChanging())
				{
					SetIsTargetChanging(true);
					TargetLock();
				}
			}
			else if (UKismetMathLibrary::Abs(ActionValueX) < 0.3 || UKismetMathLibrary::Abs(ActionValueY) < 0.3)
			{
				SetIsTargetChanging(false);
			}
		}
	}
}

void APlayerCharacter::SetCameraMovementValue(FVector2D Value)
{
	CameraMovementValue = Value;
}

FVector2D APlayerCharacter::GetCameraMovementValue()
{
	return CameraMovementValue;
}

void APlayerCharacter::SetIsTargetChanging(bool bIsChanging)
{
	bIsTargetChanging = bIsChanging;
}

bool APlayerCharacter::GetIsTargetChanging()
{
	return bIsTargetChanging;
}

void APlayerCharacter::SetMoveCancleState(bool State)
{
	bCanMoveCancle = State;
}

bool APlayerCharacter::GetMoveCancleState()
{
	return bCanMoveCancle;
}

bool APlayerCharacter::IsDamaged()
{
	bool bIsDamaged = false;

	for (UAnimMontage* DamagedMontage : DamagedMontages)
	{
		if (GetMesh()->GetAnimInstance()->Montage_IsPlaying(DamagedMontage))
		{
			bIsDamaged = true;
			break;

		}
		else
		{
			bIsDamaged = false;
		}
	}

	return bIsDamaged;
}
