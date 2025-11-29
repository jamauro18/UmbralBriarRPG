// Copyright Joseph A. Mauro (Revenant Games) 


#include "Character/UmbralPlayerState.h"
#include "GameplayAbilitySystem/UmbralAbilitySystemComponent.h"
#include "GameplayAbilitySystem/AttributeSets/BasicAttributeSet.h"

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
