// Fill out your copyright notice in the Description page of Project Settings.


#include "Inv_HotbarSlot.h"

#include "Blueprint/WidgetLayoutLibrary.h"
#include "Components/Image.h"
#include "Components/Overlay.h"
#include "Components/OverlaySlot.h"
#include "Inventory/Items/InventoryItem/Inv_InventoryItem.h"
#include "Inventory/Items/Fragments/FragmentTags/Inv_FragmentTags.h"
#include "Inventory/Items/Fragments/ItemFragment/Inv_ItemFragment.h"
#include "Inventory/Widgets/Hotbar/HotbarSlottedItem/Inv_HotbarSlottedItem.h"

UInv_InventoryItem* UInv_HotbarSlot::GetInventoryItem() const
{
	if (!IsValid(HotbarSlottedItem)) return nullptr;
	return HotbarSlottedItem->GetInventoryItem();
}

UInv_HotbarSlottedItem* UInv_HotbarSlot::CreateHotbarSlottedItem(UInv_InventoryItem* Item, int32 Index)
{
	// Create the Equipped Slotted Item Widget
	HotbarSlottedItem = CreateWidget<UInv_HotbarSlottedItem>(GetOwningPlayer(), HotbarSlottedItemClass);
	HotbarSlottedItem->SetSlottedItemSource(EInv_SlottedItemSource::Hotbar);
	
	// Set is not available
	SetAvailable(false);
	
	HotbarSlottedItem->SetInventoryItem(Item);
	HotbarSlottedItem->SetHotbarIndex(Index);
	
	// Set the image brush on the equipped slotted item
	const FInv_ImageFragment* ImageFragment = GetFragment<FInv_ImageFragment>(Item, FragmentTags::IconFragment);
	if (!ImageFragment) return nullptr;

	Overlay_Root->AddChildToOverlay(HotbarSlottedItem);
	FGeometry OverlayGeometry = Overlay_Root->GetCachedGeometry();
	FSlateBrush Brush;
	Brush.SetResourceObject(ImageFragment->GetIcon());
	Brush.DrawAs = ESlateBrushDrawType::Image;
	Brush.ImageSize = OverlayGeometry.Size;

	HotbarSlottedItem->SetImageBrush(Brush);
	
	// Return the equipped slotted item widget 
	return HotbarSlottedItem;
}

UInv_HotbarSlottedItem* UInv_HotbarSlot::GetHotbarSlottedItem()
{
	return HotbarSlottedItem;
}

bool UInv_HotbarSlot::NativeOnDrop(const FGeometry& InGeometry, const FDragDropEvent& InDragDropEvent, UDragDropOperation* InOperation)
{
	HotbarSlotDragDropped.Broadcast(HotbarIndex, InOperation);
	return true;	
}

void UInv_HotbarSlot::HighlightSlot() const
{
	Image_Selected->SetVisibility(ESlateVisibility::Visible);
}

void UInv_HotbarSlot::UnHighlightSlot() const
{
	Image_Selected->SetVisibility(ESlateVisibility::Collapsed);
}