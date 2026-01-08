// Fill out your copyright notice in the Description page of Project Settings.


#include "UmbralAbilitySystemComponent.h"

#include "AbilitySystemBlueprintLibrary.h"
#include "UmbralAbilitySystemLibrary.h"
#include "UmbralGameplayTags.h"
#include "UmbralLogChannels.h"
#include "Abilities/UmbralGameplayAbility.h"
#include "Abilities/UmbralGameplayAbilityBase.h"
#include "Characters/UmbralCharacterBase.h"
#include "Data/AbilityInfo.h"
#include "Interaction/PlayerInterface.h"
#include "Net/UnrealNetwork.h"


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
	if (!bStartupAbilitiesGiven)
	{
		bStartupAbilitiesGiven = true;
		AbilitiesGivenDelegate.Broadcast();
	}	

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

void UUmbralAbilitySystemComponent::OnGiveAbility(FGameplayAbilitySpec& AbilitySpec)
{
	Super::OnGiveAbility(AbilitySpec);
	const bool bIsLocallycontrolled = AbilityActorInfo->IsLocallyControlled();
	if (!bIsLocallycontrolled)return;

	const FGameplayTag StatusTag = GetStatusTagFromSpec(AbilitySpec);
		
	
	if (StatusTag.MatchesTagExact(FUmbralGameplayTags::Get().Abilities_Status_Eligible))
	{
		OnAbilityStatusOrLevelChanged.Broadcast(GetAbilityTagFromSpec(AbilitySpec), StatusTag, AbilitySpec.Level);
	}
	if (StatusTag.MatchesTagExact(FUmbralGameplayTags::Get().Abilities_Status_Equipped))
	{
		OnAbilityStatusOrLevelChanged.Broadcast(GetAbilityTagFromSpec(AbilitySpec), StatusTag, AbilitySpec.Level);
	}
	if (StatusTag.MatchesTagExact(FUmbralGameplayTags::Get().Abilities_Status_Unlocked))
	{
		OnAbilityStatusOrLevelChanged.Broadcast(GetAbilityTagFromSpec(AbilitySpec), StatusTag, AbilitySpec.Level);
	}
	if (StatusTag.MatchesTagExact(FUmbralGameplayTags::Get().Abilities_Status_Locked))
	{
		OnAbilityStatusOrLevelChanged.Broadcast(GetAbilityTagFromSpec(AbilitySpec), StatusTag, AbilitySpec.Level);
	}
	//AbilityStatusChanged.Broadcast(GetAbilityTagFromSpec(AbilitySpec), StatusTag, AbilitySpec.Level);
	
}

void UUmbralAbilitySystemComponent::ClientUpdateAbilityStatus_Implementation(const FGameplayTag& AbilityTag, const FGameplayTag& StatusTag, int32 AbilityLevel)
{
	OnAbilityStatusOrLevelChanged.Broadcast(AbilityTag, StatusTag, AbilityLevel);
	
}

// Called every frame
void UUmbralAbilitySystemComponent::TickComponent(float DeltaTime, ELevelTick TickType,
                                                  FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}

void UUmbralAbilitySystemComponent::AbilityActorInfoSet()
{
	OnGameplayEffectAppliedDelegateToSelf.AddUObject(this, &UUmbralAbilitySystemComponent::ClientEffectApplied);
	
}

