// Copyright Joseph A. Mauro (Revenant Games) 


#include "Character/UdemyUmbralCharacter_Base.h"
#include "AbilitySystemComponent.h"
#include "UmbralGameplayTags.h"
#include "Abilities/Debuff/DebuffNiagaraComponent.h"
#include "Components/BoxComponent.h"
#include "Components/CapsuleComponent.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Net/UnrealNetwork.h"

// Sets default values
AUdemyUmbralCharacter_Base::AUdemyUmbralCharacter_Base()
{
	PrimaryActorTick.bCanEverTick = false;

	BurnDebuffComponent = CreateDefaultSubobject<UDebuffNiagaraComponent>(FName("BurnDebuffComponent"));
	BurnDebuffComponent->SetupAttachment(GetRootComponent());
	BurnDebuffComponent->DebuffTag = FUmbralGameplayTags::Get().Debuff_Burn;

	GetCapsuleComponent()->SetCollisionResponseToChannel(ECC_Camera, ECR_Ignore);
	GetMesh()->SetCollisionResponseToChannel(ECC_Camera, ECR_Ignore);

	GetMesh()->SetPhysicsAsset(PhysicsAsset);

	Box = CreateDefaultSubobject<UBoxComponent>(FName("BoxComponent"));
	Box->SetupAttachment(GetCapsuleComponent());
	Box->SetCollisionObjectType(ECC_Pawn);
	Box->SetCollisionResponseToAllChannels(ECR_Ignore);
		
	Weapon = CreateDefaultSubobject<USkeletalMeshComponent>("Weapon");
	Weapon->SetupAttachment(GetMesh(), FName("WeaponHandSocket"));
	Weapon->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	Quiver = CreateDefaultSubobject<USkeletalMeshComponent>("Quiver");
	Quiver->SetupAttachment(GetMesh(), FName("QuiverSocket"));
	Quiver->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	Shoulders = CreateDefaultSubobject<USkeletalMeshComponent>("Shoulders");
	Shoulders->SetupAttachment(GetMesh());
	Shoulders->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	Shoulders->SetLeaderPoseComponent(GetMesh());

	Pants = CreateDefaultSubobject<USkeletalMeshComponent>("Pants");
	Pants->SetupAttachment(GetMesh());
	Pants->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	Pants->SetLeaderPoseComponent(GetMesh());

	Helmet = CreateDefaultSubobject<USkeletalMeshComponent>("Helmet");
	Helmet->SetupAttachment(GetMesh());
	Helmet->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	Helmet->SetLeaderPoseComponent(GetMesh());

	Gloves = CreateDefaultSubobject<USkeletalMeshComponent>("Gloves");
	Gloves->SetupAttachment(GetMesh());
	Gloves->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	Gloves->SetLeaderPoseComponent(GetMesh());

	Chest = CreateDefaultSubobject<USkeletalMeshComponent>("Chest");
	Chest->SetupAttachment(GetMesh());
	Chest->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	Chest->SetLeaderPoseComponent(GetMesh());

	Boots = CreateDefaultSubobject<USkeletalMeshComponent>("Boots");
	Boots->SetupAttachment(GetMesh());
	Boots->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	Boots->SetLeaderPoseComponent(GetMesh());

	

}

void AUdemyUmbralCharacter_Base::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(AUdemyUmbralCharacter_Base, bIsStunned);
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


TArray<FTaggedMontage> AUdemyUmbralCharacter_Base::GetAttackMontages_Implementation()
{
	return AttackMontages;
}

UNiagaraSystem* AUdemyUmbralCharacter_Base::GetMeleeAttackEffect_Implementation()
{
	return MeleeAttackEffect;
}

UNiagaraSystem* AUdemyUmbralCharacter_Base::GetBloodEffect_Implementation()
{
	return BloodEffect;
}

UNiagaraSystem* AUdemyUmbralCharacter_Base::GetBloodSplashEffect_Implementation()
{
	return BloodSplashEffect;
}

USoundBase* AUdemyUmbralCharacter_Base::GetHitReactSound_Implementation()
{
	return NoMontageHitReactSound;
}

FTaggedMontage AUdemyUmbralCharacter_Base::GetTaggedMontageByTag_Implementation(const FGameplayTag& MontageTag)
{
	for (FTaggedMontage TaggedMontage: AttackMontages)
	{
		if (TaggedMontage.MontageTag == MontageTag)	return TaggedMontage;
	}
	return FTaggedMontage();
}

int32 AUdemyUmbralCharacter_Base::GetMinionCount_Implementation()
{
	return MinionCount;
}

void AUdemyUmbralCharacter_Base::ChangeMinionCount_Implementation(int32 Amount)
{
	MinionCount+= Amount;
}

ECharacterClass AUdemyUmbralCharacter_Base::GetCharacterClass_Implementation()
{
	return CharacterClass;
}

FOnASCRegistered AUdemyUmbralCharacter_Base::GetOnASCRegisteredDelegate()
{
	return OnASCRegistered;
}

FOnDeath AUdemyUmbralCharacter_Base::GetOnDeathDelegate()
{
	return OnDeath;
}

USkeletalMeshComponent* AUdemyUmbralCharacter_Base::GetWeapon_Implementation()
{
	return Weapon;
}

