// Fill out your copyright notice in the Description page of Project Settings.


#include "Inv_ToolCustomizerMenu.h"

#include "Components/CanvasPanel.h"
#include "Components/HorizontalBox.h"
#include "Inventory/InventoryManagement/Components/PlayerInventoryComponent/Inv_PlayerInventoryComponent.h"
#include "Inventory/Items/InventoryItem/Inv_InventoryItem.h"
#include "Inventory/Items/Fragments/ItemFragment/Inv_ItemFragment.h"
#include "Inventory/Widgets/Attachment/EquippedGridSlot/Inv_EquippedGridSlot.h"
#include "Inventory/Widgets/Attachment/EquippedSlottedItem/Inv_EquippedSlottedItem.h"
#include "Inventory/Widgets/Inventory/HoverItem/Inv_DragDropHoverItem.h"
#include "Inventory/Widgets/Inventory/SlottedItems/Inv_SlottedItem.h"
#include "Inventory/Widgets/ItemDescription/DescriptionInput/Inv_DescriptionInput.h"
#include "Inventory/Widgets/ItemDescription/InventoryItemDescription/Inv_InventoryItemDescription.h"

void UInv_ToolCustomizerMenu::NativeConstruct()
{
	Super::NativeConstruct();

	if (!IsValid(EquippedGridSlot_Tool)) return;
	EquippedGridSlot_Tool->EquippedGridSlotDragDropped.AddDynamic(this, &ThisClass::OnToolDragDropped);
}

void UInv_ToolCustomizerMenu::RemoveItem(UInv_InventoryItem* Item)
{
	// Determine if the item is the tool we are customizing or one of its attachments
	if (ToolItem == Item)
	{
		EquippedGridSlot_Tool->GetEquippedSlottedItem()->RemoveFromParent();
		EquippedGridSlot_Tool->SetEquippedSlottedItem(nullptr);
		EquippedGridSlot_Tool->SetAvailable(true);
		EquippedGridSlot_Tool->UnHighlightSlot();
		ToolItem = nullptr;
		ClearAttachmentSlots();
	}
	else
	{
		for (auto AttachmentSlot : AttachmentSlots)
		{
			if (AttachmentSlot->GetInventoryItem() == Item)
			{
				AttachmentSlot->GetEquippedSlottedItem()->RemoveFromParent();
				AttachmentSlot->SetEquippedSlottedItem(nullptr);
				AttachmentSlot->SetAvailable(true);
				AttachmentSlot->UnHighlightSlot();
				
				FInv_ToolFragment* ToolFragment = ToolItem->GetItemManifestMutable().GetFragmentOfTypeMutable<FInv_ToolFragment>();
				if (ToolFragment == nullptr) return;
				ToolFragment->RemoveAttachment(Item);
				
				return;
			}
		}
	}
}

void UInv_ToolCustomizerMenu::AddTool(UInv_EquippedGridSlot* EquippedGridSlot, const FGameplayTag& EquipmentTypeTag, UInv_InventoryItem* Item)
{
	EquippedGridSlot->HighlightSlot();
	
	// Assign this item to a TObjectPtr to keep it from being garbage collected
	ToolItem = Item;
	
	// Create an Equipped Slotted item and add it to the Equipped Grid Slot (call EquippedGridSlot->OnItemEquipped())
	UInv_EquippedSlottedItem* EquippedSlottedItem = EquippedGridSlot->CreateEquipmentSlottedItem(
		Item,
		EquipmentTypeTag,
		52
	);
	
	EquippedSlottedItem->SetSlottedItemSource(EInv_SlottedItemSource::ToolCustomizer);
	EquippedGridSlot->SetEquippedSlottedItem(EquippedSlottedItem);
	
	EquippedSlottedItem->OnEquippedSlottedItemMouseUp.AddDynamic(this, &ThisClass::OnToolItemMouseUp);
	EquippedSlottedItem->OnSlottedItemHovered.AddDynamic(this, &ThisClass::OnSlottedItemHovered);
	EquippedSlottedItem->OnSlottedItemUnHovered.AddDynamic(this, &ThisClass::OnSlottedItemUnHovered);
	
	
	RefreshToolCustomizeMenu(Item);
}

