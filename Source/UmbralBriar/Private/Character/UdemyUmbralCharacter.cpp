// Copyright Joseph A. Mauro (Revenant Games) 


#include "Character/UdemyUmbralCharacter.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Character/UmbralPlayerState.h"
#include "UmbralBriarCharacter.h"
#include "UmbralBriarPlayerController.h"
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

int32 AUdemyUmbralCharacter::GetPlayerLevel()
{
	const AUmbralPlayerState* UmbralPlayerState = GetPlayerState<AUmbralPlayerState>();
	check(UmbralPlayerState);
	return UmbralPlayerState->GetPlayerLevel();
}
