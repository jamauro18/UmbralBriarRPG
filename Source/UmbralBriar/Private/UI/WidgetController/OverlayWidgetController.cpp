// Copyright Joseph A. Mauro (Revenant Games) 


#include "UI/WidgetController/OverlayWidgetController.h"

#include "Character/UmbralPlayerState.h"
#include "GameplayAbilitySystem/UmbralAbilitySystemComponent.h"
#include "GameplayAbilitySystem/AttributeSets/BasicAttributeSet.h"
#include "GameplayAbilitySystem/Data/AbilityInfo.h"
#include "GameplayAbilitySystem/Data/LevelUpInfo.h"


void UOverlayWidgetController::BroadcastInitialValues()
{
	const UBasicAttributeSet* UmbralAttributeSet = CastChecked<UBasicAttributeSet>(AttributeSet);
	
	OnHealthChanged.Broadcast(UmbralAttributeSet->GetHealth());
	OnMaxHealthChanged.Broadcast(UmbralAttributeSet->GetMaxHealth());
	OnEnergyChanged.Broadcast(UmbralAttributeSet->GetEnergy());
	OnMaxEnergyChanged.Broadcast(UmbralAttributeSet->GetMaxEnergy());
}

void UOverlayWidgetController::BindCallbacksToDependencies()
{

	AUmbralPlayerState* UmbralPlayerState = CastChecked<AUmbralPlayerState>(PlayerState);
	UmbralPlayerState->OnXPChangedDelegate.AddUObject(this, &UOverlayWidgetController::OnXPChanged);

	
	const UBasicAttributeSet* UmbralAttributeSet = CastChecked<UBasicAttributeSet>(AttributeSet);
	
	AbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(UmbralAttributeSet->GetHealthAttribute()).AddLambda(
			[this](const FOnAttributeChangeData& Data)
			{
				OnHealthChanged.Broadcast(Data.NewValue);
			}
		);
	AbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(UmbralAttributeSet->GetMaxHealthAttribute()).AddLambda(
			[this](const FOnAttributeChangeData& Data)
			{
				OnMaxHealthChanged.Broadcast(Data.NewValue);
			}
		);
	AbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(UmbralAttributeSet->GetEnergyAttribute()).AddLambda(
			[this](const FOnAttributeChangeData& Data)
			{
				OnEnergyChanged.Broadcast(Data.NewValue);
			}
		);
	AbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(UmbralAttributeSet->GetMaxEnergyAttribute()).AddLambda(
			[this](const FOnAttributeChangeData& Data)
			{
				OnMaxEnergyChanged.Broadcast(Data.NewValue);
			}
		);
	
	

	if (UUmbralAbilitySystemComponent* UmbralASC= Cast<UUmbralAbilitySystemComponent>(AbilitySystemComponent))
	{
		if (UmbralASC->bStartupAbilitiesGiven)
		{
			OnInitializeStartupAbilities(UmbralASC);
		}
		else
		{
			UmbralASC->AbilitiesGivenDelegate.AddUObject(this,&UOverlayWidgetController::OnInitializeStartupAbilities);
		}
		
		
		UmbralASC->EffectAssetTags.AddLambda(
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
		
	}
	
	

	
	
}

void UOverlayWidgetController::OnInitializeStartupAbilities(UUmbralAbilitySystemComponent* UmbralAbilitySystemComponent)
{
	//TODO Get Information about all given abilities, look up their ability info, and broadcast it to widgets.
	if (!UmbralAbilitySystemComponent->bStartupAbilitiesGiven) return;
	
	FForEachAbility BroadcastDelegate;
	BroadcastDelegate.BindLambda([this, UmbralAbilitySystemComponent](const FGameplayAbilitySpec& AbilitySpec)
	{
		//TODO: Need a way to figure out the ability tag for a given ability spec.
		FUmbralAbilityInfo Info = AbilityInfo->FindAbilityInfoForTag(UmbralAbilitySystemComponent->GetAbilityTagFromSpec(AbilitySpec));
		Info.InputTag = UmbralAbilitySystemComponent->GetInputTagFromSpec(AbilitySpec);
		AbilityInfoDelegate.Broadcast(Info);
	});
	UmbralAbilitySystemComponent->ForEachAbility(BroadcastDelegate);
}

void UOverlayWidgetController::OnXPChanged(int32 NewXP) const
{
	const AUmbralPlayerState* UmbralPlayerState = CastChecked<AUmbralPlayerState>(PlayerState);
	const ULevelUpInfo* LevelUpInfo = UmbralPlayerState->LevelUpInfo;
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
