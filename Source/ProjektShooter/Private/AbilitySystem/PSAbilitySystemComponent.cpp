// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/PSAbilitySystemComponent.h"

#include "DebugHelper.h"
#include "Character/BaseCharacter.h"

void UPSAbilitySystemComponent::InitAbilityActorInfo(AActor* InOwnerActor, AActor* InAvatarActor)
{
	Super::InitAbilityActorInfo(InOwnerActor, InAvatarActor);
	
	if (AbilityActorInfo.IsValid())
	{
		if (const ABaseCharacter* BaseCharacter = Cast<ABaseCharacter>(InAvatarActor))
		{
			if (USkeletalMeshComponent* Mesh = BaseCharacter->GetAbilityMesh())
			{
				AbilityActorInfo->SkeletalMeshComponent = Mesh;
			}
		}
	}
}

void UPSAbilitySystemComponent::OnAbilityInputPressed(const FGameplayTag& InInputTag)
{
	if (!InInputTag.IsValid())
	{
		return;
	}
	for (const FGameplayAbilitySpec& AbilitySpec : GetActivatableAbilities())
	{
		if (!AbilitySpec.GetDynamicSpecSourceTags().HasTagExact(InInputTag)) {continue;}
		TryActivateAbility(AbilitySpec.Handle);
	}
}

void UPSAbilitySystemComponent::OnAbilityInputReleased(const FGameplayTag& InInputTag)
{
}
