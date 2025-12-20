// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/Spawn/SpawnWeaponAbilityBase.h"

#include "DebugHelper.h"
#include "Character/BaseCharacter.h"
#include "Items/Weapons/WeaponBase.h"

void USpawnWeaponAbilityBase::ActivateAbility(const FGameplayAbilitySpecHandle Handle,
                                              const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo,
                                              const FGameplayEventData* TriggerEventData)
{
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);
	
	AActor* CurrentActor = GetAvatarActorFromActorInfo();
	
	FActorSpawnParameters SpawnParameters;
	SpawnParameters.Owner = CurrentActor;
	SpawnParameters.Instigator = Cast<APawn>(CurrentActor);

	
	AWeaponBase* Weapon = CurrentActor->GetWorld()->SpawnActor<AWeaponBase>(WeaponClassToSpawn.Get(),
		FVector::ZeroVector,FRotator::ZeroRotator,
		SpawnParameters
		);
	if (!ensureMsgf(Weapon, TEXT("SpawnWeaponAbility Weapon creation failed"))) return;
	
	USkeletalMeshComponent* ActorMesh = Cast<ABaseCharacter>(CurrentActor)->GetMeshToAttachWeapon();
	if (!ensureMsgf(ActorMesh, TEXT("SpawnWeaponAbility ActorMesh creation failed"))) return;
	
	if (!SocketName.IsNone() && ActorMesh->DoesSocketExist(SocketName))
	{
		Weapon->AttachToComponent(
		ActorMesh,
		FAttachmentTransformRules::SnapToTargetNotIncludingScale,
		SocketName
		);
	}
	EndAbility(Handle, ActorInfo, ActivationInfo, true, false);
	
}
