// Fill out your copyright notice in the Description page of Project Settings.


#include "DataAssets/Input/DataAsset_InputConfig.h"

UInputAction* UDataAsset_InputConfig::GetInputActionByGameplayTag(const FGameplayTag& GameplayTag) const
{
	for (const auto& [InputTag, InputAction] : InputActions)
	{
		if (InputTag == GameplayTag && InputAction)
		{
			return InputAction;
		}
	}
	return nullptr;
}

