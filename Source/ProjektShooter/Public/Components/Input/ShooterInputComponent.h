// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "EnhancedInputComponent.h"
#include "DataAssets/Input/DataAsset_InputConfig.h"
#include "DebugHelper.h"
#include "ShooterInputComponent.generated.h"

/**
 * 
 */
UCLASS()
class PROJEKTSHOOTER_API UShooterInputComponent : public UEnhancedInputComponent
{
	GENERATED_BODY()

public:
	template<class UserObject, typename CallbackFunc>
	void BindInputAction(const UDataAsset_InputConfig* InputConfig, const FGameplayTag& InGameplayTag,
		ETriggerEvent TriggerEvent, UserObject* ContextObject, CallbackFunc Callback);

	template<class UserObject, typename CallbackFunc>
	void BindAbilityInputAction(const UDataAsset_InputConfig* InputConfig, UserObject* ContextObject,
		CallbackFunc InputPressedFunc, CallbackFunc InputReleasedFunc);
	
};

template <class UserObject, typename CallbackFunc>
void UShooterInputComponent:: BindInputAction(const UDataAsset_InputConfig* InputConfig,
	const FGameplayTag& InGameplayTag, ETriggerEvent TriggerEvent, UserObject* ContextObject, CallbackFunc Callback)
{
	checkf(InputConfig, TEXT("Input config data asset is null, can not bind input action"));

	if (UInputAction* FoundAction = InputConfig->GetInputActionByGameplayTag(InGameplayTag))
	{
		BindAction(FoundAction, TriggerEvent, ContextObject, Callback);
	}
}

template <class UserObject, typename CallbackFunc>
void UShooterInputComponent::BindAbilityInputAction(const UDataAsset_InputConfig* InputConfig,
	UserObject* ContextObject, CallbackFunc InputPressedFunc, CallbackFunc InputReleasedFunc)
{
	checkf(InputConfig, TEXT("Input config data asset is null, can not bind input action"));

	for (const FInputActionConfig& AbilityInputActionConfig : InputConfig->AbilityInputActions)
	{
		if (!AbilityInputActionConfig.IsValid()) continue;
		BindAction(AbilityInputActionConfig.InputAction, ETriggerEvent::Started, ContextObject, InputPressedFunc, AbilityInputActionConfig.InputTag);
		BindAction(AbilityInputActionConfig.InputAction, ETriggerEvent::Completed, ContextObject, InputReleasedFunc, AbilityInputActionConfig.InputTag);
	}
}

