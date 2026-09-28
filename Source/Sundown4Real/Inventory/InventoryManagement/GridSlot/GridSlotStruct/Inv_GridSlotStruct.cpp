// Fill out your copyright notice in the Description page of Project Settings.


#include "Inv_GridSlotStruct.h"
#include "Inventory/Items/InventoryItem/Inv_InventoryItem.h"
#include "Inventory/Widgets/Inventory/GridSlots/Inv_GridSlotWidget.h"

void UInv_GridSlotStruct::SetInventoryItem(UInv_InventoryItem* Item)
{
	InventoryItem = Item;
}

void UInv_GridSlotStruct::SetGridSlotWidget(UInv_GridSlotWidget* Widget)
{
	GridSlotWidget = Widget;
}

void UInv_GridSlotStruct::OnItemPopUpDestruct(UUserWidget* Menu)
{
	ItemPopUp.Reset();
}
