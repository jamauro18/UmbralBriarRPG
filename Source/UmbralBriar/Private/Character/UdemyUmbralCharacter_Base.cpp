// Copyright Joseph A. Mauro (Revenant Games) 


#include "Character/UdemyUmbralCharacter_Base.h"
#include "AbilitySystemComponent.h"
#include "DiffUtils.h"
#include "Components/BoxComponent.h"
#include "Components/CapsuleComponent.h"

// Sets default values
AUdemyUmbralCharacter_Base::AUdemyUmbralCharacter_Base()
{
	PrimaryActorTick.bCanEverTick = false;

	GetCapsuleComponent()->SetCollisionResponseToChannel(ECC_Camera, ECR_Ignore);
	GetMesh()->SetCollisionResponseToChannel(ECC_Camera, ECR_Ignore);

	Box = CreateDefaultSubobject<UBoxComponent>(FName("BoxComponent"));
	Box->SetupAttachment(GetCapsuleComponent());
	Box->SetCollisionObjectType(ECC_Pawn);
	Box->SetCollisionResponseToAllChannels(ECR_Ignore);
		
	Weapon = CreateDefaultSubobject<USkeletalMeshComponent>("Weapon");
	Weapon->SetupAttachment(GetMesh(), FName("WeaponHandSocket"));
	Weapon->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	

}

UAbilitySystemComponent* AUdemyUmbralCharacter_Base::GetAbilitySystemComponent() const
{
	return AbilitySystemComponent;
}

UAnimMontage* AUdemyUmbralCharacter_Base::GetHitReactMontage_Implementation()
{
	return HitReactMontage;
}

UAnimMontage* AUdemyUmbralCharacter_Base::GetDeathMontage_Implementation()
{
	return DeathMontage;
}

void AUdemyUmbralCharacter_Base::Die()
{
	Weapon->DetachFromComponent(FDetachmentTransformRules(EDetachmentRule::KeepWorld, true));
	MulticastHandleDeath();
}

void AUdemyUmbralCharacter_Base::MulticastHandleDeath_Implementation()
{
	Weapon->SetSimulatePhysics(true);
	Weapon->SetEnableGravity(true);
	Weapon->SetCollisionEnabled(ECollisionEnabled::PhysicsOnly);

	GetMesh()->SetSimulatePhysics(true);
	GetMesh()->SetEnableGravity(true);
	GetMesh()->SetCollisionEnabled(ECollisionEnabled::PhysicsOnly);
	GetMesh()->SetCollisionResponseToChannel(ECC_WorldStatic, ECR_Block);

	Box->SetCollisionResponseToAllChannels(ECR_Ignore);
	Box->SetGenerateOverlapEvents(false);
	GetCapsuleComponent()->SetCollisionResponseToChannel(ECC_EngineTraceChannel1, ECR_Ignore);

	GetCapsuleComponent()->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	Dissolve();
}


void AUdemyUmbralCharacter_Base::BeginPlay()
{
	Super::BeginPlay();
	
}

FVector AUdemyUmbralCharacter_Base::GetCombatSocketLocation()
{
	check(Weapon);
	return Weapon->GetSocketLocation(WeaponTipSocketName);
}

void AUdemyUmbralCharacter_Base::InitAbilityActorInfo()
{
}

void AUdemyUmbralCharacter_Base::ApplyEffectToSelf(TSubclassOf<UGameplayEffect> GameplayEffectClass, float Level) const
{
	check(IsValid(GetAbilitySystemComponent()));
	check(GameplayEffectClass);
	FGameplayEffectContextHandle ContextHandle = GetAbilitySystemComponent()->MakeEffectContext();
	ContextHandle.AddSourceObject(this);
	const FGameplayEffectSpecHandle SpecHandle = GetAbilitySystemComponent()->MakeOutgoingSpec(GameplayEffectClass, Level, ContextHandle);
	GetAbilitySystemComponent()->ApplyGameplayEffectSpecToTarget(*SpecHandle.Data.Get(), GetAbilitySystemComponent());
}

void AUdemyUmbralCharacter_Base::InitializeDefaultAttributes() const
{
	ApplyEffectToSelf(DefaultPrimaryAttributes, 1.f);
	ApplyEffectToSelf(DefaultSecondaryAttributes, 1.f);
	ApplyEffectToSelf(DefaultVitalAttributes, 1.f);
}

void AUdemyUmbralCharacter_Base::AddCharacterAbilities()
{
	if (!HasAuthority() || !IsValid(AbilitySystemComponent)) return;
	UUmbralAbilitySystemComponent* UmbralASC = CastChecked<UUmbralAbilitySystemComponent>(AbilitySystemComponent);

	UmbralASC->AddCharacterAbilities(StartingAbilities);	
	
}

void AUdemyUmbralCharacter_Base::Dissolve()
{

	if (IsValid(DissolveMaterialInstance))
	{
		UMaterialInstanceDynamic* DynamicMatIsnt = UMaterialInstanceDynamic::Create(DissolveMaterialInstance,this);
		GetMesh()->SetMaterial(0, DynamicMatIsnt);
		StartDissolveTimeline(DynamicMatIsnt);
	}
	if (Weapon->GetSkeletalMeshAsset() != nullptr)
	{
		if (IsValid(WeaponDissolveMaterialInstance))
		{
			UMaterialInstanceDynamic* WeapDynamicMatIsnt = UMaterialInstanceDynamic::Create(WeaponDissolveMaterialInstance,this);
			Weapon->SetMaterial(0, WeapDynamicMatIsnt);
			StartWeaponDissolveTimeline(WeapDynamicMatIsnt);			
		}		
	}	
	
}





