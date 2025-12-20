// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystem/GameplayAbilityBase.h"
#include "SpawnWeaponAbilityBase.generated.h"

class AWeaponBase;
/**
 * 
 */
UCLASS()
class PROJEKTSHOOTER_API USpawnWeaponAbilityBase : public UGameplayAbilityBase
{
	GENERATED_BODY()

public:
	virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData) override;

protected:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, meta=(AllowPrivateAccess=true))
	TSubclassOf<AWeaponBase> WeaponClassToSpawn;

	// UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, meta=(Categories="Player.Weapon", AllowPrivateAccess=true))
	// FGameplayTag WeaponTag;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, meta=(AllowPrivateAccess=true))
	FName SocketName;
};
