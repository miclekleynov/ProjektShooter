// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/HeroGameplayAbility.h"
#include "Character/HeroCharacter.h"
#include "Controllers/HeroController.h"
#include "Components/Combat/HeroCombatComponent.h"

AHeroCharacter* UHeroGameplayAbility::GetHeroCharacterFromActorInfo()
{
	if (!CachedHeroCharacter.IsValid())
	{
		CachedHeroCharacter = Cast<AHeroCharacter>(CurrentActorInfo->AvatarActor);
	}
	return CachedHeroCharacter.IsValid()? CachedHeroCharacter.Get() : nullptr;
}


UHeroCombatComponent* UHeroGameplayAbility::GetHeroCombatComponentFromActorInfo()
{
	return GetHeroCharacterFromActorInfo()->GetHeroCombatComponent();
}

AHeroController* UHeroGameplayAbility::GetHeroControllerFromActorInfo()
{
	if (!CachedHeroController.IsValid())
	{
		CachedHeroController = Cast<AHeroController>(CurrentActorInfo->PlayerController);
	}
	return CachedHeroController.IsValid()? CachedHeroController.Get() : nullptr;
}
