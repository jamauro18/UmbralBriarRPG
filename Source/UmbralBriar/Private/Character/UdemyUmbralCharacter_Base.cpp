// Copyright Joseph A. Mauro (Revenant Games) 


#include "Character/UdemyUmbralCharacter_Base.h"

// Sets default values
AUdemyUmbralCharacter_Base::AUdemyUmbralCharacter_Base()
{
	PrimaryActorTick.bCanEverTick = false;
	Weapon = CreateDefaultSubobject<USkeletalMeshComponent>("Weapon");
	Weapon->SetupAttachment(GetMesh(), FName("WeaponHandSocket"));
	Weapon->SetCollisionEnabled(ECollisionEnabled::NoCollision);

}

UAbilitySystemComponent* AUdemyUmbralCharacter_Base::GetAbilitySystemComponent() const
{
	return AbilitySystemComponent;
}

void AUdemyUmbralCharacter_Base::BeginPlay()
{
	Super::BeginPlay();
	
}



