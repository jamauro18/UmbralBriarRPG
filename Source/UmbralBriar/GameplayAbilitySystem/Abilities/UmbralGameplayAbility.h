// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Abilities/GameplayAbility.h"
#include "UmbralGameplayAbility.generated.h"

/**
 * 
 */
UCLASS()
class UMBRALBRIAR_API UUmbralGameplayAbility : public UGameplayAbility
{
	GENERATED_BODY()

public:

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "UI")
	bool ShouldShowInAbilitiesBar = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "UI")
	bool ShouldShowInWeaponAbilitiesBar = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "UI")
	bool IsComboAttack = false;
	
};
