// Fill out your copyright notice in the Description page of Project Settings.


#include "Character/BaseCharacter.h"
#include "AbilitySystem/PSAbilitySystemComponent.h"
#include "AbilitySystem/PSAttributeSet.h"
#include "DataAssets/StartUpData/DataAsset_OnStartUpDataBase.h"

// Sets default values
ABaseCharacter::ABaseCharacter()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	AttributeSet = CreateDefaultSubobject<UPSAttributeSet>(TEXT("AttributeSet"));
	AbilitySystemComponent = CreateDefaultSubobject<UPSAbilitySystemComponent>(TEXT("AbilitySystemComponent"));

}

UAbilitySystemComponent* ABaseCharacter::GetAbilitySystemComponent() const
{
	return GetPSAbilitySystemComponent();
}

USkeletalMeshComponent* ABaseCharacter::GetMeshToAttachWeapon() const
{
	return GetMesh();
}

USkeletalMeshComponent* ABaseCharacter::GetAbilityMesh() const
{
	return GetMeshToAttachWeapon();
}

void ABaseCharacter::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);

	if (AbilitySystemComponent)
	{
		AbilitySystemComponent->InitAbilityActorInfo(this, this);
	}
	ensureMsgf(!CharacterOnStartUpData.IsNull(), TEXT("Forgot to assign CharacterOnStartUpData %s"), *GetName());
}

