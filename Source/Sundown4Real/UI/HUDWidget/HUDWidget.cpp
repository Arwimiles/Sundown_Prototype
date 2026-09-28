// Fill out your copyright notice in the Description page of Project Settings.


#include "HUDWidget.h"

#include "Inventory/InventoryManagement/Components/PlayerInventoryComponent/Inv_PlayerInventoryComponent.h"
#include "Inventory/InventoryManagement/Utils/Inv_InventoryStatics.h"
#include "UI/InfoMessage/InfoMessage.h"

void UHUDWidget::NativeOnInitialized()
{
	Super::NativeOnInitialized();
	
	UInv_PlayerInventoryComponent* InventoryComponent = UInv_InventoryStatics::GetPlayerInventoryComponent(GetOwningPlayer());
	if (IsValid(InventoryComponent))
	{
		InventoryComponent->NoRoomInInventory.AddDynamic(this, &UHUDWidget::OnNoRoom);
	}
}

void UHUDWidget::ShowCrosshair()
{
	if (!IsValid(Crosshair)) return;
	Crosshair->SetVisibility(ESlateVisibility::Visible); 
}

void UHUDWidget::HideCrosshair()
{
	if (!IsValid(Crosshair)) return;
	Crosshair->SetVisibility(ESlateVisibility::Collapsed); 
}

void UHUDWidget::OnNoRoom()
{
	if (!IsValid(InfoMessage)) return;
	InfoMessage->SetMessage(FText::FromString("No Room In Inventory."));
}
