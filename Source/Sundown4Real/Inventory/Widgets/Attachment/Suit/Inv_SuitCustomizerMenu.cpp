// Fill out your copyright notice in the Description page of Project Settings.


#include "Inv_SuitCustomizerMenu.h"

#include "Blueprint/WidgetTree.h"
#include "Inventory/InventoryManagement/Components/PlayerInventoryComponent/Inv_PlayerInventoryComponent.h"
#include "Inventory/Items/InventoryItem/Inv_InventoryItem.h"
#include "Inventory/Widgets/Attachment/EquippedGridSlot/Inv_EquippedGridSlot.h"
#include "Inventory/Widgets/Attachment/EquippedSlottedItem/Inv_EquippedSlottedItem.h"
#include "Inventory/Widgets/Inventory/HoverItem/Inv_DragDropHoverItem.h"
#include "Inventory/Widgets/Inventory/SlottedItems/Inv_SlottedItem.h"
#include "Inventory/Widgets/ItemDescription/DescriptionInput/Inv_DescriptionInput.h"

void UInv_SuitCustomizerMenu::NativeOnInitialized()
{
	Super::NativeOnInitialized();
	
	WidgetTree->ForEachWidget([this](UWidget* Widget)
	{
		UInv_EquippedGridSlot* SuitGridSlot = Cast<UInv_EquippedGridSlot>(Widget);
		if (IsValid(SuitGridSlot))
		{
			SuitGridSlots.Add(SuitGridSlot);
			SuitGridSlot->EquippedGridSlotDragDropped.AddDynamic(this, &ThisClass::SuitGridSlotDragDropped);
		}
	});
}

void UInv_SuitCustomizerMenu::AddEquippedSlottedItem(UInv_EquippedGridSlot* EquippedGridSlot, const FGameplayTag& AttachmentTypeTag, UInv_InventoryItem* Item)
{
	// Create an Equipped Slotted item and add it to the Equipped Grid Slot (call EquippedGridSlot->OnItemEquipped())
	UInv_EquippedSlottedItem* EquippedSlottedItem = EquippedGridSlot->CreateEquipmentSlottedItem(
		Item,
		AttachmentTypeTag,
		TileSize
	);
	
	EquippedGridSlot->SetEquippedSlottedItem(EquippedSlottedItem);
	EquippedGridSlot->HighlightSlot();
	
	EquippedSlottedItem->SetSlottedItemSource(EInv_SlottedItemSource::SuitCustomizer);
	EquippedSlottedItem->OnEquippedSlottedItemMouseUp.AddDynamic(this, &ThisClass::OnEquipmentItemMouseUp);
	EquippedSlottedItem->OnSlottedItemHovered.AddDynamic(this, &ThisClass::OnEquipmentSlottedItemHovered);
	EquippedSlottedItem->OnSlottedItemUnHovered.AddDynamic(this, &ThisClass::OnSlottedItemUnhovered);

}

void UInv_SuitCustomizerMenu::SuitGridSlotDragDropped(UInv_EquippedGridSlot* EquippedGridSlot, const UDragDropOperation* InOperation, const FGameplayTag& AttachmentTypeTag)
{
	// Check if the InOperation is DragDropHoverItem
	const UInv_DragDropHoverItem* DragDropHoverItem = Cast<UInv_DragDropHoverItem>(InOperation);
	if (!IsValid(DragDropHoverItem)) return;
	UInv_SlottedItem* DroppedItem = DragDropHoverItem->WidgetReference;
	
	// Check to see if we can equip the hover item
	if (!CanEquipHoverItem(EquippedGridSlot, DroppedItem, AttachmentTypeTag)) return;
	
	UInv_InventoryItem* Item = DroppedItem->GetInventoryItem();
	
	// Find origin of equipment
	EInv_SlottedItemSource SlottedItemSource = DroppedItem->GetSlottedItemSource();
	switch (SlottedItemSource) {
	case EInv_SlottedItemSource::Hotbar:
		break;
	case EInv_SlottedItemSource::Inventory:
		{
			// This is a new equipment, add it to the list
            EquippedItems.Add(Item);
            // Remove item from our inventory
            InventoryComponent->RemoveItemFromEntry(Item);
            InventoryComponent->RefreshInventory();
            break;
		}
	case EInv_SlottedItemSource::SuitCustomizer:
		{
			UInv_EquippedGridSlot* OldEquippedGridSlot = FindSlotWithEquippedItem(Item);
	        
	        // Remove the equipped slotted item from the equipped grid slot 
	        RemoveEquippedSlottedItem(OldEquippedGridSlot->GetEquippedSlottedItem());
	        
	        // Clear the Equipped Grid Slot of this item (set its inventory item to nullptr)
	        ClearSlotOfItem(OldEquippedGridSlot);
	        break;
		}
	case EInv_SlottedItemSource::ToolCustomizer:
		break;
	case EInv_SlottedItemSource::Default:
		break;
	}
	
	AddEquippedSlottedItem(EquippedGridSlot, AttachmentTypeTag, Item);
}

