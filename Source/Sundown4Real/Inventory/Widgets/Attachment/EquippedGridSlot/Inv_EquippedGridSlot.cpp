// Fill out your copyright notice in the Description page of Project Settings.


#include "Inv_EquippedGridSlot.h"

#include "Blueprint/WidgetLayoutLibrary.h"
#include "Components/Image.h"
#include "Components/Overlay.h"
#include "Inventory/Items/InventoryItem/Inv_InventoryItem.h"
#include "Inventory/Items/Fragments/FragmentTags/Inv_FragmentTags.h"
#include "Inventory/Items/Fragments/ItemFragment/Inv_ItemFragment.h"
#include "Inventory/Widgets/Attachment/EquippedSlottedItem/Inv_EquippedSlottedItem.h"
#include "Components/OverlaySlot.h"
#include "Inventory/Widgets/Inventory/HoverItem/Inv_DragDropHoverItem.h"

void UInv_EquippedGridSlot::NativeOnDragLeave(const FDragDropEvent& InDragDropEvent, UDragDropOperation* InOperation)
{
	if (!IsAvailable()) return;
	
	// Check if the InOperation is DragDropHoverItem
	const UInv_DragDropHoverItem* DragDropHoverItem = Cast<UInv_DragDropHoverItem>(InOperation);
	if (!IsValid(DragDropHoverItem)) return;
	UInv_SlottedItem* DroppedItem = DragDropHoverItem->WidgetReference;

	if (DroppedItem->GetInventoryItem()->GetItemManifest().GetItemType().MatchesTag(AttachmentTypeTag))
	{
		UnHighlightSlot();
	}
}

void UInv_EquippedGridSlot::NativeOnDragEnter(const FGeometry& InGeometry, const FDragDropEvent& InDragDropEvent,
                                              UDragDropOperation* InOperation)
{
	if (!IsAvailable()) return;

	// Check if the InOperation is DragDropHoverItem
	const UInv_DragDropHoverItem* DragDropHoverItem = Cast<UInv_DragDropHoverItem>(InOperation);
	if (!IsValid(DragDropHoverItem)) return;
	UInv_SlottedItem* DroppedItem = DragDropHoverItem->WidgetReference;
	
	if (DroppedItem->GetInventoryItem()->GetItemManifest().GetItemType().MatchesTag(AttachmentTypeTag))
	{
		HighlightSlot();
	}
}

bool UInv_EquippedGridSlot::NativeOnDrop(const FGeometry& InGeometry, const FDragDropEvent& InDragDropEvent, UDragDropOperation* InOperation)
{
	EquippedGridSlotDragDropped.Broadcast(this, InOperation, AttachmentTypeTag);
	return true;
}

UInv_EquippedSlottedItem* UInv_EquippedGridSlot::CreateEquipmentSlottedItem(UInv_InventoryItem* Item, const FGameplayTag& AttachmentTag, float TileSize)
{
	// Check the Attachment Type Tag
	if (!AttachmentTag.MatchesTagExact(AttachmentTypeTag)) return nullptr;
	
	// Get Grid Dimensions
	const FInv_GridFragment* GridFragment = GetFragment<FInv_GridFragment>(Item, FragmentTags::GridFragment);
	if (!GridFragment) return nullptr;
	const FIntPoint GridDimensions = GridFragment->GetGridSize();
	
	// Calculate the Draw Size for the Equipped Slotted Item
	const float IconTileWidth = TileSize - GridFragment->GetGridPadding() * 2;
	const FVector2D DrawSize = GridDimensions * IconTileWidth;
	
	// Create the Equipped Slotted Item Widget
	EquippedSlottedItem = CreateWidget<UInv_EquippedSlottedItem>(GetOwningPlayer(), EquippedSlottedItemClass);
	
	// Set is not available
	SetAvailable(false);
	
	// Set the Slotted Item's Equipment Type Tag
	EquippedSlottedItem->SetAttachmentTypeTag(AttachmentTag);
	
	EquippedSlottedItem->SetInventoryItem(Item);
	
	// Set the image brush on the equipped slotted item
	const FInv_ImageFragment* ImageFragment = GetFragment<FInv_ImageFragment>(Item, FragmentTags::IconFragment);
	if (!ImageFragment) return nullptr;
	
	FSlateBrush Brush;
	Brush.SetResourceObject(ImageFragment->GetIcon());
	Brush.DrawAs = ESlateBrushDrawType::Image;
	Brush.ImageSize = DrawSize;
	
	EquippedSlottedItem->SetImageBrush(Brush);
	
	// Add the slotted item as a child to this widget's overlay
	Overlay_Root->AddChildToOverlay(EquippedSlottedItem);
	FGeometry OverlayGeometry = Overlay_Root->GetCachedGeometry();
	auto OverlaySize = OverlayGeometry.Size;
	
	const float LeftPadding = OverlaySize.X / 2.f - DrawSize.X / 2.f;
	const float TopPadding = OverlaySize.Y / 2.f - DrawSize.Y / 2.f;

	UOverlaySlot* OverlaySlot = UWidgetLayoutLibrary::SlotAsOverlaySlot(EquippedSlottedItem);
	OverlaySlot->SetPadding(FMargin(LeftPadding, TopPadding));
	OverlaySlot->SetHorizontalAlignment(HAlign_Center);
	OverlaySlot->SetVerticalAlignment(VAlign_Center);
	
	// Return the equipped slotted item widget 
	return EquippedSlottedItem;
}

UInv_EquippedSlottedItem* UInv_EquippedGridSlot::GetEquippedSlottedItem()
{
	return EquippedSlottedItem;
}

UInv_InventoryItem* UInv_EquippedGridSlot::GetInventoryItem() const
{
	if (!IsValid(EquippedSlottedItem)) return nullptr;
	return EquippedSlottedItem->GetInventoryItem();
}

void UInv_EquippedGridSlot::HighlightSlot()
{
	Image_GridSlot->SetBrush(Brush_Occupied);
}

void UInv_EquippedGridSlot::UnHighlightSlot()
{
	Image_GridSlot->SetBrush(Brush_Unoccupied);
}
