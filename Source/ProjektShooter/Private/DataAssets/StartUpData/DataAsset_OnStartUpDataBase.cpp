// Fill out your copyright notice in the Description page of Project Settings.


#include "DataAssets/StartUpData/DataAsset_OnStartUpDataBase.h"

#include "GameplayAbilitySpec.h"
#include "AbilitySystem/PSAbilitySystemComponent.h"
#include "AbilitySystem/GameplayAbilityBase.h"

void UDataAsset_OnStartUpDataBase::GiveToAbilitySystemComponent(UPSAbilitySystemComponent* InAbilitySystemComponent,
                                                                int32 AbilityLevel)
{
	checkf(InAbilitySystemComponent, TEXT("InAbilitySystemComponent is null"));
	GrantAbilities(ActivateOnGivenAbilities, InAbilitySystemComponent, AbilityLevel);
	GrantAbilities(ReactiveAbilities, InAbilitySystemComponent, AbilityLevel);
}

void UDataAsset_OnStartUpDataBase::GrantAbilities(const TArray<TSubclassOf<UGameplayAbilityBase>>& InArrayOfAbilities,
	UPSAbilitySystemComponent* InAbilitySystemComponent, int32 AbilityLevel)
{
	if (InArrayOfAbilities.IsEmpty()) return;
	
	for (const TSubclassOf<UGameplayAbilityBase>& Ability : InArrayOfAbilities)
	{
		FGameplayAbilitySpec Spec(Ability);
		Spec.SourceObject = InAbilitySystemComponent->GetAvatarActor();
		Spec.Level = AbilityLevel;
		InAbilitySystemComponent->GiveAbility(Spec);
		
	}
}
