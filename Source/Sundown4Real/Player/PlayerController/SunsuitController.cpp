// Fill out your copyright notice in the Description page of Project Settings.


#include "SunsuitController.h"

#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "Components/CanvasPanel.h"
#include "Engine/Engine.h"
#include "Engine/GameViewportClient.h"
#include "GameFramework/Character.h"
#include "Inventory/InventoryManagement/Components/PlayerInventoryComponent/Inv_PlayerInventoryComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Inventory/AttachmentManagement/Components/ToolComponent/Inv_ToolComponent.h"
#include "Inventory/Widgets/ItemDescription/InventoryItemDescription/Inv_InventoryItemDescription.h"
#include "UI/PlayerBars/PlayerBarsWidget.h"
#include "UI/HUDWidget/HUDWidget.h"
#include "UI/PauseMenu/PauseMenu.h"

ASunsuitController::ASunsuitController()
{
	PrimaryActorTick.bCanEverTick = true;
	TraceLength = 500.0;
	ItemTraceChannel = ECC_GameTraceChannel1;
}

void ASunsuitController::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
}

void ASunsuitController::ToggleInventory()
{
	if (!InventoryComponent.IsValid()) return;
	InventoryComponent->ToggleMenus();
}

void ASunsuitController::OpenCrafting()
{
	if (!InventoryComponent.IsValid()) return;
	InventoryComponent->OpenCraftingMenu();
}

void ASunsuitController::BeginPlay()
{
	Super::BeginPlay();
	
	UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer());
	if (IsValid(Subsystem))
	{
		for (UInputMappingContext* CurrentContext : DefaultIMCs)
		{
			Subsystem->AddMappingContext(CurrentContext, 0);
		}
		
		InventoryComponent = FindComponentByClass<UInv_PlayerInventoryComponent>();
		ToolComponent = FindComponentByClass<UInv_ToolComponent>();
		
		CreateHUDWidget();
	}
}

void ASunsuitController::CreateHUDWidget()
{
	if (!IsLocalController()) return;
	HUDWidget = CreateWidget<UHUDWidget>(this, HUDWidgetClass);
	if (IsValid(HUDWidget))
	{
		HUDWidget->AddToViewport();
	}
	PlayerBarsWidget = CreateWidget<UPlayerBarsWidget>(this, PlayerBarsWidgetClass);
	if (IsValid(PlayerBarsWidget))
	{
		PlayerBarsWidget->AddToViewport();
	}
}


void ASunsuitController::SetupInputComponent()
{
	Super::SetupInputComponent();

}

void ASunsuitController::HotbarSlotSelect(int32 HotbarIndex)
{
	if (!InventoryComponent.IsValid()) return;
	InventoryComponent->SelectHotbarSlot(HotbarIndex);
}

void ASunsuitController::PrimaryUseTool()
{
	if (!ToolComponent.IsValid()) return;
	ToolComponent->PrimaryUseTool();
}

void ASunsuitController::SecondaryUseTool()
{
	if (!ToolComponent.IsValid()) return;
	ToolComponent->SecondaryUseTool();
}


void ASunsuitController::PauseGame()
{
	if (!IsLocalController()) return;
	PauseMenuWidget = CreateWidget<UPauseMenu>(this, PauseMenuWidgetClass);
	if (IsValid(PauseMenuWidget))
	{
		PauseMenuWidget->AddToViewport();
	}
	
	ActivateUI();
}

void ASunsuitController::ActivateUI()
{
	FInputModeGameAndUI InputMode;
	
	InputMode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
	
	SetInputMode(InputMode);
	SetShowMouseCursor(true);
	SetMouseCursorWidget(EMouseCursor::Default, GetVisibleCursorWidget());;
	
	if (HUDWidget)
	{
		HUDWidget->HideCrosshair();
	}
}

void ASunsuitController::DeactivateUI()
{
	FInputModeGameOnly InputMode;
	
	SetInputMode(InputMode);
	SetShowMouseCursor(false);
	
	if (HUDWidget)
	{
		HUDWidget->ShowCrosshair();
	}
}

UUserWidget* ASunsuitController::GetVisibleCursorWidget()
{
	if (!IsValid(VisibleCursorWidget))
	{
		VisibleCursorWidget = CreateWidget<UUserWidget>(this, VisibleCursorWidgetClass);
	}
	return VisibleCursorWidget;
}

void ASunsuitController::PossessPlayer()
{
	if (!PlayerPawn.IsValid()) return;
	Possess(PlayerPawn.Get());

	SetReceivingPlayerInput(true);
	SetReceivingShipInput(false);
}

void ASunsuitController::PossessPlayer(APawn* PPawn)
{
	Possess(PPawn);
	
	SetReceivingPlayerInput(true);
	SetReceivingShipInput(false);
}

void ASunsuitController::PossessShip(APawn* Ship)
{
	Possess(Ship);
	
	SetReceivingPlayerInput(false);
	SetReceivingShipInput(true);
}

void ASunsuitController::SetReceivingPlayerInput(bool bReceivingPlayerInput)
{
	UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer());
	if (IsValid(Subsystem))
	{
		for (UInputMappingContext* CurrentContext : DefaultIMCs)
		{
			if (bReceivingPlayerInput)
			{
				Subsystem->AddMappingContext(CurrentContext, 0);
			}
			else
			{
				Subsystem->RemoveMappingContext(CurrentContext);
			}
		}
	}
}

void ASunsuitController::SetReceivingShipInput(bool bReceivingShipInput)
{
	UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer());
	if (IsValid(Subsystem))
	{
		for (UInputMappingContext* CurrentContext : ShipIMCs)
		{
			if (bReceivingShipInput)
			{
				Subsystem->AddMappingContext(CurrentContext, 0);
			}
			else
			{
				Subsystem->RemoveMappingContext(CurrentContext);
			}
		}
	}
}