// Copyright Joseph A. Mauro (Revenant Games) 

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemInterface.h"
#include "GameFramework/PlayerState.h"
#include "UmbralPlayerState.generated.h"


class UAbilitySystemGlobalStrings;
class ULevelUpInfo;
class UAttributeSet;

DECLARE_MULTICAST_DELEGATE_OneParam(FOnPlayerStatChange, int32 /*Stat Value*/);
/**
 * 
 */
UCLASS()
class UMBRALBRIAR_API AUmbralPlayerState : public APlayerState, public IAbilitySystemInterface
{
	GENERATED_BODY()
	
public:

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
	
	AUmbralPlayerState();
	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;
	UAttributeSet* GetAttributeSet() const { return AttributeSet; }

	UPROPERTY(EditDefaultsOnly)
	TObjectPtr<ULevelUpInfo> LevelUpInfo;

	
	FOnPlayerStatChange OnXPChangedDelegate;
	FOnPlayerStatChange OnLevelChangedDelegate;

	
	FORCEINLINE int32 GetPlayerLevel() const { return PlayerLevel; }

	FORCEINLINE int32 GetXP() const { return XP; }

	void SetLevel(int32 InLevel);
	void SetXP(int32 InXP);

	void AddToLevel(int32 InLevel);
	void AddToXP(int32 InXP);
	
protected:
	UPROPERTY(VisibleAnywhere)
	TObjectPtr<UAbilitySystemComponent> AbilitySystemComponent;
	
	UPROPERTY()
	TObjectPtr<UAttributeSet> AttributeSet;

	

private:
	UPROPERTY(VisibleAnywhere, ReplicatedUsing = OnRep_PlayerLevel)
	int32 PlayerLevel = 1;
	UPROPERTY(VisibleAnywhere, ReplicatedUsing = OnRep_XP)
	int32 XP = 0;
	
	UFUNCTION()
	void OnRep_PlayerLevel(int32 OldLevel);

	UFUNCTION()
	void OnRep_XP(int32 OldXP);
	

	
};
