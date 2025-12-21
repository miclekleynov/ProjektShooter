// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/GameplayAbilityBase.h"

#include "AbilitySystemComponent.h"
#include "AbilitySystem/PSAbilitySystemComponent.h"
#include "Components/Combat/CombatComponentBase.h"

void UGameplayAbilityBase::OnGiveAbility(const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilitySpec& Spec)
{
	Super::OnGiveAbility(ActorInfo, Spec);

	if (ActivationAbilityPolicy == EActivationAbilityPolicy::OnGiven)
	{
		if (ActorInfo && !Spec.IsActive())
		{
			ActorInfo->AbilitySystemComponent->TryActivateAbility(Spec.Handle);
		}
	}
}

void UGameplayAbilityBase::EndAbility(const FGameplayAbilitySpecHandle Handle,
	const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo,
	bool bReplicateEndAbility, bool bWasCancelled)
{
	Super::EndAbility(Handle, ActorInfo, ActivationInfo, bReplicateEndAbility, bWasCancelled);

	if (ActivationAbilityPolicy == EActivationAbilityPolicy::OnGiven)
	{
		if (ActorInfo)
		{
			ActorInfo->AbilitySystemComponent->ClearAbility(Handle);
		}
	}
}

UPSAbilitySystemComponent* UGameplayAbilityBase::GetPSAbilitySystemComponentFromActorInfo() const
{
	return Cast<UPSAbilitySystemComponent>(CurrentActorInfo->AbilitySystemComponent);
}

UCombatComponentBase* UGameplayAbilityBase::GetPawnCombatComponentFromActorInfo() const
{
	return GetAvatarActorFromActorInfo()->FindComponentByClass<UCombatComponentBase>();
}
