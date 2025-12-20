// Fill out your copyright notice in the Description page of Project Settings.


#include "Character/HeroCharacter.h"

#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/Input/ShooterInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "PSGameplayTags.h"
#include "Components/SceneComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "DataAssets/StartUpData/DataAsset_OnStartUpDataBase.h"

AHeroCharacter::AHeroCharacter()
{
	PrimaryActorTick.bCanEverTick = true;
	bUseControllerRotationYaw = false;
	bUseControllerRotationPitch = false;
	bUseControllerRotationRoll = false;

	if (UCharacterMovementComponent* MovementComponent = GetCharacterMovement())
	{
		MovementComponent->NavAgentProps.bCanCrouch = true;
		MovementComponent->NavAgentProps.bCanJump = true;
		MovementComponent->bOrientRotationToMovement = false;
	}

	YawPivot = CreateDefaultSubobject<USceneComponent>(TEXT("YawPivot"));
	YawPivot->SetupAttachment(GetCapsuleComponent());

	PitchPivot = CreateDefaultSubobject<USceneComponent>(TEXT("PitchPivot"));
	PitchPivot->SetupAttachment(YawPivot);
	
	Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
	Camera->SetupAttachment(PitchPivot);
	Camera->bUsePawnControlRotation = false;

	ArmsMesh = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("ArmsMesh"));
	ArmsMesh->SetupAttachment(PitchPivot);
	ArmsMesh->SetOnlyOwnerSee(true);
	ArmsMesh->bCastDynamicShadow = false;
	ArmsMesh->CastShadow = false;
	ArmsMesh->VisibilityBasedAnimTickOption = EVisibilityBasedAnimTickOption::AlwaysTickPoseAndRefreshBones; // ЧТО ЭТО?
	ArmsMesh->AddLocalRotation(FRotator(0, -90.0f, 0));

	// Weapon = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("Weapon"));
	// Weapon->SetupAttachment(ArmsMesh);
	// Weapon->SetOnlyOwnerSee(true);
	// Weapon->bCastDynamicShadow = false;
	// Weapon->CastShadow = false;
	
}

void AHeroCharacter::BeginPlay()
{
	Super::BeginPlay();

	JumpMaxHoldTime = JumpDuration;
	JumpMaxCount = JumpCounts;

	//AttachWeaponToArmsSocket();
	CalibrateArmsToCameraByHeadSocket();
}

void AHeroCharacter::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	FRotator Rotation = GetControlRotation();
	const float RelYaw = FRotator::NormalizeAxis(Rotation.Yaw - GetActorRotation().Yaw);

	YawPivot->SetRelativeRotation(FRotator(0.f, RelYaw, 0.f));
	PitchPivot->SetRelativeRotation(FRotator(Rotation.Pitch, 0, 0));
}

void AHeroCharacter::SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent)
{
	checkf(InputConfig, TEXT("Input config data asset is null"))
	ULocalPlayer* LocalPlayer = GetController<APlayerController>()->GetLocalPlayer();
	checkf(LocalPlayer, TEXT("Local player is null"))
	
	UEnhancedInputLocalPlayerSubsystem* Subsystem =
		ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(LocalPlayer);
	checkf(Subsystem, TEXT("Subsystem is null"));
	
	Subsystem->AddMappingContext(InputConfig->InputMappingContext, 0);

	UShooterInputComponent* ALInputComponent = CastChecked<UShooterInputComponent>(PlayerInputComponent);
	ALInputComponent->BindInputAction(InputConfig, PSGameplayTags::InputTag_Move, ETriggerEvent::Triggered,
		this, &ThisClass::Input_Move);
	ALInputComponent->BindInputAction(InputConfig, PSGameplayTags::InputTag_Look, ETriggerEvent::Triggered,
		this, &ThisClass::Input_Look);
	ALInputComponent->BindInputAction(InputConfig, PSGameplayTags::InputTag_Run, ETriggerEvent::Triggered,
		this, &ThisClass::Input_RunTriggered);
	ALInputComponent->BindInputAction(InputConfig, PSGameplayTags::InputTag_Run, ETriggerEvent::Completed,
		this, &ThisClass::Input_RunCompleted);
	ALInputComponent->BindInputAction(InputConfig, PSGameplayTags::InputTag_Jump, ETriggerEvent::Triggered,
		this, &ThisClass::Input_JumpTriggered);
	ALInputComponent->BindInputAction(InputConfig, PSGameplayTags::InputTag_Jump, ETriggerEvent::Completed,
		this, &ThisClass::Input_JumpCompleted);
	ALInputComponent->BindInputAction(InputConfig, PSGameplayTags::InputTag_Aim, ETriggerEvent::Triggered,
		this, &ThisClass::Input_AimTriggered);
	ALInputComponent->BindInputAction(InputConfig, PSGameplayTags::InputTag_Aim, ETriggerEvent::Completed,
		this, &ThisClass::Input_AimCompleted);
}

