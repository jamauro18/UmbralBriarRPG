// Copyright Joseph A. Mauro (Revenant Games) 


#include "UI/WidgetController/OverlayWidgetController.h"

#include "GameplayAbilitySystem/UmbralAbilitySystemComponent.h"
#include "GameplayAbilitySystem/AttributeSets/BasicAttributeSet.h"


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

	Cast<UUmbralAbilitySystemComponent>(AbilitySystemComponent)->EffectAssetTags.AddLambda(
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
