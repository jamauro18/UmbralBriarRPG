// Copyright Joseph A. Mauro (Revenant Games) 

#pragma once

#include "CoreMinimal.h"
#include "Character/UdemyUmbralCharacter_Base.h"
#include "Interaction/EnemyInterface.h"
#include "UdemyUmbralEnemy.generated.h"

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

protected:
	virtual void BeginPlay() override;
};
