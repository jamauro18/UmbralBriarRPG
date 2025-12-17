// Copyright Joseph A. Mauro (Revenant Games) 


#include "Character/UdemyUmbralCharacter.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Character/UmbralPlayerState.h"
#include "UmbralBriarCharacter.h"
#include "UmbralBriarPlayerController.h"
#include "GameplayAbilitySystem/Data/LevelUpInfo.h"
#include "UI/HUD/UdemyHUD.h"

AUdemyUmbralCharacter::AUdemyUmbralCharacter()
{
	PrimaryActorTick.bCanEverTick = true;
	
	// Don't rotate when the controller rotates. Let that just affect the camera.
	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;

	// Configure character movement
	GetCharacterMovement()->bOrientRotationToMovement = true;
	GetCharacterMovement()->RotationRate = FRotator(0.0f, 500.0f, 0.0f);

	CharacterClass = ECharacterClass::Elementalist;
}

void AUdemyUmbralCharacter::SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
	
}

void AUdemyUmbralCharacter::InitAbilityActorInfo()
{
	AUmbralPlayerState* UmbralPlayerState = GetPlayerState<AUmbralPlayerState>();
	check(UmbralPlayerState);
	UmbralPlayerState->GetAbilitySystemComponent()->InitAbilityActorInfo(UmbralPlayerState, this);
	Cast<UUmbralAbilitySystemComponent>(UmbralPlayerState->GetAbilitySystemComponent())->AbilityActorInfoSet();
	AbilitySystemComponent = UmbralPlayerState->GetAbilitySystemComponent();
	AttributeSet = UmbralPlayerState->GetAttributeSet();

	if (AUmbralBriarPlayerController* UmbralPlayerController = Cast<AUmbralBriarPlayerController>(GetController()))
	{
		if (AUdemyHUD* UdemyHUD = Cast<AUdemyHUD>(UmbralPlayerController->GetHUD()))
		{
			UdemyHUD->InitOverlay(UmbralPlayerController, UmbralPlayerState, AbilitySystemComponent, AttributeSet);
		}
		
	}

	InitializeDefaultAttributes();
		
}

void AUdemyUmbralCharacter::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);
	//init ability actor info for the Server
	InitAbilityActorInfo();
	AddCharacterAbilities();
	
	
}

void AUdemyUmbralCharacter::OnRep_PlayerState()
{
	Super::OnRep_PlayerState();
	InitAbilityActorInfo();
	
	
}

int32 AUdemyUmbralCharacter::GetPlayerLevel_Implementation()
{
	const AUmbralPlayerState* UmbralPlayerState = GetPlayerState<AUmbralPlayerState>();
	check(UmbralPlayerState);
	return UmbralPlayerState->GetPlayerLevel();
}

void AUdemyUmbralCharacter::AddToXP_Implementation(int32 InXP)
{
	AUmbralPlayerState* UmbralPlayerState = GetPlayerState<AUmbralPlayerState>();
	check(UmbralPlayerState);
	return UmbralPlayerState->AddToXP(InXP);
}

void AUdemyUmbralCharacter::LevelUp_Implementation()
{
	
}

int32 AUdemyUmbralCharacter::GetXP_Implementation() const
{
	AUmbralPlayerState* UmbralPlayerState = GetPlayerState<AUmbralPlayerState>();
	check(UmbralPlayerState);
	return UmbralPlayerState->GetXP();
}

int32 AUdemyUmbralCharacter::FindLevelForXP_Implementation(int32 InXP) const
{
	AUmbralPlayerState* UmbralPlayerState = GetPlayerState<AUmbralPlayerState>();
	check(UmbralPlayerState);
	return UmbralPlayerState->LevelUpInfo->FindLevelForXP(InXP);
}

int32 AUdemyUmbralCharacter::GetAttributePointsAward_Implementation(int32 Level) const
{
	AUmbralPlayerState* UmbralPlayerState = GetPlayerState<AUmbralPlayerState>();
	check(UmbralPlayerState);
	return UmbralPlayerState->LevelUpInfo->LevelUpInfo[Level].AttributePointAward;
}

int32 AUdemyUmbralCharacter::GetSpellPointsAward_Implementation(int32 Level) const
{
	AUmbralPlayerState* UmbralPlayerState = GetPlayerState<AUmbralPlayerState>();
	check(UmbralPlayerState);
	return UmbralPlayerState->LevelUpInfo->LevelUpInfo[Level].SpellPointAward;
}

void AUdemyUmbralCharacter::AddToAttributePoints_Implementation(int32 InAttributePoints)
{
	AUmbralPlayerState* UmbralPlayerState = GetPlayerState<AUmbralPlayerState>();
	check(UmbralPlayerState);
	//TODO:: Add Attribute Points to Player State
}

void AUdemyUmbralCharacter::AddToSpellPoints_Implementation(int32 InSpellPoints)
{
	AUmbralPlayerState* UmbralPlayerState = GetPlayerState<AUmbralPlayerState>();
	check(UmbralPlayerState);
	//TODO:: Add Spell Points to Player State
}

void AUdemyUmbralCharacter::AddToPlayerLevel_Implementation(int32 InPlayerLevel)
{
	AUmbralPlayerState* UmbralPlayerState = GetPlayerState<AUmbralPlayerState>();
	check(UmbralPlayerState);
	UmbralPlayerState->AddToLevel(InPlayerLevel);
}