USkeletalMeshComponent* AHeroCharacter::GetMeshToAttachWeapon() const
{
	return GetArmsMesh();
}

void AHeroCharacter::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);
	if (!CharacterOnStartUpData.IsNull())
	{
		if (UDataAsset_OnStartUpDataBase* LoadedOnStartUpData = CharacterOnStartUpData.LoadSynchronous())
		{
			LoadedOnStartUpData->GiveToAbilitySystemComponent(AbilitySystemComponent);
		}
	}
}

void AHeroCharacter::CalibrateArmsToCameraByHeadSocket()
{
	if (!ArmsMesh || !Camera)
	{
		return;
	}

	if (HeadSocketName.IsNone() || !ArmsMesh->DoesSocketExist(HeadSocketName))
	{
		return;
	}
	
	const FVector CameraTargetInPivotSpace = Camera->GetRelativeLocation();
	
	const FVector HeadLocalInArms = ArmsMesh
		->GetSocketTransform(HeadSocketName, RTS_Component)
		.GetLocation();
	
	const FRotator ArmsRelRot = ArmsMesh->GetRelativeRotation();
	const FVector HeadInPivotSpace = ArmsRelRot.RotateVector(HeadLocalInArms);

	const FVector NewArmsRelLoc = CameraTargetInPivotSpace - HeadInPivotSpace;

	ArmsMesh->SetRelativeLocation(NewArmsRelLoc);
}

void AHeroCharacter::Input_Move(const FInputActionValue& InputActionValue)
{
	const FVector2D MovementVector = InputActionValue.Get<FVector2D>();
	const FRotator MovementRotation(0.f, Controller->GetControlRotation().Yaw, 0.f);

	if (MovementVector.Y != 0.f)
	{
		const FVector ForwardDirection = MovementRotation.RotateVector(FVector::ForwardVector);
		AddMovementInput(ForwardDirection, MovementVector.Y);
	}
	if (MovementVector.X != 0.f)
	{
		const FVector RightDirection = MovementRotation.RotateVector(FVector::RightVector);
		AddMovementInput(RightDirection, MovementVector.X);
	}
}

void AHeroCharacter::Input_Look(const FInputActionValue& InputActionValue)
{
	const FVector2D LookAxisVector = InputActionValue.Get<FVector2D>();

	if (LookAxisVector.X != 0.f)
	{
		AddControllerYawInput(LookAxisVector.X);
	}
	if (LookAxisVector.Y != 0.f)
	{
		AddControllerPitchInput(LookAxisVector.Y);
	}
}

void AHeroCharacter::Input_RunTriggered(const FInputActionValue& InputActionValue)
{
	 if (UCharacterMovementComponent* MovementComponent = GetCharacterMovement())
	 {
	 	bIsRunning = true;
	 	MovementComponent->MaxWalkSpeed = RunSpeed;
	 }
}

void AHeroCharacter::Input_RunCompleted(const FInputActionValue& InputActionValue)
{
	if (UCharacterMovementComponent* MovementComponent = GetCharacterMovement())
	{
		bIsRunning = false;
		MovementComponent->MaxWalkSpeed = WalkSpeed;
	}
}

void AHeroCharacter::Input_JumpTriggered(const FInputActionValue& InputActionValue)
{
	Jump();
}

void AHeroCharacter::Input_JumpCompleted(const FInputActionValue& InputActionValue)
{
	StopJumping();
}

void AHeroCharacter::Input_AimTriggered(const FInputActionValue& InputActionValue)
{
	bIsAiming = true;
}

void AHeroCharacter::Input_AimCompleted(const FInputActionValue& InputActionValue)
{
	bIsAiming = false;
}
