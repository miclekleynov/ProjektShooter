// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystem/HeroGameplayAbility.h"
#include "ReloadHeroGameplayAbilityBase.generated.h"

/**
 * 
 */
UCLASS()
class PROJEKTSHOOTER_API UReloadHeroGameplayAbilityBase : public UHeroGameplayAbility
{
	GENERATED_BODY()
public:
	virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData) override;

protected:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Setup", meta=(AllowPrivateAccess="true"))
	TObjectPtr<UAnimMontage> FireMontage;
};