void UUmbralAbilitySystemComponent::Server_EquipAbility_Implementation(const FGameplayTag& AbilityTag,	const FGameplayTag& NewInputTag)
{	
	FGameplayAbilitySpec* AbilitySpec = GetSpecFromAbilityTag(AbilityTag);
    if (AbilitySpec)
    {
        FGameplayTag StatusTag = GetStatusTagFromSpec(*AbilitySpec);
        const FUmbralGameplayTags& GameplayTags = FUmbralGameplayTags::Get();
        const bool bStatusValid = StatusTag.MatchesTagExact(GameplayTags.Abilities_Status_Eligible) || StatusTag.MatchesTagExact(GameplayTags.Abilities_Status_Equipped);
        if (bStatusValid)
        {
            // If there is already an ability having the new Input Tag, clear it, and set its Status Tag = "Eligible",
            // in other words, unequip it.
            FGameplayAbilitySpec* CurrentAbilitySpec = GetAbilitySpecFromInputTag(NewInputTag);
            if (CurrentAbilitySpec)
            {
                const FGameplayTag CurrentAbilityTag = GetAbilityTagFromSpec(*CurrentAbilitySpec);

                CurrentAbilitySpec->GetDynamicSpecSourceTags().RemoveTag(NewInputTag);
                CurrentAbilitySpec->GetDynamicSpecSourceTags().RemoveTag(GameplayTags.Abilities_Status_Equipped);
                CurrentAbilitySpec->GetDynamicSpecSourceTags().AddTag(GameplayTags.Abilities_Status_Eligible);

                MarkAbilitySpecDirty(*CurrentAbilitySpec);
            	const FGameplayTag OldInputTag = GetInputTagFromSpec(*AbilitySpec);
                Client_BroadcastOnAbilityUnequipped(CurrentAbilityTag);
            }

            // Cache the old Input Tag.
            const FGameplayTag OldInputTag = GetInputTagFromSpec(*AbilitySpec);

            // Clear this ability's Input Tag.
            ClearAbilityInputTag(*AbilitySpec);

            // Add the new Input Tag to this ability.
            AbilitySpec->GetDynamicSpecSourceTags().AddTag(NewInputTag);

            // Set this ability's Status Tag = "Equipped" (if needed).
            if (StatusTag.MatchesTagExact(GameplayTags.Abilities_Status_Eligible))
            {
                AbilitySpec->GetDynamicSpecSourceTags().RemoveTag(GameplayTags.Abilities_Status_Eligible);
                AbilitySpec->GetDynamicSpecSourceTags().AddTag(GameplayTags.Abilities_Status_Equipped);
            }

            MarkAbilitySpecDirty(*AbilitySpec);
            Client_BroadcastOnAbilityEquipped(AbilityTag, OldInputTag, NewInputTag);
        }
    }
	
}

void UUmbralAbilitySystemComponent::AddCharacterAbilities(const TArray<TSubclassOf<UGameplayAbility>>& StartupAbilities)
{
	for (const TSubclassOf<UGameplayAbility>& AbilityClass : StartupAbilities)
	{		
		FGameplayAbilitySpec AbilitySpec = FGameplayAbilitySpec(AbilityClass, 1);
		if (const UUmbralGameplayAbilityBase* UmbralAbility = Cast<UUmbralGameplayAbilityBase>(AbilitySpec.Ability))
		{
			AbilitySpec.GetDynamicSpecSourceTags().AddTag(UmbralAbility->StartupInputTag);
			AbilitySpec.GetDynamicSpecSourceTags().AddTag(FUmbralGameplayTags::Get().Abilities_Status_Equipped);
			ClientUpdateAbilityStatus(GetAbilityTagFromSpec(AbilitySpec),FUmbralGameplayTags::Get().Abilities_Status_Equipped, 1);
			GiveAbility(AbilitySpec);
		}
	}
	bStartupAbilitiesGiven = true;
	AbilitiesGivenDelegate.Broadcast();
	
}

void UUmbralAbilitySystemComponent::AddCharacterPassiveAbilities(
	const TArray<TSubclassOf<UGameplayAbility>>& StartupPassiveAbilities)
{
	for (const TSubclassOf<UGameplayAbility>& AbilityClass : StartupPassiveAbilities)
	{	
		
		FGameplayAbilitySpec AbilitySpec = FGameplayAbilitySpec(AbilityClass, 1);
		GiveAbilityAndActivateOnce(AbilitySpec);
	}
	

	
}

void UUmbralAbilitySystemComponent::AbilityInputTagPressed(const FGameplayTag& InputTag)
{
	if (!InputTag.IsValid()) return;
	FScopedAbilityListLock ActiveScopeLoc(*this);
	for (FGameplayAbilitySpec& AbilitySpec : GetActivatableAbilities())
	{
		if (AbilitySpec.GetDynamicSpecSourceTags().HasTagExact(InputTag) && AbilitySpec.IsActive())
		{			
			AbilitySpecInputPressed(AbilitySpec);
			TArray<UGameplayAbility*> Instances = AbilitySpec.GetAbilityInstances();
			const FGameplayAbilityActivationInfo& ActivationInfo = Instances.Last() -> GetCurrentActivationInfoRef();
			InvokeReplicatedEvent(EAbilityGenericReplicatedEvent::InputPressed, AbilitySpec.Handle, ActivationInfo.GetActivationPredictionKey());
			
		}
	}
	
}

