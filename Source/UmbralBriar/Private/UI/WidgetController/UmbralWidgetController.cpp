// Copyright Joseph A. Mauro (Revenant Games) 


#include "UI/WidgetController/UmbralWidgetController.h"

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
