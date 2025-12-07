// Copyright Joseph A. Mauro (Revenant Games) 


#include "Character/UmbralPlayerState.h"
  #include "GameplayAbilitySystem/UmbralAbilitySystemComponent.h"
#include "GameplayAbilitySystem/AttributeSets/BasicAttributeSet.h"
#include "Net/UnrealNetwork.h"

void AUmbralPlayerState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(AUmbralPlayerState, PlayerLevel);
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

void AUmbralPlayerState::OnRep_PlayerLevel(int32 OldLevel)
{

	
}
