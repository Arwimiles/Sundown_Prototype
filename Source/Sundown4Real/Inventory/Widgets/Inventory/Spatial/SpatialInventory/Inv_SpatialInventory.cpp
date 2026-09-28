// Fill out your copyright notice in the Description page of Project Settings.


#include "Inv_SpatialInventory.h"

#include "TimerManager.h"
#include "Components/CanvasPanelSlot.h"
#include "Inventory/Widgets/Inventory/Spatial/InventoryGrid/Inv_InventoryGrid.h"
#include "Blueprint/WidgetTree.h"

void UInv_SpatialInventory::NativeOnInitialized()
{
	Super::NativeOnInitialized();
	
}

UCanvasPanel* UInv_SpatialInventory::GetInventoryGridCanvas()
{
	return CanvasPanel;
}

void UInv_SpatialInventory::AddWidgetToInventoryGrid(UWidget* Widget)
{
	InventoryGrid->GetCanvasPanel()->AddChild(Widget);
}


