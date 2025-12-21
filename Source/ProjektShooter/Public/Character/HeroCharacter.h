// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "InputActionValue.h"
#include "Character/BaseCharacter.h"
#include "DataAssets/Input/DataAsset_InputConfig.h"
#include "HeroCharacter.generated.h"

class UHeroCombatComponent;
class AHeroWeapon;
class UCameraComponent;
class USkeletalMeshComponent;
class USceneComponent;

UCLASS()
class PROJEKTSHOOTER_API AHeroCharacter : public ABaseCharacter
{
	GENERATED_BODY()
public:
	AHeroCharacter();

public:
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	FORCEINLINE float GetRunSpeed() const {return RunSpeed;}
	FORCEINLINE float GetWalkSpeed() const {return WalkSpeed;}

	FORCEINLINE bool GetIsRunning() const {return bIsRunning;}
	FORCEINLINE bool GetIsAiming() const {return bIsAiming;}

	FORCEINLINE USkeletalMeshComponent* GetArmsMesh() const {return ArmsMesh.Get();}
	FORCEINLINE UHeroCombatComponent* GetHeroCombatComponent() const {return HeroCombatComponent.Get();}

	//~ Begin APawn Interface.
	virtual void PossessedBy(AController* NewController) override;
	//~ End APawn Interface.

	//~ Begin ABaseCharacter Interface.
	virtual USkeletalMeshComponent* GetMeshToAttachWeapon() const override;

	UFUNCTION(BlueprintCallable)
	virtual USkeletalMeshComponent* GetAbilityMesh() const override;
	//~ End ABaseCharacter Interface.
	
protected:
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
	
private:

#pragma region Components
	
	UPROPERTY(EditDefaultsOnly, Category="Components", meta=(AllowPrivateAccess="true"))
	TObjectPtr<USceneComponent> YawPivot;
	
	UPROPERTY(EditDefaultsOnly, Category="Components", meta=(AllowPrivateAccess="true"))
	TObjectPtr<USceneComponent> PitchPivot;

	UPROPERTY(EditDefaultsOnly, Category="Components", meta=(AllowPrivateAccess="true"))
	TObjectPtr<UCameraComponent> Camera;
	
	UPROPERTY(EditDefaultsOnly, Category="Components", meta=(AllowPrivateAccess="true"))
	TObjectPtr<USkeletalMeshComponent> ArmsMesh;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Components", meta=(AllowPrivateAccess="true"))
	TObjectPtr<UHeroCombatComponent> HeroCombatComponent;
	
#pragma endregion Components

#pragma region FPS
	UPROPERTY(EditDefaultsOnly, Category="FPS|Setup", meta=(AllowPrivateAccess="true"))
	FName HeadSocketName = TEXT("head");

	void CalibrateArmsToCameraByHeadSocket();
	
#pragma endregion FPS
	
#pragma region Inputs

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input|Setup", meta = (AllowPrivateAccess = "true"))
	UDataAsset_InputConfig* InputConfig;

	void Input_Move(const FInputActionValue& InputActionValue);
	void Input_Look(const FInputActionValue& InputActionValue);
	void Input_RunTriggered(const FInputActionValue& InputActionValue);
	void Input_RunCompleted(const FInputActionValue& InputActionValue);
	void Input_JumpTriggered(const FInputActionValue& InputActionValue);
	void Input_JumpCompleted(const FInputActionValue& InputActionValue);
	void Input_AimTriggered(const FInputActionValue& InputActionValue);
	void Input_AimCompleted(const FInputActionValue& InputActionValue);

	void Input_AbilityPressed(FGameplayTag InInputTag);
	void Input_AbilityReleased(FGameplayTag InInputTag);
	
#pragma endregion Inputs
	
#pragma region Movement
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Movement", meta = (AllowPrivateAccess = "true"))
	float RunSpeed = 2000.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Movement", meta = (AllowPrivateAccess = "true"))
	float WalkSpeed = 600.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Movement", meta = (AllowPrivateAccess = "true"))
	float JumpDuration = 0.3f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Movement", meta = (AllowPrivateAccess = "true"))
	int32 JumpCounts = 2;

	UPROPERTY(VisibleDefaultsOnly, BlueprintReadWrite, meta = (AllowPrivateAccess = "true"))
	bool bIsAiming = false;

	UPROPERTY(VisibleDefaultsOnly, BlueprintReadWrite, meta = (AllowPrivateAccess = "true"))
	bool bIsRunning = false;
	
#pragma endregion Movement

};
