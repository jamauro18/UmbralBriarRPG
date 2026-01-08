// Copyright Joseph A. Mauro (Revenant Games) 


#include "Character/UdemyUmbralEnemy.h"

#include "Components/WidgetComponent.h"
#include "GameplayAbilitySystem/UmbralAbilitySystemLibrary.h"
#include "GameplayAbilitySystem/AttributeSets/BasicAttributeSet.h"
#include "UmbralGameplayTags.h"
#include "AI/UmbralAIController.h"
#include "BehaviorTree/BehaviorTree.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "UI/Widget/UdemyUserWidget.h"

AUdemyUmbralEnemy::AUdemyUmbralEnemy()
{
	GetMesh()->SetCollisionResponseToChannel(ECC_Visibility, ECR_Block);

	AbilitySystemComponent = CreateDefaultSubobject<UUmbralAbilitySystemComponent>(TEXT("AbilitySystemComponent"));
	AbilitySystemComponent->SetIsReplicated(true);
	AbilitySystemComponent->SetReplicationMode(EGameplayEffectReplicationMode::Minimal);

	AttributeSet = CreateDefaultSubobject<UBasicAttributeSet>(TEXT("AttributeSet"));


	EnemyDisplayBar = CreateDefaultSubobject<UWidgetComponent>(TEXT("EnemyDisplayBar"));
	EnemyDisplayBar->SetupAttachment(RootComponent);

	//EnemyDisplayBar->SetWidgetSpace(EWidgetSpace::World);
	//EnemyDisplayBar->SetDrawSize(FVector2D(200.f, 40.f));
	EnemyDisplayBar->SetPivot(FVector2D(0.5f, 0.f));

	BaseWalkSpeed = 500.f;
	
	
}

void AUdemyUmbralEnemy::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);

	if (!HasAuthority()) return;
	UmbralAIController = Cast<AUmbralAIController>(NewController);

	UmbralAIController->GetBlackboardComponent()->InitializeBlackboard(*BehaviorTree->BlackboardAsset);
	UmbralAIController->RunBehaviorTree(BehaviorTree);

	UmbralAIController->GetBlackboardComponent()->SetValueAsBool(FName("HitReacting"), false);
	UmbralAIController->GetBlackboardComponent()->SetValueAsBool(FName("RangedAttacker"), bRanged);
	UmbralAIController->GetBlackboardComponent()->SetValueAsBool(FName("Boss"), bBoss);
	UmbralAIController->GetBlackboardComponent()->SetValueAsBool(FName("Stunned"), false);
	
}


void AUdemyUmbralEnemy::BeginPlay()
{
	Super::BeginPlay();
	GetCharacterMovement()->MaxWalkSpeed = BaseWalkSpeed;
	InitAbilityActorInfo();
	if (HasAuthority())
	{
		UUmbralAbilitySystemLibrary::GiveStartupAbilities(this, AbilitySystemComponent, CharacterClass);
		
	}
	
	
	if(UUdemyUserWidget* UmbralUserWidget = Cast<UUdemyUserWidget>(EnemyDisplayBar->GetUserWidgetObject()))
	{
		UmbralUserWidget->SetWidgetController(this);
	}
	 
	if (UBasicAttributeSet* BasicAS = Cast<UBasicAttributeSet>(AttributeSet))
	{
		AbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(BasicAS->GetHealthAttribute()).AddLambda(
			[this](const FOnAttributeChangeData& Data)
			{
				OnHealthChanged.Broadcast((Data.NewValue));
			}
		);
		AbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(BasicAS->GetMaxHealthAttribute()).AddLambda(
			[this](const FOnAttributeChangeData& Data)
			{
				OnMaxHealthChanged.Broadcast((Data.NewValue));
			}
		);
		
		AbilitySystemComponent->RegisterGameplayTagEvent(FUmbralGameplayTags::Get().Effects_HitReact, EGameplayTagEventType::NewOrRemoved).AddUObject(
			this,
			&AUdemyUmbralEnemy::HitReactTagChanged
		);
		AbilitySystemComponent->RegisterGameplayTagEvent(FUmbralGameplayTags::Get().Effects_Death, EGameplayTagEventType::NewOrRemoved).AddUObject(
			this,
			&AUdemyUmbralEnemy::DeathTagChanged
		);		

		OnHealthChanged.Broadcast(BasicAS->GetHealth());
		OnMaxHealthChanged.Broadcast(BasicAS->GetMaxHealth());
	}	
}
void AUdemyUmbralEnemy::StunTagChanged(const FGameplayTag CallbackTag, int32 NewCount)
{
	Super::StunTagChanged(CallbackTag, NewCount);
	if (UmbralAIController && UmbralAIController->GetBlackboardComponent())
	{
		UmbralAIController->GetBlackboardComponent()->SetValueAsBool(FName("Stunned"), bIsStunned);
	}
}

void AUdemyUmbralEnemy::HitReactTagChanged(const FGameplayTag CallbackTag, int32 NewCount)
{
	if (bIsStunned) return;
	bHitReacting = NewCount > 0;
	
	GetCharacterMovement()->MaxWalkSpeed = bHitReacting ? 100.f : BaseWalkSpeed;

	if (UmbralAIController && UmbralAIController->GetBlackboardComponent())
	{
		UmbralAIController->GetBlackboardComponent()->SetValueAsBool(FName("HitReacting"), bHitReacting);
	}
	

}

void AUdemyUmbralEnemy::DeathTagChanged(const FGameplayTag CallbackTag, int32 NewCount)
{
	bDead = NewCount > 0;
	GetCharacterMovement()->MaxWalkSpeed = bDead ? 0.f : BaseWalkSpeed;
	if (HasAuthority())
	{
		UmbralAIController->GetBlackboardComponent()->SetValueAsBool(FName("Dead"), bDead);
	}
}


void AUdemyUmbralEnemy::InitAbilityActorInfo()
{
		
	
		AbilitySystemComponent->InitAbilityActorInfo(this, this);	
		Cast<UUmbralAbilitySystemComponent>(AbilitySystemComponent)->AbilityActorInfoSet();
		AbilitySystemComponent->RegisterGameplayTagEvent(FUmbralGameplayTags::Get().Debuff_Stunned, EGameplayTagEventType::NewOrRemoved).AddUObject(this, &AUdemyUmbralEnemy::StunTagChanged);
		if(HasAuthority())
		{
			InitializeDefaultAttributes();	
		}
		OnASCRegistered.Broadcast(AbilitySystemComponent);
		
				
	
}

void AUdemyUmbralEnemy::InitializeDefaultAttributes() const
{
	UUmbralAbilitySystemLibrary::InitializeDefaultAttributes(this, CharacterClass, EnemyLevel, AbilitySystemComponent);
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

void AUdemyUmbralEnemy::Die()
{
	
	SetLifeSpan(LifeSpan);
	if (UmbralAIController)	UmbralAIController->GetBlackboardComponent()->SetValueAsBool(FName("Dead"), true);
	Super::Die();
}

void AUdemyUmbralEnemy::SetCombatTarget_Implementation(AActor* InCombatTarget)
{
	CombatTarget = InCombatTarget;
}

AActor* AUdemyUmbralEnemy::GetCombatTarget_Implementation() const
{
	return CombatTarget;;
}


