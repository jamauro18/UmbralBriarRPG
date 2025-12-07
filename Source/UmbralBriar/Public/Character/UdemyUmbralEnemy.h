// Copyright Joseph A. Mauro (Revenant Games) 

#pragma once

#include "CoreMinimal.h"
#include "Character/UdemyUmbralCharacter_Base.h"
#include "Interaction/EnemyInterface.h"
#include "UI/WidgetController/OverlayWidgetController.h"
#include "GameplayAbilitySystem/Data/CharacterClassInfo.h"
#include "UdemyUmbralEnemy.generated.h"

class UWidgetComponent;
class UAnimMontage;
#define CUSTOM_DEPTH_RED 250
/**
 * 
 */
UCLASS()
class UMBRALBRIAR_API AUdemyUmbralEnemy : public AUdemyUmbralCharacter_Base, public IEnemyInterface
{
	GENERATED_BODY()
public:
	AUdemyUmbralEnemy();	

	/**Enemy Interface*/
	virtual void HighlightActor() override;
	virtual void UnhighlightActor() override;
	/**End Enemy Interface*/

	/** Combat Interface*/
	FORCEINLINE virtual int32 GetPlayerLevel() override { return EnemyLevel; }	
	virtual void Die() override;
	/** End Combat Interface*/

	UPROPERTY(BlueprintAssignable)
	FOnAttributeChangedSignature OnHealthChanged;

	UPROPERTY(BlueprintAssignable)
	FOnAttributeChangedSignature OnMaxHealthChanged;

	void HitReactTagChanged(const FGameplayTag CallbackTag, int32 NewCount);

	void DeathTagChanged(const FGameplayTag CallbackTag, int32 NewCount);

	UPROPERTY(BlueprintReadOnly, Category="Combat")
	bool bHitReacting = false;

	UPROPERTY(BlueprintReadOnly, Category="Combat")
	bool bDead = false;
	
	UPROPERTY(BlueprintReadOnly, Category="Combat")
	float BaseWalkSpeed = 300.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Combat")
	float LifeSpan = 5.f;


	
protected:
	virtual void BeginPlay() override;

	virtual void InitAbilityActorInfo() override;

	virtual void InitializeDefaultAttributes()const override;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly , Category= "Character Class Defaults")
	int32 EnemyLevel = 1;

	UPROPERTY(EditAnywhere, BlueprintReadOnly , Category= "Character Class Defaults")
	ECharacterClass CharacterClass = ECharacterClass::Boar;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<UWidgetComponent> EnemyDisplayBar;

	

	
};