void UUmbralAbilitySystemComponent::AbilityInputTagHeld(const FGameplayTag& InputTag)
{
	if (!InputTag.IsValid()) return;
	for (FGameplayAbilitySpec AbilitySpec : GetActivatableAbilities())
	{
		if (AbilitySpec.GetDynamicSpecSourceTags().HasTagExact(InputTag))
		{
			AbilitySpecInputPressed(AbilitySpec);
			if (!AbilitySpec.IsActive())
			{
				TryActivateAbility(AbilitySpec.Handle);
			}	
			
		}
	}
	
}

void UUmbralAbilitySystemComponent::AbilityInputTagReleased(const FGameplayTag& InputTag)
{
	if (!InputTag.IsValid()) return;
	for (FGameplayAbilitySpec AbilitySpec : GetActivatableAbilities())
	{
		if (AbilitySpec.GetDynamicSpecSourceTags().HasTagExact(InputTag)&& AbilitySpec.IsActive())
		{
			AbilitySpecInputReleased(AbilitySpec);
			TArray<UGameplayAbility*> Instances = AbilitySpec.GetAbilityInstances();
			const FGameplayAbilityActivationInfo& ActivationInfo = Instances.Last() -> GetCurrentActivationInfoRef();
			InvokeReplicatedEvent(EAbilityGenericReplicatedEvent::InputReleased, AbilitySpec.Handle, ActivationInfo.GetActivationPredictionKey());
		}
	}
}

void UUmbralAbilitySystemComponent::ForEachAbility(const FForEachAbility& Delegate)
{
	FScopedAbilityListLock ActiveScopeLock(*this);
	for (const FGameplayAbilitySpec& AbilitySpec : GetActivatableAbilities())
	{
		if (!Delegate.ExecuteIfBound(AbilitySpec))
		{
			UE_LOG(LogUmbral,Error, TEXT("Failed to execute delegate in %hs"), __FUNCTION__);
		}
	}
}

FGameplayTag UUmbralAbilitySystemComponent::GetAbilityTagFromSpec(const FGameplayAbilitySpec& AbilitySpec)
{
	if (AbilitySpec.Ability)
	{
		for (FGameplayTag Tag :AbilitySpec.Ability.Get()->AbilityTags)
		{
			if (Tag.MatchesTag(FGameplayTag::RequestGameplayTag(FName("Abilities"))))
			{
				return Tag;
			}
		}
	}
	return FGameplayTag();
}

FGameplayTag UUmbralAbilitySystemComponent::GetInputTagFromSpec(const FGameplayAbilitySpec& AbilitySpec)
{
	for (FGameplayTag Tag : AbilitySpec.GetDynamicSpecSourceTags())
	{
		if (Tag.MatchesTag(FGameplayTag::RequestGameplayTag(FName("InputTag"))))
		{
			return Tag;
		}
	}
	return FGameplayTag();
}

FGameplayTag UUmbralAbilitySystemComponent::GetStatusTagFromSpec(const FGameplayAbilitySpec& AbilitySpec)
{
	
	for (FGameplayTag StatusTag : AbilitySpec.GetDynamicSpecSourceTags())
	{
		if (StatusTag.MatchesTag(FGameplayTag::RequestGameplayTag(FName("Abilities.Status"))))
		{
			return StatusTag;
		}
	}
	return FGameplayTag();
}


void UUmbralAbilitySystemComponent::UpgradeAttribute(const FGameplayTag& AttributeTag)
{
	if (GetAvatarActor()->Implements<UPlayerInterface>())
	{
		if (IPlayerInterface::Execute_GetAttributePoints(GetAvatarActor()) > 0)
		{
			ServerUpgradeAttribute(AttributeTag);
		}
	}
}

