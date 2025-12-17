// Copyright Joseph A. Mauro (Revenant Games) 

#pragma once

#include "CoreMinimal.h"
#include "Character/UdemyUmbralCharacter_Base.h"
#include "Interaction/EnemyInterface.h"
#include "UI/WidgetController/OverlayWidgetController.h"
#include "UdemyUmbralEnemy.generated.h"

class UWidgetComponent;
class UAnimMontage;
class UBehaviorTree;
class AUmbralAIController;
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

	virtual void PossessedBy(AController* NewController) override;

	/**Enemy Interface*/
	virtual void HighlightActor() override;
	virtual void UnhighlightActor() override;
	/**End Enemy Interface*/

	/** Combat Interface*/
	FORCEINLINE virtual int32 GetPlayerLevel_Implementation() override { return EnemyLevel; }	
	virtual void Die() override;
	virtual void SetCombatTarget_Implementation(AActor* InCombatTarget) override;
	virtual AActor* GetCombatTarget_Implementation() const override;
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
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Combat")
	float BaseWalkSpeed = 400.f;

	UPROPERTY(Editanywhere,BlueprintReadOnly,Category ="Combat")
	bool bRanged = false;
	UPROPERTY(Editanywhere,BlueprintReadOnly,Category ="Combat")
	bool bBoss = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Combat")
	float LifeSpan = 5.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Combat")
	TObjectPtr<AActor> CombatTarget;
	
protected:
	virtual void BeginPlay() override;

	virtual void InitAbilityActorInfo() override;

	virtual void InitializeDefaultAttributes()const override;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly , Category= "Character Class Defaults")
	int32 EnemyLevel = 1;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<UWidgetComponent> EnemyDisplayBar;

	UPROPERTY(EditAnywhere, Category="AI")
	TObjectPtr<UBehaviorTree> BehaviorTree;

	UPROPERTY()
	TObjectPtr<AUmbralAIController> UmbralAIController;
	

	
};
