// Copyright Epic Games, Inc. All Rights Reserved.


#include "UmbralBriarPlayerController.h"

#include "AbilitySystemBlueprintLibrary.h"
#include "AbilitySystemComponent.h"
#include "EnhancedInputSubsystems.h"
#include "Engine/LocalPlayer.h"
#include "InputMappingContext.h"
#include "Blueprint/UserWidget.h"
#include "UmbralBriar.h"
#include "Character/UdemyUmbralEnemy.h"
#include "GameplayAbilitySystem/UmbralAbilitySystemComponent.h"
#include "Input/UmbralInputComponent.h"
#include "Interaction/EnemyInterface.h"
#include "GameFramework/Character.h"
#include "UI/Widget/DamageTextComponent.h"
#include "Widgets/Input/SVirtualJoystick.h"

void AUmbralBriarPlayerController::PlayerTick(float DeltaTime)
{
	Super::PlayerTick(DeltaTime);
	CursorTrace();
	
}

void AUmbralBriarPlayerController::ShowDamageNumber_Implementation(float DamageAmount, ACharacter* TargetCharacter, bool bBlockedHit, bool bCriticalHit)
{
	if (IsValid(TargetCharacter) && DamageTextComponentClass && IsLocalController())
	{
		UDamageTextComponent* DamageText = NewObject<UDamageTextComponent>(TargetCharacter, DamageTextComponentClass);
		DamageText->RegisterComponent();
		DamageText->AttachToComponent(TargetCharacter->GetRootComponent(), FAttachmentTransformRules::KeepRelativeTransform);
		DamageText->DetachFromComponent(FDetachmentTransformRules::KeepWorldTransform);
		
		DamageText->SetDamageText(DamageAmount,bBlockedHit,bCriticalHit);
	}
}

void AUmbralBriarPlayerController::CursorTrace()
{
	
	GetHitResultUnderCursor(ECC_Visibility, false, CursorHit);
	
	
	if (!CursorHit.bBlockingHit)
	{
		if (CurrentMouseCursor != EMouseCursor::Default) CurrentMouseCursor = EMouseCursor::Default;
		return;
	}		
		if (CursorHit.GetActor()->IsA(AUdemyUmbralCharacter_Base::StaticClass()))
		{
			if (CurrentMouseCursor != EMouseCursor::Custom) CurrentMouseCursor = EMouseCursor::Custom;
			
		}else
		{
			if (CurrentMouseCursor != EMouseCursor::Default) CurrentMouseCursor = EMouseCursor::Default;
		}
	LastActor = CurrentActor;
	CurrentActor = CursorHit.GetActor();
	if (LastActor != CurrentActor)
	{
		if (LastActor) LastActor->UnhighlightActor();		
		if (CurrentActor) CurrentActor->HighlightActor();
	}
	
	
}

void AUmbralBriarPlayerController::AbilityInputTagPressed(FGameplayTag InputTag)
{
	
}

void AUmbralBriarPlayerController::AbilityInputTagReleased(FGameplayTag InputTag)
{
	if (GetASC()) GetASC()->AbilityInputTagReleased(InputTag);
	return;
	
}

void AUmbralBriarPlayerController::AbilityInputTagHeld(FGameplayTag InputTag)
{
	if (GetASC()) GetASC()->AbilityInputTagHeld(InputTag);
	return;
	
}

UUmbralAbilitySystemComponent* AUmbralBriarPlayerController::GetASC()
{
	if (UmbralAbilitySystemComponent == nullptr)
	{
		UmbralAbilitySystemComponent = Cast<UUmbralAbilitySystemComponent>( UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(GetPawn<APawn>()));
	}
	return UmbralAbilitySystemComponent;
}

void AUmbralBriarPlayerController::BeginPlay()
{
	Super::BeginPlay();
	

	// only spawn touch controls on local player controllers
	if (SVirtualJoystick::ShouldDisplayTouchInterface() && IsLocalPlayerController())
	{
		// spawn the mobile controls widget
		MobileControlsWidget = CreateWidget<UUserWidget>(this, MobileControlsWidgetClass);

		if (MobileControlsWidget)
		{MobileControlsWidget->AddToPlayerScreen(0);
			
		} else {UE_LOG(LogUmbralBriar, Error, TEXT("Could not spawn mobile controls widget."));		}

	}
}

void AUmbralBriarPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();

	UUmbralInputComponent* UmbralInputComponent = CastChecked<UUmbralInputComponent>(InputComponent);

	UmbralInputComponent->BindAbilityActions(InputConfig, this,
		&ThisClass::AbilityInputTagPressed,
		&ThisClass::AbilityInputTagReleased,
		&ThisClass::AbilityInputTagHeld);
	

	
	// only add IMCs for local player controllers
	if (IsLocalPlayerController())
	{		
		// Add Input Mapping Contexts
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer()))
		{
			for (UInputMappingContext* CurrentContext : DefaultMappingContexts)
			{
				Subsystem->AddMappingContext(CurrentContext, 0);
			}

			// only add these IMCs if we're not using mobile touch input
			if (!SVirtualJoystick::ShouldDisplayTouchInterface())
			{
				for (UInputMappingContext* CurrentContext : MobileExcludedMappingContexts)
				{
					Subsystem->AddMappingContext(CurrentContext, 0);
				}
			}
		}
	}
}
