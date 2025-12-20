// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "DataAssets/StartUpData/DataAsset_OnStartUpDataBase.h"
#include "DataAsset_HeroOnStartUpData.generated.h"

USTRUCT(BlueprintType)
struct FAbilitySet
{
	GENERATED_BODY()

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, meta=(Categories = "InputTag"))
	FGameplayTag InputTag;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TSubclassOf<UGameplayAbilityBase> AbilityToGrant;

	bool IsValid() const;
	
};
/**
 * 
 */
UCLASS()
class PROJEKTSHOOTER_API UDataAsset_HeroOnStartUpData : public UDataAsset_OnStartUpDataBase
{
	GENERATED_BODY()
public:
	virtual void GiveToAbilitySystemComponent(UPSAbilitySystemComponent* InAbilitySystemComponent, int32 AbilityLevel = 1) override;
	
private:
	UPROPERTY(EditDefaultsOnly, Category="StartUpAbilities", meta=(TitleProperty = "InputTag"))
	TArray<FAbilitySet> HeroStartUpAbilities;
};
