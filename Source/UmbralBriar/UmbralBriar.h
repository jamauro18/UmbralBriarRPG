// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"

#define CUSTOM_DEPTH_RED 250
#define ECC_Projectile ECollisionChannel::ECC_GameTraceChannel1
#define ECC_Target ECollisionChannel::ECC_GameTraceChannel2
#define ECC_PlayerCharacter ECollisionChannel::ECC_GameTraceChannel3
#define ECC_EnemyCharacter ECollisionChannel::ECC_GameTraceChannel4
/** Main log category used across the project */
DECLARE_LOG_CATEGORY_EXTERN(LogUmbralBriar, Log, All);
