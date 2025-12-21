// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "Components/PawnExtensionComponentBase.h"
#include "CombatComponentBase.generated.h"

class AWeaponBase;
/**
 * 
 */
UCLASS()
class PROJEKTSHOOTER_API UCombatComponentBase : public UPawnExtensionComponentBase
{
	GENERATED_BODY()
public:
	void RegisterSpawnedWeapon(const FGameplayTag& InWeaponTag, AWeaponBase* InWeaponToRegister, bool bRegisterAsEquipped);
	
	AWeaponBase* GetCharacterCarriedWeaponByTag(const FGameplayTag& InWeaponTag);
	
	AWeaponBase* GetCharacterCurrentEquippedWeapon();

	UPROPERTY(BlueprintReadWrite, Category = "Combat")
	FGameplayTag CurrentEquippedWeaponTag;
	
private:
	TMap<FGameplayTag, AWeaponBase*> CharacterCarriedWeaponsMap;
};
