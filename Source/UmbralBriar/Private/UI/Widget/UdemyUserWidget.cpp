// Copyright Joseph A. Mauro (Revenant Games) 


#include "UI/Widget/UdemyUserWidget.h"

void UUdemyUserWidget::SetWidgetController(UObject* InWidgetController)
{
	WidgetController = InWidgetController;
	WidgetControllerSet();
}
