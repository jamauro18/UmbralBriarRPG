// Copyright Joseph A. Mauro (Revenant Games) 


#include "UI/WidgetController/OverlayWidgetController.h"

#include "UmbralGameplayTags.h"
#include "Character/UmbralPlayerState.h"
#include "GameplayAbilitySystem/UmbralAbilitySystemComponent.h"
#include "GameplayAbilitySystem/AttributeSets/BasicAttributeSet.h"
#include "GameplayAbilitySystem/Data/AbilityInfo.h"
#include "GameplayAbilitySystem/Data/LevelUpInfo.h"


void UOverlayWidgetController::BroadcastInitialValues()
{
	OnHealthChanged.Broadcast(GetUmbralAS()->GetHealth());
	OnMaxHealthChanged.Broadcast(GetUmbralAS()->GetMaxHealth());
	OnEnergyChanged.Broadcast(GetUmbralAS()->GetEnergy());
	OnMaxEnergyChanged.Broadcast(GetUmbralAS()->GetMaxEnergy());
}

void UOverlayWidgetController::BindCallbacksToDependencies()
{

	GetUmbralPS()->OnXPChangedDelegate.AddUObject(this, &UOverlayWidgetController::OnXPChanged);
	GetUmbralPS()->OnLevelChangedDelegate.AddLambda([this](int32 NewLevel)
			{
				OnPlayerLevelChangedDelegate.Broadcast(NewLevel);
			});

		
	AbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(GetUmbralAS()->GetHealthAttribute()).AddLambda(
			[this](const FOnAttributeChangeData& Data)
			{
				OnHealthChanged.Broadcast(Data.NewValue);
			}
		);
	AbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(GetUmbralAS()->GetMaxHealthAttribute()).AddLambda(
			[this](const FOnAttributeChangeData& Data)
			{
				OnMaxHealthChanged.Broadcast(Data.NewValue);
			}
		);
	AbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(GetUmbralAS()->GetEnergyAttribute()).AddLambda(
			[this](const FOnAttributeChangeData& Data)
			{
				OnEnergyChanged.Broadcast(Data.NewValue);
			}
		);
	AbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(GetUmbralAS()->GetMaxEnergyAttribute()).AddLambda(
			[this](const FOnAttributeChangeData& Data)
			{
				OnMaxEnergyChanged.Broadcast(Data.NewValue);
			}
		);
	
	if (GetUmbralASC())
	{
		if (GetUmbralASC()->bStartupAbilitiesGiven)
		{
			BroadcastAbilityInfo();
		}
		else
		{
			GetUmbralASC()->AbilitiesGivenDelegate.AddUObject(this,&UOverlayWidgetController::BroadcastAbilityInfo);
		}
		
		
		GetUmbralASC()->EffectAssetTags.AddLambda(
		[this](const FGameplayTagContainer& AssetTags)
		{
			for (const FGameplayTag& Tag : AssetTags)
			{
				//"A.1" .MatchesTag("A") will return true, "A" .MatchesTag("A.1") will return false
				FGameplayTag MessageTag = FGameplayTag::RequestGameplayTag(FName("Message"));
				if (Tag.MatchesTag(MessageTag))
				{
					const FUIWidgetRow* Row = GetDataTableRowByTag<FUIWidgetRow>(MessageWidgetDataTable, Tag);
					MessageWidgetRowDelegate.Broadcast(*Row);
				}		
				
			}
			
		}
		);
		GetUmbralASC()->OnAbilityEquipped.AddLambda(
	[this](
		const FGameplayTag& AbilityTag,
		const FGameplayTag& OldInputTag,
		const FGameplayTag& NewInputTag)
	{
		// If the old Input Tag is valid, i.e. the ability had one assigned/was already equipped,
		// broadcast Ability Data with an invalid Ability Tag to clear the Equipped Spell Globe
		// widget corresponding to the old Input Tag.
		if (OldInputTag.IsValid())
		{
			FUmbralAbilityInfo OldAbilityData;
			OldAbilityData.AbilityTag = FGameplayTag();
			OldAbilityData.InputTag = OldInputTag;

			AbilityInfoDelegate.Broadcast(OldAbilityData);
		}

		// Broadcast the new Ability Data corresponding to the equipped ability.
		FUmbralAbilityInfo NewAbilityData =
			AbilityInfo->FindAbilityInfoForTag(AbilityTag);

		NewAbilityData.InputTag = NewInputTag;
		NewAbilityData.StatusTag = FUmbralGameplayTags::Get().Abilities_Status_Equipped;

		const FGameplayAbilitySpec* AbilitySpec =GetUmbralASC()->GetSpecFromAbilityTag(AbilityTag);

		NewAbilityData.Level = AbilitySpec->Level;

		AbilityInfoDelegate.Broadcast(NewAbilityData);
		
	});
		
	}	
	
}


void UOverlayWidgetController::OnXPChanged(int32 NewXP)
{
	const ULevelUpInfo* LevelUpInfo = GetUmbralPS()->LevelUpInfo;
	checkf(LevelUpInfo, TEXT("Unable to find LevelUpInfo, please fill out Umbral Player State Blueprint with Data Asset"));
	const int32 Level = LevelUpInfo->FindLevelForXP(NewXP);
	const int32 MaxLevel = LevelUpInfo->LevelUpInfo.Num();
	if (Level <= MaxLevel && Level > 0 )
	{
		const int32 LevelUpRequirement = LevelUpInfo->LevelUpInfo[Level].LevelUpRequirement;
		const int32 PreviousLevelUpRequirement = LevelUpInfo->LevelUpInfo[Level-1].LevelUpRequirement;
		const int32 DeltaLevelRequirement = LevelUpRequirement - PreviousLevelUpRequirement;
		const int32 XPForThisLevel = NewXP - PreviousLevelUpRequirement;
		const float XPBarPercent = static_cast<float>(XPForThisLevel) / static_cast<float>(DeltaLevelRequirement);
		OnXPPercentChangedDelegate.Broadcast(XPBarPercent);
	}
	
}
