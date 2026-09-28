// Fill out your copyright notice in the Description page of Project Settings.


#include "Inventory/Widgets/Inventory/Spatial/InventoryGrid/Inv_InventoryGrid.h"

bool UInv_InventoryGrid::NativeOnDrop(const FGeometry& InGeometry, const FDragDropEvent& InDragDropEvent,
	UDragDropOperation* InOperation)
{
	OnInventoryGridDragRelease.Broadcast(InOperation);
	return true;
}
