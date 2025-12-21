// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "AbilitySystemInterface.h"
#include "BaseCharacter.generated.h"


class UDataAsset_OnStartUpDataBase;
class UPSAbilitySystemComponent;
class UPSAttributeSet;

UCLASS()
class PROJEKTSHOOTER_API ABaseCharacter : public ACharacter, public IAbilitySystemInterface
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	ABaseCharacter();

	//~ Begin IAbilitySystemInterface Interface.
	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;
	//~ End IAbilitySystemInterface Interface.
	
	FORCEINLINE UPSAttributeSet* GetAttributeSet() const { return AttributeSet; }
	FORCEINLINE UPSAbilitySystemComponent* GetPSAbilitySystemComponent() const { return AbilitySystemComponent; }
	virtual USkeletalMeshComponent* GetMeshToAttachWeapon() const;
	virtual USkeletalMeshComponent* GetAbilityMesh() const;

protected:
	//~ Begin APawn Interface.
	virtual void PossessedBy(AController* NewController) override;
	//~ End APawn Interface.
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "AbilitySystem")
	UPSAttributeSet* AttributeSet;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "AbilitySystem")
	UPSAbilitySystemComponent* AbilitySystemComponent;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "StartUpData|Setup", meta = (AllowPrivateAccess = "true"))
	TSoftObjectPtr<UDataAsset_OnStartUpDataBase> CharacterOnStartUpData;


};