FGameplayAbilitySpec* UUmbralAbilitySystemComponent::GetSpecFromAbilityTag(const FGameplayTag& AbilityTag)
{
	FScopedAbilityListLock ActiveScopeLock(*this);
	for (FGameplayAbilitySpec& AbilitySpec : GetActivatableAbilities())
	{
		for (FGameplayTag Tag :AbilitySpec.Ability.Get()->AbilityTags)
		{
			if (Tag.MatchesTag(AbilityTag))
			{
				return &AbilitySpec;
			}
		}
	}
	return nullptr;
}
void UUmbralAbilitySystemComponent::UpdateAbilityStatus(int32 Level)
{
	
	if (UAbilityInfo* AbilityInfo = UUmbralAbilitySystemLibrary::GetAbilityInfo(GetAvatarActor()))
	{
		for (const FUmbralAbilityInfo& Info : AbilityInfo->AbilityInformation)
		{
			FGameplayAbilitySpec AbilitySpec = FGameplayAbilitySpec(Info.AbilityClass, 1);
			if (!Info.AbilityTag.IsValid()) continue;
			if (Level < Info.LevelRequirement)
			{				
				AbilitySpec.GetDynamicSpecSourceTags().AddTag(FUmbralGameplayTags::Get().Abilities_Status_Locked);
				ClientUpdateAbilityStatus(Info.AbilityTag,FUmbralGameplayTags::Get().Abilities_Status_Locked, 1);	
			}
			if (GetSpecFromAbilityTag(Info.AbilityTag) == nullptr)
			{
				
				AbilitySpec.GetDynamicSpecSourceTags().AddTag(FUmbralGameplayTags::Get().Abilities_Status_Unlocked);
				GiveAbility(AbilitySpec);
				ClientUpdateAbilityStatus(Info.AbilityTag,FUmbralGameplayTags::Get().Abilities_Status_Unlocked, AbilitySpec.Level);
			}
			else
			{
				FGameplayAbilitySpec* Spec = GetSpecFromAbilityTag(Info.AbilityTag);
				const FUmbralGameplayTags GameplayTags = FUmbralGameplayTags::Get();
				FGameplayTag Status = GetStatusTagFromSpec(*Spec);
				if (Level>= Info.LevelRequirement && Status.MatchesTagExact(GameplayTags.Abilities_Status_Locked))
				{
					Spec->GetDynamicSpecSourceTags().RemoveTag(GameplayTags.Abilities_Status_Locked);
					Spec->GetDynamicSpecSourceTags().AddTag(GameplayTags.Abilities_Status_Unlocked);
					Status = GameplayTags.Abilities_Status_Unlocked;
					ClientUpdateAbilityStatus(Info.AbilityTag,Status, Spec->Level);
					GiveAbility(*Spec);					
				}				
			}
			
		}
	}
	;
		
}

bool UUmbralAbilitySystemComponent::GetAbilityDescriptionsFromTagAndLevel(const FGameplayTag& AbilityTag,
	const int32 Level, FString& OutDescription, FString& OutNextLevelDescription)
{
	if (const FGameplayAbilitySpec* AbilitySpec = GetSpecFromAbilityTag(AbilityTag))
	{	const FUmbralGameplayTags GameplayTags = FUmbralGameplayTags::Get();
		FGameplayTag Status = GetStatusTagFromSpec(*AbilitySpec);
		UUmbralGameplayAbilityBase* UmbralAbility = Cast<UUmbralGameplayAbilityBase>(AbilitySpec->Ability);
		if (Status.MatchesTagExact(GameplayTags.Abilities_Status_Unlocked))
		{
			OutDescription =  UmbralAbility->GetUnlockDescription();
			OutNextLevelDescription =UmbralAbility->GetDescription(Level+1);
			return true;
			
		}
		if (Status.MatchesTagExact(GameplayTags.Abilities_Status_Equipped) || Status.MatchesTagExact(GameplayTags.Abilities_Status_Eligible))
		{
			OutDescription =  UmbralAbility->GetDescription(Level);
			OutNextLevelDescription =UmbralAbility->GetNextLevelDescription(Level + 1);
			return true;
		}
		if (Status.MatchesTagExact(GameplayTags.Abilities_Status_Locked))
		{
			const UAbilityInfo* AbilityInfo = UUmbralAbilitySystemLibrary::GetAbilityInfo(GetAvatarActor());
			OutDescription =  UUmbralGameplayAbilityBase::GetLockedDescriptoin(AbilityInfo->FindAbilityInfoForTag(AbilityTag).LevelRequirement);
			OutNextLevelDescription =FString();
			return true;
		}
	}
	const UAbilityInfo* AbilityInfo = UUmbralAbilitySystemLibrary::GetAbilityInfo(GetAvatarActor());
	OutDescription =  UUmbralGameplayAbilityBase::GetLockedDescriptoin(AbilityInfo->FindAbilityInfoForTag(AbilityTag).LevelRequirement);
	OutNextLevelDescription =FString();
	return false; 
}

