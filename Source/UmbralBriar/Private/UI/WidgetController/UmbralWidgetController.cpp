// Copyright Joseph A. Mauro (Revenant Games) 


#include "UI/WidgetController/UmbralWidgetController.h"

#include "UmbralBriarPlayerController.h"
#include "Character/UmbralPlayerState.h"
#include "GameplayAbilitySystem/UmbralAbilitySystemComponent.h"
#include "GameplayAbilitySystem/Data/AbilityInfo.h"
#include "GameplayAbilitySystem/AttributeSets/BasicAttributeSet.h"

void UUmbralWidgetController::SetWidgetControllerParams(const FWidgetControllerParams& WCParams)
{
	PlayerController = WCParams.PlayerController;
	PlayerState = WCParams.PlayerState;
	AbilitySystemComponent = WCParams.AbilitySystemComponent;
	AttributeSet = WCParams.AttributeSet;
}

void UUmbralWidgetController::BroadcastInitialValues()
{
}

void UUmbralWidgetController::BindCallbacksToDependencies()
{
}

void UUmbralWidgetController::BroadcastAbilityInfo()
{
	if (!GetUmbralASC()->bStartupAbilitiesGiven) return;
	
	FForEachAbility BroadcastDelegate;
	BroadcastDelegate.BindLambda([this](const FGameplayAbilitySpec& AbilitySpec)
	{
		
		FUmbralAbilityInfo Info = AbilityInfo->FindAbilityInfoForTag(UmbralAbilitySystemComponent->GetAbilityTagFromSpec(AbilitySpec));
		Info.InputTag = UUmbralAbilitySystemComponent::GetInputTagFromSpec(AbilitySpec);
		Info.StatusTag= UUmbralAbilitySystemComponent::GetStatusTagFromSpec(AbilitySpec);
		Info.Level = AbilitySpec.Level;
		AbilityInfoDelegate.Broadcast(Info);
	});
	GetUmbralASC()->ForEachAbility(BroadcastDelegate);
}

AUmbralBriarPlayerController* UUmbralWidgetController::GetUmbralPC()
{
	if (UmbralPlayerController == nullptr)
	{
		UmbralPlayerController = Cast<AUmbralBriarPlayerController>(PlayerController);
	}
	return UmbralPlayerController;
}

AUmbralPlayerState* UUmbralWidgetController::GetUmbralPS()
{
	if (UmbralPlayerState == nullptr)
	{
		UmbralPlayerState = Cast<AUmbralPlayerState>(PlayerState);
	}
	return UmbralPlayerState;
}

UUmbralAbilitySystemComponent* UUmbralWidgetController::GetUmbralASC()
{
	if (UmbralAbilitySystemComponent == nullptr)
	{
		UmbralAbilitySystemComponent = Cast<UUmbralAbilitySystemComponent>(AbilitySystemComponent);
	}
	return UmbralAbilitySystemComponent;
}

UBasicAttributeSet* UUmbralWidgetController::GetUmbralAS()
{
	if (UmbralAttributeSet == nullptr)
	{
		UmbralAttributeSet = Cast<UBasicAttributeSet>(AttributeSet);
	}
	return UmbralAttributeSet;
}
