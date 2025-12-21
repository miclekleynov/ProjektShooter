// Fill out your copyright notice in the Description page of Project Settings.


#include "Components/Combat/CombatComponentBase.h"
#include "Items/Weapons/WeaponBase.h"

void UCombatComponentBase::RegisterSpawnedWeapon(const FGameplayTag& InWeaponTag, AWeaponBase* InWeaponToRegister,
	bool bRegisterAsEquipped)
{
	checkf(!CharacterCarriedWeaponsMap.Contains(InWeaponTag),
		TEXT("A weapon tag named %s has already been added as carried weapon"), *InWeaponTag.ToString());
	check(InWeaponToRegister)

	CharacterCarriedWeaponsMap.Emplace(InWeaponTag, InWeaponToRegister);
	if (bRegisterAsEquipped)
	{
		CurrentEquippedWeaponTag = InWeaponTag;
	}
}

AWeaponBase* UCombatComponentBase::GetCharacterCarriedWeaponByTag(const FGameplayTag& InWeaponTag)
{
	if (CharacterCarriedWeaponsMap.Contains(InWeaponTag))
	{
		AWeaponBase** FoundWeapon = CharacterCarriedWeaponsMap.Find(InWeaponTag);
		return *FoundWeapon;
	}
	return nullptr;
}

AWeaponBase* UCombatComponentBase::GetCharacterCurrentEquippedWeapon()
{
	if (!CurrentEquippedWeaponTag.IsValid()) return nullptr;
	return GetCharacterCarriedWeaponByTag(CurrentEquippedWeaponTag);
}
