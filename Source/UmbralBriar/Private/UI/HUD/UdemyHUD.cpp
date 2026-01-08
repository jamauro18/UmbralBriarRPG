// Copyright Joseph A. Mauro (Revenant Games) 


#include "UI/HUD/UdemyHUD.h"

#include "Dataflow/DataflowOverlay.h"
#include "UI/WidgetController/AttributeMenuWidgetContrClass.h"
#include "UI/WidgetController/OverlayWidgetController.h"
#include "UI/WidgetController/SpellMenuWidgetController.h"

UOverlayWidgetController* AUdemyHUD::GetOverlayWidgetController(const FWidgetControllerParams& WCParams)
{
	if (OverlayWidgetController == nullptr)
	{
		OverlayWidgetController = NewObject<UOverlayWidgetController>(this, OverlayWidgetControllerClass);
		OverlayWidgetController->SetWidgetControllerParams(WCParams);
		OverlayWidgetController->BindCallbacksToDependencies();

		return OverlayWidgetController;
	}
	return OverlayWidgetController;
}

void AUdemyHUD::InitOverlay(APlayerController* PC, APlayerState* PS, UAbilitySystemComponent* ASC, UAttributeSet* AS)
{
	checkf(OverlayWidgetClass, TEXT("OverlayWidgetClass is not set in BP_UdemyHUD, please set it there."));
	checkf(OverlayWidgetControllerClass, TEXT("OverlayWidgetControllerClass is not set in BP_UdemyHUD, please set it there."));

	
	UUserWidget* Widget = CreateWidget<UUserWidget>(GetWorld(), OverlayWidgetClass);
	OverlayWidget = Cast<UUdemyUserWidget>(Widget);
	if (!OverlayWidget)
	{
		UE_LOG(LogTemp, Error, TEXT("Failed to cast OverlayWidget to UUdemyUserWidget in AUdemyHUD::InitOverlay"));
	}
	
	const FWidgetControllerParams WidgetControllerParams(PC, PS, ASC, AS);	
	UOverlayWidgetController* WidgetController = GetOverlayWidgetController(WidgetControllerParams);
	
	OverlayWidget->SetWidgetController(WidgetController);
	
	if (WidgetController)
	{
		WidgetController->BroadcastInitialValues();
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("WidgetController is null in AUdemyHUD::InitOverlay"));
	}
	
	Widget->AddToViewport();
	
}

UAttributeMenuWidgetContrClass* AUdemyHUD::GetAttributeMenuWidgetController(const FWidgetControllerParams& WCParams)
{
	if (AttributeMenuWidgetController == nullptr)
	{
		AttributeMenuWidgetController = NewObject<UAttributeMenuWidgetContrClass>(this, AttributeMenuWidgetControllerClass);
		AttributeMenuWidgetController->SetWidgetControllerParams(WCParams);
		AttributeMenuWidgetController->BindCallbacksToDependencies();

		return AttributeMenuWidgetController;
	}
	return AttributeMenuWidgetController;
}

USpellMenuWidgetController* AUdemyHUD::GetSpellMenuWidgetController(const FWidgetControllerParams& WCParams)
{
	if (SpellMenuWidgetController == nullptr)
	{
		SpellMenuWidgetController = NewObject<USpellMenuWidgetController>(this, SpellMenuWidgetControllerClass);
		SpellMenuWidgetController->SetWidgetControllerParams(WCParams);
		SpellMenuWidgetController->BindCallbacksToDependencies();

		return SpellMenuWidgetController;
	}
	return SpellMenuWidgetController;
}


