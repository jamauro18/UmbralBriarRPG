// Copyright Joseph A. Mauro (Revenant Games) 

#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "UmbralAIController.generated.h"

class UBlackboardComponent;
class UBehaviorTreeComponent;

/**
 * 
 */
UCLASS()
class UMBRALBRIAR_API AUmbralAIController : public AAIController
{
	GENERATED_BODY()

public:
	AUmbralAIController();

protected:
	
	
	UPROPERTY()
	TObjectPtr<UBehaviorTreeComponent> BehaviorTreeComponent;
};