bool UInv_SuitCustomizerMenu::CanEquipHoverItem(UInv_EquippedGridSlot* EquippedGridSlot, UInv_SlottedItem* SlottedItem, const FGameplayTag& AttachmentTypeTag) const
{
	if (!IsValid(EquippedGridSlot) || IsValid(EquippedGridSlot->GetEquippedSlottedItem())) return false;
	
	UInv_InventoryItem* HeldItem = SlottedItem->GetInventoryItem();
	
	return IsValid(HeldItem) && HeldItem->GetItemManifest().GetItemType().MatchesTag(AttachmentTypeTag);
}


UInv_EquippedGridSlot* UInv_SuitCustomizerMenu::FindSlotWithEquippedItem(UInv_InventoryItem* EquippedItem) const
{
	auto* FoundEquippedGridSlot = SuitGridSlots.FindByPredicate([EquippedItem](const UInv_EquippedGridSlot* GridSlot)
	{
	return GridSlot->GetInventoryItem() == EquippedItem;
	});
	return FoundEquippedGridSlot ? *FoundEquippedGridSlot : nullptr;
}

void UInv_SuitCustomizerMenu::ClearSlotOfItem(UInv_EquippedGridSlot* EquippedGridSlot)
{
	if (IsValid(EquippedGridSlot))
	{
		EquippedGridSlot->SetEquippedSlottedItem(nullptr);
		EquippedGridSlot->SetAvailable(true);
		EquippedGridSlot->UnHighlightSlot();
	}
}

void UInv_SuitCustomizerMenu::RemoveEquippedSlottedItem(UInv_EquippedSlottedItem* EquippedSlottedItem)
{
	if (!IsValid(EquippedSlottedItem)) return;
	
	if (EquippedSlottedItem->OnEquippedSlottedItemMouseUp.IsAlreadyBound(this, &ThisClass::OnEquipmentItemMouseUp))
	{
		EquippedSlottedItem->OnEquippedSlottedItemMouseUp.RemoveDynamic(this, &ThisClass::OnEquipmentItemMouseUp);
	}
	if (EquippedSlottedItem->OnSlottedItemHovered.IsAlreadyBound(this, &ThisClass::OnEquipmentSlottedItemHovered))
	{
		EquippedSlottedItem->OnSlottedItemHovered.RemoveDynamic(this, &ThisClass::OnEquipmentSlottedItemHovered);
	}
	if (EquippedSlottedItem->OnSlottedItemUnHovered.IsAlreadyBound(this, &ThisClass::OnSlottedItemUnhovered))
	{
		EquippedSlottedItem->OnSlottedItemUnHovered.RemoveDynamic(this, &ThisClass::OnSlottedItemUnhovered);
	}
	
	EquippedSlottedItem->RemoveFromParent();
}

UInv_EquippedGridSlot* UInv_SuitCustomizerMenu::FindMatchingEquipmentSlot(FGameplayTag Tag)
{
	for (const auto& SuitGridSlot : SuitGridSlots)
	{
		if (!SuitGridSlot->IsAvailable()) continue;
		if (Tag.MatchesTag(SuitGridSlot->GetAttachmentTypeTag())) return SuitGridSlot;
	}
	return nullptr;
}

bool UInv_SuitCustomizerMenu::TryAddItem(UInv_InventoryItem* Item)
{
	FGameplayTag ItemTag = Item->GetItemManifest().GetItemType();
	UInv_EquippedGridSlot* EquippedGridSlot = FindMatchingEquipmentSlot(ItemTag);
	if (!IsValid(EquippedGridSlot)) return false;
	
	AddEquippedSlottedItem(EquippedGridSlot, EquippedGridSlot->GetAttachmentTypeTag(), Item);
	return true;
}

void UInv_SuitCustomizerMenu::OnEquipmentItemMouseUp(UInv_EquippedSlottedItem* EquippedSlottedItem, const FPointerEvent& InMouseEvent)
{
	if (InMouseEvent.GetEffectingButton() == EKeys::LeftMouseButton)
	{
		MoveEquipmentToInventory(EquippedSlottedItem, EquippedSlottedItem->GetInventoryItem());
		OnSlottedItemUnhovered();
	}
}

void UInv_SuitCustomizerMenu::MoveEquipmentToInventory(UInv_EquippedSlottedItem* EquippedSlottedItem, UInv_InventoryItem* InventoryItem)
{
	bool bAbleToAddItem = InventoryComponent->TryAddItem(InventoryItem);
	if (bAbleToAddItem)
	{
		UInv_EquippedGridSlot* EquippedGridSlot = FindSlotWithEquippedItem(InventoryItem);
		
		// Remove the equipped slotted item from the equipped grid slot 
		RemoveEquippedSlottedItem(EquippedGridSlot->GetEquippedSlottedItem());
		
		// Clear the Equipped Grid Slot of this item (set its inventory item to nullptr)
		ClearSlotOfItem(EquippedGridSlot);
		
		// Remove from list
		EquippedItems.Remove(InventoryItem);
	}
}

void UInv_SuitCustomizerMenu::OnEquipmentSlottedItemHovered(UInv_InventoryItem* Item)
{
	InventoryComponent->OnSlottedItemHovered(Item);
	InventoryComponent->GetItemDescription()->AddInputWidget(EInv_InputType::Unequip);
}

void UInv_SuitCustomizerMenu::OnSlottedItemUnhovered()
{
	InventoryComponent->OnSlottedItemUnhovered();
}