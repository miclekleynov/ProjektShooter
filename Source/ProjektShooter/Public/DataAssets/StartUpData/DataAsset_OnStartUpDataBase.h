// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "DataAsset_OnStartUpDataBase.generated.h"

class UPSAbilitySystemComponent;
class UGameplayAbilityBase;
/**
 * 
 */
UCLASS()
class PROJEKTSHOOTER_API UDataAsset_OnStartUpDataBase : public UDataAsset
{
	GENERATED_BODY()
public:
	virtual void GiveToAbilitySystemComponent(UPSAbilitySystemComponent* InAbilitySystemComponent, int32 AbilityLevel = 1);
	
protected:
	UPROPERTY(EditDefaultsOnly, Category="StartUpData")
	TArray<TSubclassOf<UGameplayAbilityBase>> ActivateOnGivenAbilities;

	UPROPERTY(EditDefaultsOnly, Category="StartUpData")
	TArray<TSubclassOf<UGameplayAbilityBase>> ReactiveAbilities;

	void GrantAbilities(const TArray<TSubclassOf<UGameplayAbilityBase>>& InArrayOfAbilities,
		UPSAbilitySystemComponent* InAbilitySystemComponent, int32 AbilityLevel = 1);
};
