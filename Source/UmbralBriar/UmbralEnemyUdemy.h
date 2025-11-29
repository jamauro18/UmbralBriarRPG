// Copyright Joseph A. Mauro (Revenant Games) 

#pragma once

#include "CoreMinimal.h"
#include "GameplayAbilitySystem/Characters/UmbralCharacterBase.h"
#include "UmbralEnemyUdemy.generated.h"

class UWidgetComponent;
class UBehaviorTree;
class AUmbralAIController;

/**
 * 
 */
UCLASS()
class UMBRALBRIAR_API AUmbralEnemyUdemy : public AUmbralCharacterBase
{
	GENERATED_BODY()

	AUmbralEnemyUdemy();
	virtual void PossessedBy(AController* NewController) override;
	
public:
	void HitReactTagChanged(const FGameplayTag CallbackTag, int32 NewCount);

	UPROPERTY(BlueprintReadOnly, Category = "Combat")
	bool bHitReacting = false;

	UPROPERTY(BlueprintReadOnly, Category = "Combat")
	float BaseWalkSpeed = 300.f;
	
protected:
	virtual void BeginPlay() override;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Character Class Defaults")
	int32 Level = 1;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<UWidgetComponent> HealthBar;

	UPROPERTY(EditAnywhere, Category = "AI")
	TObjectPtr<UBehaviorTree> BehaviorTree;

	UPROPERTY()
	TObjectPtr<AUmbralAIController> UmbralAIController;
	
	
};