FGameplayAbilitySpec* UUmbralAbilitySystemComponent::GetAbilitySpecFromInputTag(const FGameplayTag& InputTag)
{
	FScopedAbilityListLock ScopedAbilityListLock(*this);

	for (FGameplayAbilitySpec& AbilitySpec : GetActivatableAbilities())
	{
		if (AbilitySpec.GetDynamicSpecSourceTags().HasTagExact(InputTag))
		{
			return &AbilitySpec;
		}
	}

	return nullptr;
}

void UUmbralAbilitySystemComponent::ClearAbilityInputTag(FGameplayAbilitySpec& AbilitySpec)
{
	const FGameplayTag InputTag = GetInputTagFromSpec(AbilitySpec);
	AbilitySpec.GetDynamicSpecSourceTags().RemoveTag(InputTag);
	MarkAbilitySpecDirty(AbilitySpec);
}

void UUmbralAbilitySystemComponent::Client_BroadcastOnAbilityUnequipped_Implementation(const FGameplayTag& AbilityTag)
{
	OnAbilityUnequipped.Broadcast(AbilityTag);
}

void UUmbralAbilitySystemComponent::Client_BroadcastOnAbilityEquipped_Implementation(const FGameplayTag& AbilityTag, const FGameplayTag& OldInputTag, const FGameplayTag& NewInputTag)
{
	OnAbilityEquipped.Broadcast(AbilityTag, OldInputTag, NewInputTag);
}


void UUmbralAbilitySystemComponent::ServerSpendSkillPoint_Implementation(const FGameplayTag& AbilityTag)
{
	if (FGameplayAbilitySpec* AbilitySpec = GetSpecFromAbilityTag(AbilityTag))
	{
		if (GetAvatarActor()->Implements<UPlayerInterface>())
		{
			IPlayerInterface::Execute_AddToSpellPoints(GetAvatarActor(), -1);
		}
		
		const FUmbralGameplayTags GameplayTags = FUmbralGameplayTags::Get();
		FGameplayTag Status = GetStatusTagFromSpec(*AbilitySpec);
		if (Status.MatchesTagExact(GameplayTags.Abilities_Status_Unlocked))
		{
			AbilitySpec->GetDynamicSpecSourceTags().RemoveTag(GameplayTags.Abilities_Status_Unlocked);
			AbilitySpec->GetDynamicSpecSourceTags().AddTag(GameplayTags.Abilities_Status_Eligible);
			Status = GameplayTags.Abilities_Status_Eligible;
		}
		else if (Status.MatchesTagExact(GameplayTags.Abilities_Status_Equipped) || Status.MatchesTagExact(GameplayTags.Abilities_Status_Eligible))
		{
			AbilitySpec->Level +=1;
		}
		ClientUpdateAbilityStatus(AbilityTag,Status, AbilitySpec->Level);
		MarkAbilitySpecDirty(*AbilitySpec);
	}
}

void UUmbralAbilitySystemComponent::ServerUpgradeAttribute_Implementation(const FGameplayTag& AttributeTag)
{
	FGameplayEventData Payload;
	Payload.EventTag = AttributeTag;
	Payload.EventMagnitude = 1;
	UAbilitySystemBlueprintLibrary::SendGameplayEventToActor(GetAvatarActor(), AttributeTag, Payload);
	if (GetAvatarActor()->Implements<UPlayerInterface>())
	{
		IPlayerInterface::Execute_AddToAttributePoints(GetAvatarActor(), -1);
	}
}

void UUmbralAbilitySystemComponent::ClientEffectApplied_Implementation(UAbilitySystemComponent* AbilitySystemComponent,
                                                                       const FGameplayEffectSpec& EffectSpec, FActiveGameplayEffectHandle ActiveEffectHandle)
{
	FGameplayTagContainer TagContainer;
	EffectSpec.GetAllAssetTags(TagContainer);
	EffectAssetTags.Broadcast(TagContainer);
	
}