void UInv_ToolCustomizerMenu::OnToolDragDropped(UInv_EquippedGridSlot* EquippedGridSlot, const UDragDropOperation* InOperation, const FGameplayTag& EquipmentTypeTag)
{
	if (EquippedGridSlot->IsAvailable() == false) return;

	const UInv_DragDropHoverItem* DragDropHoverItem = Cast<UInv_DragDropHoverItem>(InOperation);
	if (!IsValid(DragDropHoverItem)) return;
	UInv_InventoryItem* Item = DragDropHoverItem->WidgetReference->GetInventoryItem();
	if (!IsValid(Item)) return;
	if (!Item->GetItemManifest().GetItemType().MatchesTag(EquipmentTypeTag)) return;
	
	
	// Remove item from inventory
	InventoryComponent->RemoveItemFromEntry(Item);
	InventoryComponent->RefreshInventory();
	
	AddTool(EquippedGridSlot, EquipmentTypeTag, Item);
}

void UInv_ToolCustomizerMenu::OnAttachmentDragDropped(UInv_EquippedGridSlot* GridSlot, const UDragDropOperation* InOperation, const FGameplayTag& EquipmentTypeTag)
{
	if (GridSlot->IsAvailable() == false) return;

	const UInv_DragDropHoverItem* DragDropHoverItem = Cast<UInv_DragDropHoverItem>(InOperation);
	if (!IsValid(DragDropHoverItem)) return;
	UInv_InventoryItem* Item = DragDropHoverItem->WidgetReference->GetInventoryItem();
	if (!IsValid(Item)) return;
	if (!Item->GetItemManifest().GetItemType().MatchesTag(EquipmentTypeTag)) return;
	
	// Determine source
	if (DragDropHoverItem->WidgetReference->GetSlottedItemSource() == EInv_SlottedItemSource::Inventory)
	{
	    // Remove item from inventory
	    InventoryComponent->RemoveItemFromEntry(Item);
	    InventoryComponent->RefreshInventory();
	}
	else if (DragDropHoverItem->WidgetReference->GetSlottedItemSource() == EInv_SlottedItemSource::ToolCustomizer)
	{
		RemoveItem(Item);
	}
	
	AddAttachment(EquipmentTypeTag, Item, GridSlot);
	
}

void UInv_ToolCustomizerMenu::ClearAttachmentSlots()
{
	for (auto& AttachmentSlot : AttachmentSlots)
	{
		AttachmentSlot->RemoveFromParent();
	}
	AttachmentSlots.Empty();
}

void UInv_ToolCustomizerMenu::AddAttachmentWidget(FGameplayTag AttachmentTag, UInv_InventoryItem* Attachment, UInv_EquippedGridSlot* AttachmentGridSlot)
{
	AttachmentGridSlot->HighlightSlot();

	UInv_EquippedSlottedItem* EquippedSlottedItem = AttachmentGridSlot->CreateEquipmentSlottedItem(
		Attachment,
		AttachmentTag,
		52
	);
	EquippedSlottedItem->SetSlottedItemSource(EInv_SlottedItemSource::ToolCustomizer);
	EquippedSlottedItem->OnEquippedSlottedItemMouseUp.AddDynamic(this, &ThisClass::OnAttachmentItemMouseUp);
	EquippedSlottedItem->OnSlottedItemHovered.AddDynamic(this, &ThisClass::OnSlottedItemHovered);
	EquippedSlottedItem->OnSlottedItemUnHovered.AddDynamic(this, &ThisClass::OnSlottedItemUnHovered);
	AttachmentGridSlot->SetEquippedSlottedItem(EquippedSlottedItem);
}

void UInv_ToolCustomizerMenu::AddAttachment(FGameplayTag AttachmentTag, UInv_InventoryItem* Attachment, UInv_EquippedGridSlot* AttachmentGridSlot)
{
	FInv_ToolFragment* ToolFragment = ToolItem->GetItemManifestMutable().GetFragmentOfTypeMutable<FInv_ToolFragment>();
	if (ToolFragment == nullptr) return;
	ToolFragment->AddAttachment(Attachment);
	
	AddAttachmentWidget(AttachmentTag, Attachment, AttachmentGridSlot);
}

