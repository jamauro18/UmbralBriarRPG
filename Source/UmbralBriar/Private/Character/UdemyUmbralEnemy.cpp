// Copyright Joseph A. Mauro (Revenant Games) 


#include "Character/UdemyUmbralEnemy.h"

#include "GameplayAbilitySystem/AttributeSets/BasicAttributeSet.h"

AUdemyUmbralEnemy::AUdemyUmbralEnemy()
{
	GetMesh()->SetCollisionResponseToChannel(ECC_Visibility, ECR_Block);

	AbilitySystemComponent = CreateDefaultSubobject<UUmbralAbilitySystemComponent>(TEXT("AbilitySystemComponent"));
	AbilitySystemComponent->SetIsReplicated(true);
	AbilitySystemComponent->SetReplicationMode(EGameplayEffectReplicationMode::Minimal);

	AttributeSet = CreateDefaultSubobject<UBasicAttributeSet>(TEXT("AttributeSet"));
	
}

void AUdemyUmbralEnemy::BeginPlay()
{
	Super::BeginPlay();
	if (AbilitySystemComponent)
	{		
		AbilitySystemComponent->InitAbilityActorInfo(this, this);		
	}
}

void AUdemyUmbralEnemy::HighlightActor()
{
	GetMesh()->SetRenderCustomDepth(true);
	GetMesh()->SetCustomDepthStencilValue(CUSTOM_DEPTH_RED);
	Weapon->SetRenderCustomDepth(true);
	Weapon->SetCustomDepthStencilValue(CUSTOM_DEPTH_RED);
	
	
	
}

void AUdemyUmbralEnemy::UnhighlightActor()
{
	GetMesh()->SetRenderCustomDepth(false);
	Weapon->SetRenderCustomDepth(false);
	//Weapon->SetCustomDepthStencilValue(0);
	//GetMesh()->SetCustomDepthStencilValue(0);
	
	
}
