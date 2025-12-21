// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "GameFramework/Actor.h"
#include "WeaponBase.generated.h"

UCLASS()
class PROJEKTSHOOTER_API AWeaponBase : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AWeaponBase();

	FORCEINLINE FName GetWeaponSocketName() const {return WeaponSocketName;}
	FORCEINLINE FGameplayTag GetWeaponTag() const {return WeaponTag;}
	FORCEINLINE USkeletalMeshComponent* GetWeaponMesh() const {return WeaponMesh;}

protected:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Setup")
	FName WeaponSocketName;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Weapons")
	USkeletalMeshComponent* WeaponMesh;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, meta=(Categories="Player.Weapon"))
	FGameplayTag WeaponTag;

};
