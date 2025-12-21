// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Abilities/GameplayAbility.h"
#include "GameplayAbilityBase.generated.h"

class UPSAbilitySystemComponent;
class UCombatComponentBase;

UENUM(BlueprintType)
enum class EActivationAbilityPolicy : uint8
{
	OnTriggered,
	OnGiven
};

UCLASS()
class PROJEKTSHOOTER_API UGameplayAbilityBase : public UGameplayAbility
{
	GENERATED_BODY()

protected:
	UPROPERTY(EditDefaultsOnly, Category = "Ability|Setup")
	EActivationAbilityPolicy ActivationAbilityPolicy = EActivationAbilityPolicy::OnTriggered;

	//~ Begin UGameplayAbility Interface.
	virtual void OnGiveAbility(const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilitySpec& Spec) override;

	virtual void EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo,
		const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled) override;
	//~ End UGameplayAbility Interface.

	UFUNCTION(BlueprintPure, Category = "Ability|Getters")
	UPSAbilitySystemComponent* GetPSAbilitySystemComponentFromActorInfo() const;

	UFUNCTION(BlueprintPure, Category = "Ability|Getters")
	UCombatComponentBase* GetPawnCombatComponentFromActorInfo() const;
	
};