void AUdemyUmbralCharacter_Base::MulticastHandleDying_Implementation()
{
	if (DeathSound)
	{
		UGameplayStatics::PlaySoundAtLocation(this,DeathSound,GetActorLocation(),GetActorRotation());
	}
	GetMesh()->SetCollisionEnabled(ECollisionEnabled::PhysicsOnly);
	GetMesh()->SetCollisionResponseToChannel(ECC_WorldStatic, ECR_Block);
	bDead = true;
	OnDeathDelegate.Broadcast(this);
}

void AUdemyUmbralCharacter_Base::Die()
{
	Weapon->DetachFromComponent(FDetachmentTransformRules(EDetachmentRule::KeepWorld, true));
	MulticastHandleDeath();
}

void AUdemyUmbralCharacter_Base::Dying()
{
	MulticastHandleDying();
}

void AUdemyUmbralCharacter_Base::MulticastHandleDeath_Implementation()
{
	/*
	if (DeathSound)
	{
		UGameplayStatics::PlaySoundAtLocation(this,DeathSound,GetActorLocation(),GetActorRotation());
	} 
	 */	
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
	BurnDebuffComponent->Deactivate();
	OnDeathDelegate.Broadcast(this);
	//bDead = true;
}


void AUdemyUmbralCharacter_Base::StunTagChanged(const FGameplayTag CallbackTag, int32 NewCount)
{
	if (bIsStunned) return;
	bIsStunned = NewCount > 0;	
	GetCharacterMovement()->MaxWalkSpeed = bIsStunned ? 100.f : BaseWalkSpeed;
}

void AUdemyUmbralCharacter_Base::OnRep_Stunned()
{
	
}

void AUdemyUmbralCharacter_Base::BeginPlay()
{
	Super::BeginPlay();
	
}

FVector AUdemyUmbralCharacter_Base::GetCombatSocketLocation_Implementation(const FGameplayTag& MontageTag)
{
	//TODO:Return correct socket based on Montage Tag
	const FUmbralGameplayTags& GameplayTags = FUmbralGameplayTags::Get();
	if (MontageTag.MatchesTagExact(GameplayTags.CombatSocket_LeftHand))
	{
		return GetMesh()->GetSocketLocation(UnarmedMeleeLHSocket);
	}
	if (MontageTag.MatchesTagExact(GameplayTags.CombatSocket_RightHand))
	{
		return GetMesh()->GetSocketLocation(UnarmedMeleeRHSocket);
	}
	if (MontageTag.MatchesTagExact(GameplayTags.CombatSocket_Weapon) && IsValid(Weapon))
	{
		return Weapon->GetSocketLocation(WeaponTipSocketName);
	}
	if (MontageTag.MatchesTagExact(GameplayTags.CombatSocket_Mouth))
	{
		return GetMesh()->GetSocketLocation(MouthSocket);
	}
	return FVector();
		
	
}

bool AUdemyUmbralCharacter_Base::IsDead_Implementation() const
{
	return bDead;
}

bool AUdemyUmbralCharacter_Base::IsDying_Implementation() const
{
	return bDead;
}

FOnDeathSignature& AUdemyUmbralCharacter_Base::GetOnTargetDeathDelegate()
{
	return OnDeathDelegate;
}

AActor* AUdemyUmbralCharacter_Base::GetAvatar_Implementation()
{
	return this;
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
	if (!IsValid(AbilitySystemComponent)) return;
	UUmbralAbilitySystemComponent* UmbralASC = CastChecked<UUmbralAbilitySystemComponent>(AbilitySystemComponent);

	UmbralASC->AddCharacterAbilities(StartingAbilities);
	UmbralASC->AddCharacterPassiveAbilities(StartingPassiveAbilities);
	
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
	if (IsValid(ClothingDissolveMaterialInstance))
	{   UMaterialInstanceDynamic* ClothingDynamicMatIsnt = UMaterialInstanceDynamic::Create(ClothingDissolveMaterialInstance,this);
		if (Shoulders->GetSkeletalMeshAsset() != nullptr)
		{			
			Shoulders->SetMaterial(0, ClothingDynamicMatIsnt);
			StartWeaponDissolveTimeline(ClothingDynamicMatIsnt);			
		}
		if (Chest->GetSkeletalMeshAsset() != nullptr)
		{			
			Chest->SetMaterial(0, ClothingDynamicMatIsnt);
			StartWeaponDissolveTimeline(ClothingDynamicMatIsnt);			
		}
		if (Pants->GetSkeletalMeshAsset() != nullptr)
		{			
			Pants->SetMaterial(0, ClothingDynamicMatIsnt);
			StartWeaponDissolveTimeline(ClothingDynamicMatIsnt);			
		}
		if (Quiver->GetSkeletalMeshAsset() != nullptr)
		{			
			Quiver->SetMaterial(0, ClothingDynamicMatIsnt);
			StartWeaponDissolveTimeline(ClothingDynamicMatIsnt);			
		}
		if (Helmet->GetSkeletalMeshAsset() != nullptr)
		{			
			Helmet->SetMaterial(0, ClothingDynamicMatIsnt);
			StartWeaponDissolveTimeline(ClothingDynamicMatIsnt);			
		}
		if (Gloves->GetSkeletalMeshAsset() != nullptr)
		{			
			Gloves->SetMaterial(0, ClothingDynamicMatIsnt);
			StartWeaponDissolveTimeline(ClothingDynamicMatIsnt);			
		}
		if (Boots->GetSkeletalMeshAsset() != nullptr)
		{			
			Boots->SetMaterial(0, ClothingDynamicMatIsnt);
			StartWeaponDissolveTimeline(ClothingDynamicMatIsnt);	
		}
		
	}
	
}





