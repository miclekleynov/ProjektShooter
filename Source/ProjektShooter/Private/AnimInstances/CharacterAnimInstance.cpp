// Fill out your copyright notice in the Description page of Project Settings.


#include "AnimInstances/CharacterAnimInstance.h"

#include "Character/BaseCharacter.h"
#include "Character/HeroCharacter.h"
#include "GameFramework/CharacterMovementComponent.h"

void UCharacterAnimInstance::NativeInitializeAnimation()
{
	OwningCharacter = Cast<ABaseCharacter>(TryGetPawnOwner());
	if (OwningCharacter)
	{
		OwningMovementComponent = OwningCharacter->GetCharacterMovement();
	}
}

void UCharacterAnimInstance::NativeThreadSafeUpdateAnimation(float DeltaSeconds)
{
	if (!OwningCharacter || !OwningMovementComponent) return;

	GroundSpeed = OwningCharacter->GetVelocity().Size2D();
	bHasAcceleration = OwningMovementComponent->GetCurrentAcceleration().Size2D() > 0;
	bIsInAir = OwningMovementComponent->IsFalling();
	if (AHeroCharacter* OwningHeroCharacter = Cast<AHeroCharacter>(OwningCharacter))
	{
		bIsAiming = OwningHeroCharacter->GetIsAiming();
		bIsRunning = OwningHeroCharacter->GetIsRunning();
		RunSpeed = OwningHeroCharacter->GetRunSpeed();
		WalkSpeed = OwningHeroCharacter->GetWalkSpeed();
	}
	
}
