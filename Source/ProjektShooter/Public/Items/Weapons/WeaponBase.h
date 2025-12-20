// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "WeaponBase.generated.h"

UCLASS()
class PROJEKTSHOOTER_API AWeaponBase : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AWeaponBase();

	FName GetWeaponSocketName() const {return WeaponSocketName;}

protected:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Setup")
	FName WeaponSocketName;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Weapons")
	USkeletalMeshComponent* WeaponMesh;

};