void UInv_ToolCustomizerMenu::RefreshToolCustomizeMenu(const UInv_InventoryItem* Tool)
{
	ClearAttachmentSlots();
	
	const FInv_ToolFragment* ToolFragment = Tool->GetItemManifest().GetFragmentOfType<FInv_ToolFragment>();
	int8 AmountOfAttachmentSlots = ToolFragment->GetNumAttachmentSlots();
	FGameplayTag AttachmentTag = ToolFragment->GetAttachmentTypeTag();
	TArray<UInv_InventoryItem*> Attachments = ToolFragment->GetAttachments();
	
	for (int i = 0; i < AmountOfAttachmentSlots; i++)
	{
		UInv_EquippedGridSlot* EquippedGridSlot = CreateWidget<UInv_EquippedGridSlot>(GetOwningPlayer(), EquippedGridSlotClass);
		EquippedGridSlot->SetAttachmentTypeTag(AttachmentTag);
		EquippedGridSlot->EquippedGridSlotDragDropped.AddDynamic(this, &ThisClass::OnAttachmentDragDropped);

		HorizontalBox_Attachments->AddChild(EquippedGridSlot);
		AttachmentSlots.Add(EquippedGridSlot);
	}
	
	for (int j = 0; j < Attachments.Num(); j++)
	{
		UInv_InventoryItem* Attachment = Attachments[j];
		if (!IsValid(Attachment)) continue;
		
		// Create an Equipped Slotted item and add it to the Equipped Grid Slot (call EquippedGridSlot->OnItemEquipped())
		UInv_EquippedGridSlot* AttachmentGridSlot = AttachmentSlots[j -1];
		if (!IsValid(AttachmentGridSlot)) continue;
		
		AddAttachmentWidget(AttachmentTag, Attachment, AttachmentGridSlot);
	}
}

void UInv_ToolCustomizerMenu::OnToolItemMouseUp(UInv_EquippedSlottedItem* SlottedItem, const FPointerEvent& InMouseEvent)
{
	if (InMouseEvent.GetEffectingButton() == EKeys::LeftMouseButton)
	{
		bool bAbleToAddItem = InventoryComponent->TryAddItem(ToolItem);
		if (bAbleToAddItem)
		{
			OnSlottedItemUnHovered();
			RemoveItem(ToolItem);
		}
	}
}

void UInv_ToolCustomizerMenu::OnAttachmentItemMouseUp(UInv_EquippedSlottedItem* SlottedItem, const FPointerEvent& InMouseEvent)
{
	if (InMouseEvent.GetEffectingButton() == EKeys::LeftMouseButton)
	{
		UInv_InventoryItem* Item = SlottedItem->GetInventoryItem();
		if (!IsValid(Item)) return;
		bool bAbleToAddItem = InventoryComponent->TryAddItem(Item);
		if (bAbleToAddItem)
		{
			OnSlottedItemUnHovered();
			RemoveItem(Item);
		}
	}
}

void UInv_ToolCustomizerMenu::OnSlottedItemHovered(UInv_InventoryItem* InventoryItem)
{
	InventoryComponent->OnSlottedItemHovered(InventoryItem);
	InventoryComponent->GetItemDescription()->AddInputWidget(EInv_InputType::Equip);
}

void UInv_ToolCustomizerMenu::OnSlottedItemUnHovered()
{
	InventoryComponent->OnSlottedItemUnhovered();
}

bool UInv_ToolCustomizerMenu::TryAddItem(UInv_InventoryItem* Item)
{
	if (EquippedGridSlot_Tool->IsAvailable())
	{
		if (Item->GetItemManifest().GetItemType().MatchesTag(EquippedGridSlot_Tool->GetAttachmentTypeTag()))
		{
			AddTool(EquippedGridSlot_Tool, EquippedGridSlot_Tool->GetAttachmentTypeTag(), Item);
			return true;
		}
	}
	for (auto& AttachmentSlot : AttachmentSlots)
	{
		if (AttachmentSlot->IsAvailable())
		{
			if (Item->GetItemManifest().GetItemType().MatchesTag(AttachmentSlot->GetAttachmentTypeTag()))
			{
				AddAttachment(AttachmentSlot->GetAttachmentTypeTag(), Item, AttachmentSlot);
				return true;
			}
		}
	}
	return false;
}
