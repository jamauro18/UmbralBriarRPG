// Copyright Joseph A. Mauro (Revenant Games) 

#pragma once

#include "CoreMinimal.h"
#include "Character/UdemyUmbralCharacter_Base.h"
#include "UdemyUmbralCharacter.generated.h"

/**
 * 
 */
UCLASS()
class UMBRALBRIAR_API AUdemyUmbralCharacter : public AUdemyUmbralCharacter_Base
{
	GENERATED_BODY()

public:
	AUdemyUmbralCharacter();
	
	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
	
	virtual void PossessedBy(AController* NewController) override;
	virtual void OnRep_PlayerState() override;

private:
	void InitAbilityActorInfo();
	
	
	
};
