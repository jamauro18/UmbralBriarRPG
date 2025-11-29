// Copyright Joseph A. Mauro (Revenant Games) 


#include "UmbralEnemyUdemy.h"
#include "Components/WidgetComponent.h"
#include "GameplayAbilitySystem/UmbralAbilitySystemComponent.h"
#include "AI/UmbralAIController.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "BehaviorTree/BehaviorTree.h"
#include "GameFramework/CharacterMovementComponent.h"

AUmbralEnemyUdemy::AUmbralEnemyUdemy()
{
	GetMesh()->SetCollisionResponseToChannel(ECC_Visibility, ECR_Block);

	//AbilitySystemComponent = CreateDefaultSubobject<UUmbralAbilitySystemComponent>(TEXT("AbilitySystemComponent"));
	AbilitySystemComponent->SetIsReplicated(true);
	AbilitySystemComponent->SetReplicationMode(EGameplayEffectReplicationMode::Minimal);

	//AttributeSet = CreateDefaultSubobject<UUmbralAttributeSet>(TEXT("AttributeSet"));

	HealthBar = CreateDefaultSubobject<UWidgetComponent>(TEXT("HealthBar"));
	HealthBar->SetupAttachment(GetRootComponent());
}

void AUmbralEnemyUdemy::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);	

	if (!HasAuthority()) return;
	UmbralAIController = Cast<AUmbralAIController>(NewController);
	UmbralAIController ->GetBlackboardComponent()->InitializeBlackboard(*BehaviorTree->BlackboardAsset);
	UmbralAIController->RunBehaviorTree(BehaviorTree);

	UmbralAIController->GetBlackboardComponent()->SetValueAsBool(FName("HitReacting"), false);
	UmbralAIController->GetBlackboardComponent()->SetValueAsBool(FName("RangedAttacker"), false);
	//UmbralAIController->GetBlackboardComponent()->SetValueAsBool(FName("RangedAttacker"), CharacterClass != ECharacterClass::Warrior);

	
	
		
}

void AUmbralEnemyUdemy::HitReactTagChanged(const FGameplayTag CallbackTag, int32 NewCount)
{
	bHitReacting = NewCount > 0;
	GetCharacterMovement()->MaxWalkSpeed = bHitReacting ? 0.f : BaseWalkSpeed;
	UmbralAIController->GetBlackboardComponent()->SetValueAsBool(FName("HitReacting"), bHitReacting);
	
}

void AUmbralEnemyUdemy::BeginPlay()
{
	Super::BeginPlay();
}
