// Copyright Joseph A. Mauro (Revenant Games) 

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "UI/Widget/UdemyUserWidget.h"
#include "UdemyHUD.generated.h"

class UAttributeMenuWidgetContrClass;
class UAttributeSet;
class UAbilitySystemComponent;
class UOverlayWidgetController;
struct FWidgetControllerParams;
/**
 * 
 */
UCLASS()
class UMBRALBRIAR_API AUdemyHUD : public AHUD
{
	GENERATED_BODY()
	
	
public:

	

	UOverlayWidgetController* GetOverlayWidgetController(const FWidgetControllerParams& WCParams);

	void InitOverlay(APlayerController* PC, APlayerState* PS, UAbilitySystemComponent* ASC, UAttributeSet* AS);

	UAttributeMenuWidgetContrClass* GetAttributeMenuWidgetController(const FWidgetControllerParams& WCParams);

	
	
private:

	UPROPERTY()
	TObjectPtr<UUdemyUserWidget> OverlayWidget;

	UPROPERTY(EditAnywhere)
	TSubclassOf<UUdemyUserWidget> OverlayWidgetClass;

	UPROPERTY()
	TObjectPtr<UOverlayWidgetController> OverlayWidgetController;
	
	UPROPERTY(EditAnywhere)
	TSubclassOf<UOverlayWidgetController> OverlayWidgetControllerClass;

		
	UPROPERTY()
	TObjectPtr<UAttributeMenuWidgetContrClass> AttributeMenuWidgetController;
	
	UPROPERTY(EditAnywhere)
	TSubclassOf<UAttributeMenuWidgetContrClass> AttributeMenuWidgetControllerClass;

	
	
protected:
	
};
