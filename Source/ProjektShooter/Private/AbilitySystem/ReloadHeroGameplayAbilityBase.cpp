// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/ReloadHeroGameplayAbilityBase.h"

#include "DebugHelper.h"

void UReloadHeroGameplayAbilityBase::ActivateAbility(const FGameplayAbilitySpecHandle Handle,
                                                     const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo,
                                                     const FGameplayEventData* TriggerEventData)
{
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);
	GetCurrentActorInfo()->SkeletalMeshComponent;
}
