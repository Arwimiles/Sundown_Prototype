// Fill out your copyright notice in the Description page of Project Settings.


#include "Inv_SlottedItem.h"

#include "Blueprint/WidgetBlueprintLibrary.h"
#include "Inventory/Items/InventoryItem/Inv_InventoryItem.h"
#include "Components/Image.h"
#include "Inventory/Widgets/Inventory/HoverItem/Inv_DragDropHoverItem.h"

FReply UInv_SlottedItem::NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
	if (UWidgetBlueprintLibrary::DetectDragIfPressed(InMouseEvent, this, EKeys::LeftMouseButton) == true)
	{
		ReplyResult = UWidgetBlueprintLibrary::DetectDragIfPressed(InMouseEvent, this, EKeys::LeftMouseButton);
		return ReplyResult.NativeReply;
	}
	return FReply::Handled();
}

FReply UInv_SlottedItem::NativeOnMouseButtonUp(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
	OnSlottedItemMouseUp.Broadcast(GridIndex, InMouseEvent);
	return FReply::Handled();
}

void UInv_SlottedItem::NativeOnMouseEnter(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
	if (!InventoryItem.IsValid()) return;
	OnSlottedItemHovered.Broadcast(InventoryItem.Get());
}

void UInv_SlottedItem::NativeOnMouseLeave(const FPointerEvent& InMouseEvent)
{
	OnSlottedItemUnHovered.Broadcast();
}

void UInv_SlottedItem::SetInventoryItem(UInv_InventoryItem* Item)
{
	if (!IsValid(Item)) return;
	InventoryItem = Item;
}

void UInv_SlottedItem::SetImageBrush(const FSlateBrush& Brush) const
{
	Image_Icon->SetBrush(Brush);
}

void UInv_SlottedItem::NativeOnDragDetected(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent,
	UDragDropOperation*& OutOperation)
{
	Super::NativeOnDragDetected(InGeometry, InMouseEvent, OutOperation);
	
	UInv_DragDropHoverItem* DragDropHoverItem = NewObject<UInv_DragDropHoverItem>();
	// this->SetVisibility(ESlateVisibility::HitTestInvisible);
	
	DragDropHoverItem->WidgetReference = this;
	DragDropHoverItem->DragOffset = InGeometry.AbsoluteToLocal(InMouseEvent.GetScreenSpacePosition());
	
	DragDropHoverItem->DefaultDragVisual = this;
	DragDropHoverItem->Pivot = EDragPivot::MouseDown;
	
	OutOperation = DragDropHoverItem;
	
}

void UInv_SlottedItem::NativeOnDragLeave(const FDragDropEvent& InDragDropEvent, UDragDropOperation* InOperation)
{
	Super::NativeOnDragLeave(InDragDropEvent, InOperation);
	UWidgetBlueprintLibrary::EndDragDrop(ReplyResult);
}

bool UInv_SlottedItem::NativeOnDrop(const FGeometry& InGeometry, const FDragDropEvent& InDragDropEvent,
	UDragDropOperation* InOperation)
{
	OnSlottedItemDragDropped.Broadcast(InOperation, this);
	return true;
}
