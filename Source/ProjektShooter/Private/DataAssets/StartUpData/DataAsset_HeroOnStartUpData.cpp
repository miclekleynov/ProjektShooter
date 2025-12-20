// Fill out your copyright notice in the Description page of Project Settings.


#include "DataAssets/StartUpData/DataAsset_HeroOnStartUpData.h"
#include "AbilitySystem/GameplayAbilityBase.h"
#include "GameplayAbilitySpec.h"
#include "AbilitySystem/PSAbilitySystemComponent.h"

bool FAbilitySet::IsValid() const
{
	return AbilityToGrant && InputTag.IsValid();
}

void UDataAsset_HeroOnStartUpData::GiveToAbilitySystemComponent(UPSAbilitySystemComponent* InAbilitySystemComponent,
                                                                int32 AbilityLevel)
{
	Super::GiveToAbilitySystemComponent(InAbilitySystemComponent, AbilityLevel);
	for (const FAbilitySet& AbilitySet : HeroStartUpAbilities)
	{
		if (!AbilitySet.IsValid()) continue;
		FGameplayAbilitySpec AbilitySpec = FGameplayAbilitySpec(AbilitySet.AbilityToGrant, AbilityLevel);
		AbilitySpec.SourceObject = InAbilitySystemComponent->GetAvatarActor();
		AbilitySpec.GetDynamicSpecSourceTags().AddTag(AbilitySet.InputTag);
		
		InAbilitySystemComponent->GiveAbility(AbilitySpec);
	}
}
