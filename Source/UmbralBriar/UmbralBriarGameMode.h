// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "UmbralBriarGameMode.generated.h"

class UCharacterClassInfo;
/**
 *  Simple GameMode for a third person game
 */
UCLASS(abstract)
class AUmbralBriarGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	
	/** Constructor */
	AUmbralBriarGameMode();

public:
	UPROPERTY(EditDefaultsOnly, Category = "Character Class Defaults")
	TObjectPtr<UCharacterClassInfo> CharacterClassInfo;
};



