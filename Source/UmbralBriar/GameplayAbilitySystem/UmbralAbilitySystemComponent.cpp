// Fill out your copyright notice in the Description page of Project Settings.


#include "UmbralAbilitySystemComponent.h"

#include "Characters/UmbralCharacterBase.h"


// Sets default values for this component's properties
UUmbralAbilitySystemComponent::UUmbralAbilitySystemComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}


// Called when the game starts
void UUmbralAbilitySystemComponent::BeginPlay()
{
	Super::BeginPlay();

	// ...
	
}

void UUmbralAbilitySystemComponent::OnRep_ActivateAbilities()
{
	Super::OnRep_ActivateAbilities();

	AUmbralCharacterBase *Character = Cast<AUmbralCharacterBase>(GetOwner());
	if (!Character) return;

	bool bAbilitiesChanged = false;
	if (LastActivatableAbililities.Num() != ActivatableAbilities.Items.Num())
	{
		bAbilitiesChanged = true;
		
	}
	else
	{
		for (int32 i = 0; i < LastActivatableAbililities.Num(); i++)
		{
			if (LastActivatableAbililities[i].Ability != ActivatableAbilities.Items[i].Ability)
			{
				bAbilitiesChanged = true;
				break;
			}
		}
	}
	if (bAbilitiesChanged == true)
	{
		Character->SendAbilitiesChangedEvent();
		LastActivatableAbililities = ActivatableAbilities.Items;		
	}
		
}


// Called every frame
void UUmbralAbilitySystemComponent::TickComponent(float DeltaTime, ELevelTick TickType,
                                                  FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}

