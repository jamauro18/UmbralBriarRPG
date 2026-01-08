// Copyright Joseph A. Mauro (Revenant Games) 


#include "Character/UmbralPlayerState.h"
  #include "GameplayAbilitySystem/UmbralAbilitySystemComponent.h"
#include "GameplayAbilitySystem/AttributeSets/BasicAttributeSet.h"
#include "Net/UnrealNetwork.h"

void AUmbralPlayerState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(AUmbralPlayerState, PlayerLevel);
	DOREPLIFETIME(AUmbralPlayerState, XP);
	DOREPLIFETIME(AUmbralPlayerState, SkillPoints);
	DOREPLIFETIME(AUmbralPlayerState, AttributePoints);
}

AUmbralPlayerState::AUmbralPlayerState()
{
	AbilitySystemComponent = CreateDefaultSubobject<UUmbralAbilitySystemComponent>(TEXT("AbilitySystemComponent"));
	AbilitySystemComponent->SetIsReplicated(true);
	AbilitySystemComponent->SetReplicationMode(EGameplayEffectReplicationMode::Mixed);

	AttributeSet = CreateDefaultSubobject<UBasicAttributeSet>(TEXT("AttributeSet"));

	
	NetUpdateFrequency=100.f;
	
}

UAbilitySystemComponent* AUmbralPlayerState::GetAbilitySystemComponent() const
{
	return AbilitySystemComponent;
}

void AUmbralPlayerState::SetLevel(int32 InLevel)
{
	PlayerLevel = InLevel;
	OnLevelChangedDelegate.Broadcast(PlayerLevel);
}

void AUmbralPlayerState::SetXP(int32 InXP)
{
	XP = InXP;
	OnXPChangedDelegate.Broadcast(XP);
}

void AUmbralPlayerState::AddToLevel(int32 InLevel)
{
	PlayerLevel += InLevel;
	OnLevelChangedDelegate.Broadcast(PlayerLevel);
}

void AUmbralPlayerState::AddToXP(int32 InXP)
{
	XP+= InXP;
	OnXPChangedDelegate.Broadcast(XP);
}

void AUmbralPlayerState::AddToAttributePoints(int32 InAttributePoints)
{
	AttributePoints+= InAttributePoints;
	OnAttributePointsChangedDelegate.Broadcast(AttributePoints);
}

void AUmbralPlayerState::AddToSkillPoints(int32 InSkillPoints)
{
	SkillPoints+= InSkillPoints;
	OnSkillPointsChangedDelegate.Broadcast(SkillPoints);
}

void AUmbralPlayerState::OnRep_PlayerLevel(int32 OldLevel)
{
	OnLevelChangedDelegate.Broadcast(PlayerLevel);
}

void AUmbralPlayerState::OnRep_XP(int32 OldXP)
{
	OnXPChangedDelegate.Broadcast(XP);
}

void AUmbralPlayerState::OnRep_SkillPoints(int32 OldSkillPoints)
{
	OnSkillPointsChangedDelegate.Broadcast(SkillPoints);
}

void AUmbralPlayerState::OnRep_AttributePoints(int32 OldAttributePoints)
{
	OnAttributePointsChangedDelegate.Broadcast(AttributePoints);
}
