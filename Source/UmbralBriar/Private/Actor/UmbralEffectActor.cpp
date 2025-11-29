// Copyright Joseph A. Mauro (Revenant Games) 


#include "Actor/UmbralEffectActor.h"

#include "AbilitySystemComponent.h"
#include "AbilitySystemInterface.h"
#include "GameplayAbilitySystem/AttributeSets/BasicAttributeSet.h"

// Sets default values
AUmbralEffectActor::AUmbralEffectActor()
{
	PrimaryActorTick.bCanEverTick = false;

	
	Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
	SetRootComponent(Mesh);
	SphereComponent = CreateDefaultSubobject<USphereComponent>(TEXT("SphereComponent"));
	SphereComponent->SetupAttachment(GetRootComponent());

}

void AUmbralEffectActor::OnOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (IAbilitySystemInterface* ASCInterface = Cast<IAbilitySystemInterface>(OtherActor))
	{
		//TODO: Fix this to apply Gameplay Effect. For Now just directly modify Health Attribute.
		const UBasicAttributeSet* UmbralAttributeSet = Cast<UBasicAttributeSet>(ASCInterface->GetAbilitySystemComponent()->GetAttributeSet(UBasicAttributeSet::StaticClass()));

		UBasicAttributeSet* MutableUmbralAttributeSet = const_cast<UBasicAttributeSet*>(UmbralAttributeSet);
		MutableUmbralAttributeSet->SetHealth(UmbralAttributeSet->GetHealth()+25.f);
		Destroy();
	}
	
	
}

void AUmbralEffectActor::EndOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	
}

void AUmbralEffectActor::BeginPlay()
{
	Super::BeginPlay();

	SphereComponent->OnComponentBeginOverlap.AddDynamic(this, &AUmbralEffectActor::OnOverlap);
	SphereComponent->OnComponentEndOverlap.AddDynamic(this, &AUmbralEffectActor::EndOverlap);
	
}



