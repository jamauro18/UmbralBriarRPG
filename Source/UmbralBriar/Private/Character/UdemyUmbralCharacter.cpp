// Copyright Joseph A. Mauro (Revenant Games) 


#include "Character/UdemyUmbralCharacter.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Character/UmbralPlayerState.h"
#include "UmbralBriarCharacter.h"
#include "UmbralBriarPlayerController.h"
#include "UmbralGameplayTags.h"
#include "GameplayAbilitySystem/Data/LevelUpInfo.h"
#include "UI/HUD/UdemyHUD.h"

AUdemyUmbralCharacter::AUdemyUmbralCharacter()
{

	LevelUpNiagaraComponent = CreateDefaultSubobject<UNiagaraComponent>(TEXT("LevelUpNiagaraComponent"));
	LevelUpNiagaraComponent->SetupAttachment(GetMesh());
	LevelUpNiagaraComponent->SetWorldScale3D(FVector(0.85f));
	LevelUpNiagaraComponent->bAutoActivate = false;
	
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

void AUdemyUmbralCharacter::BeginPlay()
{
	Super::BeginPlay();
}

void AUdemyUmbralCharacter::SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
	
}

void AUdemyUmbralCharacter::OnRep_Stunned()
{
	if (UUmbralAbilitySystemComponent* UmbralASC = Cast<UUmbralAbilitySystemComponent>(GetAbilitySystemComponent()))
	{
		const FUmbralGameplayTags& GameplayTags = FUmbralGameplayTags::Get();
		FGameplayTagContainer BlockedTags;
		BlockedTags.AddTag(GameplayTags.Player_Block_InputHeld);
		BlockedTags.AddTag(GameplayTags.Player_Block_InputReleased);
		BlockedTags.AddTag(GameplayTags.Player_Block_InputPressed);
		BlockedTags.AddTag(GameplayTags.Player_Block_CursorTrace);
		if (bIsStunned)
		{
			UmbralASC->AddLooseGameplayTags(BlockedTags);
		}
		else
		{
			UmbralASC->RemoveLooseGameplayTags(BlockedTags);
		}
		
	}
}

void AUdemyUmbralCharacter::InitAbilityActorInfo()
{
	AUmbralPlayerState* UmbralPlayerState = GetPlayerState<AUmbralPlayerState>();
	check(UmbralPlayerState);
	UmbralPlayerState->GetAbilitySystemComponent()->InitAbilityActorInfo(UmbralPlayerState, this);
	Cast<UUmbralAbilitySystemComponent>(UmbralPlayerState->GetAbilitySystemComponent())->AbilityActorInfoSet();
	AbilitySystemComponent = UmbralPlayerState->GetAbilitySystemComponent();
	AttributeSet = UmbralPlayerState->GetAttributeSet();
	OnASCRegistered.Broadcast(AbilitySystemComponent);
	AbilitySystemComponent->RegisterGameplayTagEvent(FUmbralGameplayTags::Get().Debuff_Stunned, EGameplayTagEventType::NewOrRemoved).AddUObject(this, &AUdemyUmbralCharacter::StunTagChanged);

	if (AUmbralBriarPlayerController* UmbralPlayerController = Cast<AUmbralBriarPlayerController>(GetController()))
	{
		if (AUdemyHUD* UdemyHUD = Cast<AUdemyHUD>(UmbralPlayerController->GetHUD()))
		{
			UdemyHUD->InitOverlay(UmbralPlayerController, UmbralPlayerState, AbilitySystemComponent, AttributeSet);
		}		
	}
	InitializeDefaultAttributes();
		
}

void AUdemyUmbralCharacter::InitSpellActorInfo()
{
	AUmbralPlayerState* UmbralPlayerState = GetPlayerState<AUmbralPlayerState>();
	check(UmbralPlayerState);
	if (UUmbralAbilitySystemComponent* UmbralASC = Cast<UUmbralAbilitySystemComponent>(GetAbilitySystemComponent()))
	{
		UmbralASC->UpdateAbilityStatus(UmbralPlayerState->GetPlayerLevel());
	}
}


void AUdemyUmbralCharacter::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);
	//init ability actor info for the Server
	InitAbilityActorInfo();
	AddCharacterAbilities();
	InitSpellActorInfo();
	
	
	
}

void AUdemyUmbralCharacter::OnRep_PlayerState()
{
	Super::OnRep_PlayerState();
	InitAbilityActorInfo();
	InitSpellActorInfo();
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
	MulticastLevelUpParticles();
	
}
void AUdemyUmbralCharacter::MulticastLevelUpParticles_Implementation()
{
	if (IsValid(LevelUpNiagaraComponent))
	{
		LevelUpNiagaraComponent->Activate(true);
	}
	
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
	UmbralPlayerState->AddToAttributePoints(InAttributePoints);
}

void AUdemyUmbralCharacter::AddToSpellPoints_Implementation(int32 InSpellPoints)
{
	AUmbralPlayerState* UmbralPlayerState = GetPlayerState<AUmbralPlayerState>();
	check(UmbralPlayerState);
	UmbralPlayerState->AddToSkillPoints(InSpellPoints);
}

void AUdemyUmbralCharacter::AddToPlayerLevel_Implementation(int32 InPlayerLevel)
{
	AUmbralPlayerState* UmbralPlayerState = GetPlayerState<AUmbralPlayerState>();
	check(UmbralPlayerState);
	UmbralPlayerState->AddToLevel(InPlayerLevel);

	if (UUmbralAbilitySystemComponent* UmbralASC = Cast<UUmbralAbilitySystemComponent>(GetAbilitySystemComponent()))
	{
		UmbralASC->UpdateAbilityStatus(UmbralPlayerState->GetPlayerLevel());
	}
	
}

int32 AUdemyUmbralCharacter::GetSpellPoints_Implementation() const
{
	AUmbralPlayerState* UmbralPlayerState = GetPlayerState<AUmbralPlayerState>();
	check(UmbralPlayerState);
	return UmbralPlayerState->GetSkillPoints();
}

int32 AUdemyUmbralCharacter::GetAttributePoints_Implementation() const
{
	AUmbralPlayerState* UmbralPlayerState = GetPlayerState<AUmbralPlayerState>();
	check(UmbralPlayerState);
	return UmbralPlayerState->GetAttributePoints();
}

void AUdemyUmbralCharacter::ShowMagicCircle_Implementation(UMaterialInterface* DecalMaterial)
{
	if (AUmbralBriarPlayerController* UmbralPlayerController = Cast<AUmbralBriarPlayerController>(GetController()))
	{
		UmbralPlayerController->ShowMagicCircle(DecalMaterial);
		UmbralPlayerController->bShowMouseCursor = false;
	}	
}

void AUdemyUmbralCharacter::HideMagicCircle_Implementation()
{
	if (AUmbralBriarPlayerController* UmbralPlayerController = Cast<AUmbralBriarPlayerController>(GetController()))
	{
		UmbralPlayerController->HideMagicCircle();
		UmbralPlayerController->bShowMouseCursor = true;
	}
}
