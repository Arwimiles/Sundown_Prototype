// Fill out your copyright notice in the Description page of Project Settings.


#include "Inventory/InventoryManagement/Components/PlayerInventoryComponent/Inv_PlayerInventoryComponent.h"

#include "Blueprint/UserWidget.h"
#include "Building/Widgets/DockingBuildingMenu/SkyportCreatorMenu.h"
#include "Building/Widgets/ToolBuilderMenu/ToolBuilderMenu.h"
#include "Components/Image.h"
#include "Interaction/Component/InteractorComponent.h"
#include "Inventory/InventoryManagement/Utils/Inv_InventoryStatics.h"
#include "Inventory/Items/InventoryItem/Inv_InventoryItem.h"
#include "Inventory/Items/DataAssets/ItemDataAsset/Inv_ItemDataAsset.h"
#include "Inventory/Items/Fragments/ItemFragment/Inv_ItemFragment.h"
#include "Inventory/InventoryManagement/GridSlot/GridSlotStruct/Inv_GridSlotStruct.h"
#include "Inventory/Widgets/Inventory/Spatial/SpatialInventory/Inv_SpatialInventory.h"
#include "GameFramework/Pawn.h"
#include "Kismet/GameplayStatics.h"
#include "Net/UnrealNetwork.h"
#include "Player/PlayerController/SunsuitController.h"
#include "Inventory/Widgets/Attachment/EquippedSlottedItem/Inv_EquippedSlottedItem.h"
#include "Inventory/Widgets/Attachment/Suit/Inv_SuitCustomizerMenu.h"
#include "Inventory/Widgets/Attachment/Tools/Inv_ToolCustomizerMenu.h"
#include "Inventory/Crafting/Widgets/CraftingList/Inv_CraftingMenu.h"
#include "Inventory/Widgets/Hotbar/HotbarMenu/Inv_Hotbar.h"
#include "Inventory/Widgets/Hotbar/HotbarSlot/Inv_HotbarSlot.h"
#include "Inventory/Widgets/Hotbar/HotbarSlottedItem/Inv_HotbarSlottedItem.h"
#include "Inventory/Widgets/Inventory/HoverItem/Inv_DragDropHoverItem.h"
#include "Inventory/Widgets/Inventory/SlottedItems/Inv_SlottedItem.h"
#include "Inventory/Widgets/Inventory/Spatial/InventoryGrid/Inv_InventoryGrid.h"
#include "Inventory/Widgets/Inventory/Spatial/PlayerSpatialInventory/Inv_PlayerMenu.h"
#include "Inventory/Widgets/ItemDescription/DescriptionInput/Inv_DescriptionInput.h"
#include "Inventory/Widgets/ItemDescription/InventoryItemDescription/Inv_InventoryItemDescription.h"
#include "Inventory/Crafting/Structs/RecipeEntryResultStruct/RecipeEntryResultStruct.h"


// Sets default values for this component's properties
UInv_PlayerInventoryComponent::UInv_PlayerInventoryComponent() : EquipmentList(this)
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}

void UInv_PlayerInventoryComponent::GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	
	DOREPLIFETIME(ThisClass, InventoryList);
	DOREPLIFETIME(ThisClass, EquipmentList);
}

// Called when the game starts
void UInv_PlayerInventoryComponent::BeginPlay()
{
	Super::BeginPlay();
	
	ConstructCraftingMenu();
	ConstructHotbar();
}


// Called every frame
void UInv_PlayerInventoryComponent::TickComponent(float DeltaTime, ELevelTick TickType,
                                                  FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}

void UInv_PlayerInventoryComponent::OnInventoryGridDragRelease(const UDragDropOperation* InOperation)
{
	const UInv_DragDropHoverItem* DragDropHoverItem = Cast<UInv_DragDropHoverItem>(InOperation);
	if (!IsValid(DragDropHoverItem)) return;
	UInv_SlottedItem* SlottedItem = DragDropHoverItem->WidgetReference;
	
	// Make sure the slotted item comes from a different inventory so we don't add the item to the inventory it came from
	if (!InventoryHasSlottedItem(SlottedItem))
	{
		EInv_SlottedItemSource SlottedItemSource = SlottedItem->GetSlottedItemSource();
		
		if (SlottedItemSource == EInv_SlottedItemSource::Hotbar)
		{
			UInv_HotbarSlottedItem* HotbarSlottedItem = Cast<UInv_HotbarSlottedItem>(SlottedItem);
			RemoveItemFromHotbarSlot(HotbarSlottedItem);
			return;
		}
		
		UInv_InventoryItem* Item = SlottedItem->GetInventoryItem();
		bool bAbleToAddItem = TryAddItem(Item);
        
		if (bAbleToAddItem == true)
		{
			switch (SlottedItemSource) {
			case EInv_SlottedItemSource::Hotbar:
				break;
			case EInv_SlottedItemSource::Inventory:
				{
					// Must be from friend inventory
	                if (!FriendInventoryComponent.IsValid()) break;
	                FriendInventoryComponent->RemoveItemFromEntry(Item);
	                FriendInventoryComponent->RefreshInventory();
	                break;
				}
			case EInv_SlottedItemSource::SuitCustomizer:
				{
					UInv_EquippedSlottedItem* EquippedSlottedItem = Cast<UInv_EquippedSlottedItem>(SlottedItem);
	                UInv_EquippedGridSlot* EquippedGridSlot = SuitCustomizerMenu->FindSlotWithEquippedItem(EquippedSlottedItem->GetInventoryItem());
	                SuitCustomizerMenu->ClearSlotOfItem(EquippedGridSlot);
	                SuitCustomizerMenu->RemoveEquippedSlottedItem(EquippedSlottedItem);
	                break;	
				}
			case EInv_SlottedItemSource::ToolCustomizer:
				{
					ToolCustomizerMenu->RemoveItem(Item);
					break;
				}
			case EInv_SlottedItemSource::Default:
				break;
			}
		}
	}
}

void UInv_PlayerInventoryComponent::RemoveItemFromEntry(UInv_InventoryItem* Item)
{
	Super::RemoveItemFromEntry(Item);
	RemoveItemFromHotbarSlot(Item);
}

void UInv_PlayerInventoryComponent::ConstructInventory()
{
	OwningController = Cast<ASunsuitController>(GetOwner());
	if(!OwningController.IsValid()) return;
	if (!OwningController->IsLocalController()) return;
	
	Menu = CreateWidget<UInv_PlayerMenu>(OwningController.Get(), MenuClass);
	Menu->AddToViewport();
	
	UInv_PlayerMenu* PlayerMenu = Cast<UInv_PlayerMenu>(Menu);
	if (!IsValid(PlayerMenu)) return;
	
	InventoryMenu = PlayerMenu->GetInventoryGrid();
	SuitCustomizerMenu = PlayerMenu->GetSuitCustomizerMenu();
	ToolCustomizerMenu = PlayerMenu->GetToolCustomizerMenu();
	
	BindInventoryGridEvent();
	ConstructGridSlotWidgets();
	ConstructSlottedItemWidgets();
	
	OnMenuClosed();
	CloseSuitCustomizerMenu();
	CloseToolCustomizerMenu();
}

void UInv_PlayerInventoryComponent::ConstructCraftingMenu()
{
	CraftingMenu = CreateWidget<UInv_CraftingMenu>(OwningController.Get(), CraftingMenuClass);
	CraftingMenu->AddToViewport();
	CloseCraftingMenu();
}

void UInv_PlayerInventoryComponent::OnMenuOpened()
{
	UInv_PlayerMenu* PlayerMenu = Cast<UInv_PlayerMenu>(Menu);
	if (!IsValid(PlayerMenu)) return;
	
	if (!OwningController.IsValid()) return;
	OwningController->ActivateUI();
	
	UnSelectAllHotbarSlots();
	DisableInteraction();
	
	PlayerMenu->SetVisibility(ESlateVisibility::Visible);
	PlayerMenu->ShowInventory();
	bInventoryMenuOpen = true;
	
	bPlayerMenuOpen = true;
}

void UInv_PlayerInventoryComponent::OnMenuClosed()
{
	UInv_PlayerMenu* PlayerMenu = Cast<UInv_PlayerMenu>(Menu);
	if (!IsValid(PlayerMenu)) return;
	
	PlayerMenu->SetVisibility(ESlateVisibility::Collapsed);
	
	if (!OwningController.IsValid()) return;
	OwningController->DeactivateUI();
	
	if (FriendInventoryComponent.IsValid())
	{
		FriendInventoryComponent->CloseInventoryMenu();
		FriendInventoryComponent = nullptr;
	}
	
	if (IsValid(ItemDescription))
	{
		ItemDescription->RemoveFromParent();
		ItemDescription = nullptr;
	}
	
	EnableInteraction();
	
	bPlayerMenuOpen = false;
}

void UInv_PlayerInventoryComponent::OpenCraftingMenu()
{
	if (!IsValid(CraftingMenu)) return;
	if (!OwningController.IsValid()) return;
	OwningController->ActivateUI();
	
	UnSelectAllHotbarSlots();
	DisableInteraction();
	
	CraftingMenu->RefreshCraftingList();
	CraftingMenu->SetVisibility(ESlateVisibility::Visible);
	bCraftingMenuOpen = true;
}

void UInv_PlayerInventoryComponent::CloseCraftingMenu()
{
	if (!IsValid(CraftingMenu)) return;
	if (!OwningController.IsValid()) return;
	OwningController->DeactivateUI();	
	
	EnableInteraction();
	
	CraftingMenu->SetVisibility(ESlateVisibility::Collapsed);
	bCraftingMenuOpen = false;
}


UInv_InventoryItemDescription* UInv_PlayerInventoryComponent::OnSlottedItemHovered(UInv_InventoryItem* Item)
{
	const auto& Manifest = Item->GetItemManifest();
	UInv_InventoryItemDescription* DescriptionWidget = GetItemDescription();
	DescriptionWidget->SetVisibility(ESlateVisibility::HitTestInvisible);
	DescriptionWidget->ClearInputWidgets();
	Manifest.AssimilateInventoryFragments(DescriptionWidget);
	return DescriptionWidget;
}

void UInv_PlayerInventoryComponent::OnInventorySlottedItemHovered(UInv_InventoryItem* Item)
{
	ItemHoveringOver = Item;
	
	UInv_InventoryItemDescription* DescriptionWidget = OnSlottedItemHovered(Item);
	
	DescriptionWidget->AddInputWidget(EInv_InputType::Drop);

	if (FriendInventoryComponent.IsValid())
	{
		DescriptionWidget->AddInputWidget(EInv_InputType::Transfer);
	}
	else
	{
		if (Item->IsConsumable())
		{
			DescriptionWidget->AddInputWidget(EInv_InputType::Consume);
		}
		else if (Item->GetItemManifest().GetItemType().MatchesTag(ToolTypeTag))
		{
			DescriptionWidget->AddInputWidget(EInv_InputType::AssignQuickslot);
		}
		if (bToolCustomizerMenuOpen)
		{
			DescriptionWidget->AddInputWidget(EInv_InputType::Equip);
		}
		if (bSuitCustomizerMenuOpen && Item->GetItemManifest().GetItemType().MatchesTag(SuitTypeTag))
		{
			DescriptionWidget->AddInputWidget(EInv_InputType::Equip);
		}
	}
}

void UInv_PlayerInventoryComponent::OnSlottedItemUnhovered()
{
	Super::OnSlottedItemUnhovered();
	ItemHoveringOver = nullptr;
}

void UInv_PlayerInventoryComponent::OnHotbarSlottedItemHovered(UInv_InventoryItem* Item)
{
	OnSlottedItemHovered(Item);
}

void UInv_PlayerInventoryComponent::ConstructHotbar()
{
	HotbarMenu = CreateWidget<UInv_Hotbar>(OwningController.Get(), HotbarMenuClass);
	HotbarMenu->AddToViewport();
	
	for (int i = 0; i < HotbarLength; i ++)
	{
		UInv_HotbarSlot* HotbarSlot = CreateWidget<UInv_HotbarSlot>(OwningController.Get(), HotbarSlotClass);
		HotbarMenu->AddHotbarSlot(HotbarSlot);
		HotbarSlot->SetHotbarIndex(i);
		HotbarSlot->UnHighlightSlot();
		HotbarSlots.Add(HotbarSlot);
		HotbarSlot->HotbarSlotDragDropped.AddDynamic(this, &ThisClass::HotbarSlotDragDropped);
	}
}

void UInv_PlayerInventoryComponent::SpawnDroppedItem(FInv_ItemManifest ItemManifest)
{
	const APawn* OwningPawn = OwningController->GetPawn();
	FVector RotatedForward = OwningPawn->GetActorForwardVector();
	RotatedForward = RotatedForward.RotateAngleAxis(FMath::FRandRange(DropSpawnAngleMin, DropSpawnAngleMax), FVector::UpVector);
	FVector SpawnLocation = OwningPawn->GetActorLocation() + RotatedForward * FMath::FRandRange(DropSpawnDistanceMin, DropSpawnDistanceMax);
	SpawnLocation.Z -= RelativeSpawnElevation;
	const FRotator SpawnRotation = FRotator::ZeroRotator;
	
	// Use the manifest here to set any fragments on the item that change like tool energy, durability, etc

	ItemManifest.SpawnPickupActor(this, SpawnLocation, SpawnRotation, true);
}

void UInv_PlayerInventoryComponent::SpawnDroppedItem(UInv_InventoryItem* Item)
{
	FInv_ItemManifest& Manifest = Item->GetItemManifestMutable();
	SpawnDroppedItem(Manifest);
}

void UInv_PlayerInventoryComponent::SpawnDroppedItem(UInv_ItemDataAsset* ItemDataAsset)
{
	FInv_ItemManifest& Manifest = ItemDataAsset->GetItemManifest();
	SpawnDroppedItem(Manifest);
}

void UInv_PlayerInventoryComponent::Server_DropItem_Implementation(UInv_InventoryItem* Item)
{
	RemoveItemFromEntry(Item);
	SpawnDroppedItem(Item);
}

void UInv_PlayerInventoryComponent::Server_ConsumeItem_Implementation(UInv_InventoryItem* Item)
{
	RemoveItemFromEntry(Item);
	
	if (FInv_ConsumableFragment* ConsumableFragment = Item->GetItemManifestMutable().GetFragmentOfTypeMutable<FInv_ConsumableFragment>())
	{
		ConsumableFragment->OnConsume(OwningController.Get());
	}
}

void UInv_PlayerInventoryComponent::OnPopUpMenuDrop(int32 Index)
{
	UInv_InventoryItem* ClickedItem = GridSlots[Index]->GetInventoryItem().Get();
	if (!IsValid(ClickedItem)) return;
	
	Server_DropItem(ClickedItem);
	RefreshInventory();
}

void UInv_PlayerInventoryComponent::OnPopUpMenuConsume(int32 Index)
{
	UInv_InventoryItem* ClickedItem = GridSlots[Index]->GetInventoryItem().Get();
	if (!IsValid(ClickedItem)) return;

	Server_ConsumeItem(ClickedItem);
	RefreshInventory();
}

void UInv_PlayerInventoryComponent::Multicast_ToolSwitch_Implementation(UInv_InventoryItem* ItemToEquip, UInv_InventoryItem* ItemToUnequip)
{
	OnToolUnequipped.Broadcast(ItemToUnequip);
	OnToolEquipped.Broadcast(ItemToEquip);
}

void UInv_PlayerInventoryComponent::Server_EquipSlotClicked_Implementation(UInv_InventoryItem* ItemToEquip, UInv_InventoryItem* ItemToUnequip)
{
	Multicast_EquipSlotClicked(ItemToEquip, ItemToUnequip);
}

void UInv_PlayerInventoryComponent::Multicast_EquipSlotClicked_Implementation(UInv_InventoryItem* ItemToEquip, UInv_InventoryItem* ItemToUnequip)
{
	// Equipment Component will listen to these delegates
	OnItemEquipped.Broadcast(ItemToEquip);
	OnItemUnequipped.Broadcast(ItemToUnequip);
}

void UInv_PlayerInventoryComponent::BroadcastSlotClickedDelegates(UInv_InventoryItem* ItemToEquip, UInv_InventoryItem* ItemToUnequip)
{
	Server_EquipSlotClicked(ItemToEquip, ItemToUnequip);
}

void UInv_PlayerInventoryComponent::EnableInteraction() const
{
	UInteractorComponent* InteractorComponent = UInv_InventoryStatics::GetInteractorComponent(GetOwningPlayer());
	InteractorComponent->SetIsEnabled(true);
}

void UInv_PlayerInventoryComponent::DisableInteraction() const
{
	UInteractorComponent* InteractorComponent = UInv_InventoryStatics::GetInteractorComponent(GetOwningPlayer());
	InteractorComponent->SetIsEnabled(false);
}

void UInv_PlayerInventoryComponent::ToggleMenus()
{
	if (bPlayerMenuOpen)
	{
		OnMenuClosed();
		
		if (bSuitCustomizerMenuOpen)
		{
			CloseSuitCustomizerMenu();
		}
		else if (bToolCustomizerMenuOpen)
		{
			CloseToolCustomizerMenu();
		}
	}
	else if (bCraftingMenuOpen)
	{
		CloseCraftingMenu();
	}
	else if (bSkyportCreatorMenuOpen)
	{
		CloseSkyportCreatorMenu();
	}
	else
	{
		OnMenuOpened();
	}
}

void UInv_PlayerInventoryComponent::OnSlottedItemMouseUp(int32 GridIndex, const FPointerEvent& InMouseEvent)
{
	Super::OnSlottedItemMouseUp(GridIndex, InMouseEvent);
	if (IsRightClick(InMouseEvent))
    {
    	OnPopUpMenuDrop(GridIndex);
		OnSlottedItemUnhovered();
    	return;
    }
    if (IsLeftClick(InMouseEvent))
    {
    	if (!FriendInventoryComponent.IsValid() && GridSlots[GridIndex]->GetInventoryItem().Get()->IsConsumable())
    	{
    	    OnPopUpMenuConsume(GridIndex);
    		OnSlottedItemUnhovered();
            return;
    	}
    	if (bToolCustomizerMenuOpen)
    	{
    		MoveItemToToolCustomizer(GridIndex);
    		OnSlottedItemUnhovered();
            return;
    	}
    	if (bSuitCustomizerMenuOpen)
    	{
    		MoveItemToSuitCustomizer(GridIndex);
    		OnSlottedItemUnhovered();
    		return;
    	}
	}
}

void UInv_PlayerInventoryComponent::OpenSuitCustomizerMenu()
{
	if (!IsValid(SuitCustomizerMenu) || !IsValid(InventoryMenu)) return;
	
	OnMenuOpened();

	SuitCustomizerMenu->SetVisibility(ESlateVisibility::Visible);
	bSuitCustomizerMenuOpen = true;
}

void UInv_PlayerInventoryComponent::CloseSuitCustomizerMenu()
{
	if (!IsValid(SuitCustomizerMenu) || !IsValid(InventoryMenu)) return;
	SuitCustomizerMenu->SetVisibility(ESlateVisibility::Collapsed);
	bSuitCustomizerMenuOpen = false;
}

void UInv_PlayerInventoryComponent::MoveItemToToolCustomizer(int32 GridIndex)
{
	if (!IsValid(ToolCustomizerMenu)) return;

	UInv_InventoryItem* ClickedItem = GridSlots[GridIndex]->GetInventoryItem().Get();
	if (!IsValid(ClickedItem)) return;
	
	bool bAbleToTransferItem = ToolCustomizerMenu->TryAddItem(ClickedItem);
	if (bAbleToTransferItem)
	{
		RemoveItemFromEntry(ClickedItem);
		RefreshInventory();
	}
}

void UInv_PlayerInventoryComponent::MoveItemToSuitCustomizer(int32 GridIndex)
{
	if (!IsValid(SuitCustomizerMenu)) return;

	UInv_InventoryItem* ClickedItem = GridSlots[GridIndex]->GetInventoryItem().Get();
	if (!IsValid(ClickedItem)) return;
	
	bool bAbleToTransferItem = SuitCustomizerMenu->TryAddItem(ClickedItem);
	if (bAbleToTransferItem)
	{
		RemoveItemFromEntry(ClickedItem);
		RefreshInventory();
	}
}

void UInv_PlayerInventoryComponent::HotbarSlotDragDropped(int32 HotbarIndex, const UDragDropOperation* InOperation)
{
	// Check if the InOperation is DragDropHoverItem
	const UInv_DragDropHoverItem* DragDropHoverItem = Cast<UInv_DragDropHoverItem>(InOperation);
	if (!IsValid(DragDropHoverItem)) return;
	UInv_SlottedItem* DroppedItem = DragDropHoverItem->WidgetReference;
	
	
	if (((DroppedItem->GetSlottedItemSource() == EInv_SlottedItemSource::Inventory) & (InventoryHasSlottedItem(DroppedItem))) || (DroppedItem->GetSlottedItemSource() == EInv_SlottedItemSource::Hotbar))
	{
		UInv_InventoryItem* Item = DroppedItem->GetInventoryItem();
        UInv_HotbarSlot* HotbarSlot = HotbarSlots[HotbarIndex];
        
        // Check to see if we can equip the hover item
        if (!CanPutInHotbar(HotbarSlot, DroppedItem->GetInventoryItem())) return;
        
        // Check if item already in other hotbar slot
        RemoveExistingHotbarItem(Item);
        
        CreateHotbarSlottedItem(Item, HotbarSlot);
	}
}

bool UInv_PlayerInventoryComponent::CanPutInHotbar(UInv_HotbarSlot* HotbarSlot, UInv_InventoryItem* Item)
{
	if (!IsValid(HotbarSlot) || !HotbarSlot->IsAvailable()) return false;
	
	return IsValid(Item) && Item->GetItemManifest().GetItemType().MatchesTag(ToolTypeTag);
}

void UInv_PlayerInventoryComponent::CreateHotbarSlottedItem(UInv_InventoryItem* Item, UInv_HotbarSlot* HotbarSlot)
{
	UInv_HotbarSlottedItem* HotbarSlottedItem = HotbarSlot->CreateHotbarSlottedItem(Item, HotbarSlot->GetHotbarIndex());
	HotbarSlottedItem->OnSlottedItemHovered.AddDynamic(this, &ThisClass::OnHotbarSlottedItemHovered);
	HotbarSlottedItem->OnSlottedItemUnHovered.AddDynamic(this, &ThisClass::OnSlottedItemUnhovered);
}

UInv_HotbarSlot* UInv_PlayerInventoryComponent::GetHotbarSlotWithItem(UInv_InventoryItem* Item)
{
	for (auto HotbarSlot : HotbarSlots)
	{
		if (HotbarSlot->GetInventoryItem() == Item) return HotbarSlot;
	}
	return nullptr;
}

void UInv_PlayerInventoryComponent::UnSelectAllHotbarSlots()
{
	if (LastHotbarSlotSelected == INDEX_NONE) return;
	
	UInv_InventoryItem* Item = HotbarSlots[LastHotbarSlotSelected]->GetInventoryItem();
	if (IsValid(Item))
	{
		Multicast_ToolSwitch(nullptr, Item);
	}
	HotbarSlots[LastHotbarSlotSelected]->UnHighlightSlot();
	LastHotbarSlotSelected = INDEX_NONE;
}

void UInv_PlayerInventoryComponent::SetIsInventoryOpen(bool bState)
{
	bInventoryMenuOpen = bState;
}

void UInv_PlayerInventoryComponent::RemoveItemFromHotbarSlot(UInv_HotbarSlot* HotbarSlot)
{
	HotbarSlot->SetAvailable(true);
	HotbarSlot->GetHotbarSlottedItem()->RemoveFromParent();
	HotbarSlot->SetHotbarSlottedItem(nullptr);
}

void UInv_PlayerInventoryComponent::RemoveItemFromHotbarSlot(UInv_HotbarSlottedItem* HotbarSlottedItem)
{
	UInv_HotbarSlot* HotbarSlot = HotbarSlots[HotbarSlottedItem->GetHotbarIndex()];
	RemoveItemFromHotbarSlot(HotbarSlot);
}

bool UInv_PlayerInventoryComponent::RemoveExistingHotbarItem(UInv_InventoryItem* Item)
{
	UInv_HotbarSlot* OldHotbarSlot = GetHotbarSlotWithItem(Item);
	if (IsValid(OldHotbarSlot))
	{
		RemoveItemFromHotbarSlot(OldHotbarSlot);
		return true;
	}
	return false;
}

void UInv_PlayerInventoryComponent::RemoveItemFromHotbarSlot(UInv_InventoryItem* Item)
{
	UInv_HotbarSlot* HotbarSlot = GetHotbarSlotWithItem(Item);
	if (!IsValid(HotbarSlot)) return;
	RemoveItemFromHotbarSlot(HotbarSlot);
}


void UInv_PlayerInventoryComponent::SelectHotbarSlot(int32 HotbarIndex)
{
	// Make sure we have this hotbar index in our hotbar
	if (HotbarIndex > HotbarLength) return;

	UInv_HotbarSlot* HotbarSlot = HotbarSlots[HotbarIndex];
	
	if (bCraftingMenuOpen) return;

	// Do WILDLY different things depending on if we're selecting a slot while playing the game or while in the inventory, trying to quick assign
	if (bPlayerMenuOpen)
	{
		if (!ItemHoveringOver.IsValid()) return;
		UInv_InventoryItem* Item = ItemHoveringOver.Get();
		bool bCanPutInHotbar = CanPutInHotbar(HotbarSlot, Item);
		if (bCanPutInHotbar)
		{
			bool bItemWasInOtherSlot = RemoveExistingHotbarItem(Item);
			if (bItemWasInOtherSlot)
			{
				LastHotbarSlotSelected = INDEX_NONE;
			}
			CreateHotbarSlottedItem(Item, HotbarSlot);
		}
		// If the selected hotbar slot has an item in it, remove that item
		else if (!HotbarSlot->IsAvailable())
		{
			RemoveItemFromHotbarSlot(HotbarSlot);
		}
		// If this item we just changed was the selected hotbar slot, unselect it
		
	}
	else
	{
		DetermineHotbarSlotAction(HotbarIndex, HotbarSlot);
	}
}

void UInv_PlayerInventoryComponent::DetermineHotbarSlotAction(int32 HotbarIndex, const UInv_HotbarSlot* HotbarSlot)
{
	if (HotbarSlot->IsAvailable())
	{
		// If the last thing we clicked on was also empty, no one cares, return
		if (LastHotbarSlotSelected == INDEX_NONE) return;
		
		UInv_InventoryItem* ItemAtLastSelectedHotbarSlot = HotbarSlots[LastHotbarSlotSelected]->GetInventoryItem();
		if (IsValid(ItemAtLastSelectedHotbarSlot))
		{
			Multicast_ToolSwitch(nullptr, ItemAtLastSelectedHotbarSlot);
			HotbarSlots[LastHotbarSlotSelected]->UnHighlightSlot();
			LastHotbarSlotSelected = INDEX_NONE;
			return;
		}
	}
	else
	{
		if (!IsValid(HotbarSlot->GetInventoryItem())) return;
		
		if (LastHotbarSlotSelected != INDEX_NONE)
		{
			UInv_InventoryItem* ItemAtLastSelectedHotbarSlot = HotbarSlots[LastHotbarSlotSelected]->GetInventoryItem();
    
			if (!IsValid(ItemAtLastSelectedHotbarSlot)) return;
		
			if (HotbarIndex == LastHotbarSlotSelected)
			{
				Multicast_ToolSwitch(nullptr, ItemAtLastSelectedHotbarSlot);
				HotbarSlots[LastHotbarSlotSelected]->UnHighlightSlot();
				LastHotbarSlotSelected = INDEX_NONE;
				return;
			}
			else
			{
				Multicast_ToolSwitch(HotbarSlot->GetInventoryItem(), ItemAtLastSelectedHotbarSlot);
				HotbarSlot->HighlightSlot();
				HotbarSlots[LastHotbarSlotSelected]->UnHighlightSlot();
                LastHotbarSlotSelected = HotbarIndex;
				return;
			}
		}
		else
		{
			Multicast_ToolSwitch(HotbarSlot->GetInventoryItem(), nullptr);
			HotbarSlot->HighlightSlot();
			LastHotbarSlotSelected = HotbarIndex;
			return;
		}
	}
}

TTuple<bool, TArray<FRecipeEntryResultStruct>> UInv_PlayerInventoryComponent::QueryRecipe(TMap<UInv_ItemDataAsset*, int32> Recipe)
{
	// Intakes a recipe and returns two things
	// 1. A bool that simply says if we have enough items or not 
	// 2. A map containing an array of all InventoryItems needed to craft the thing and an int which says how much of each item we have in total
	
	bool bHaveEnoughItemsForRecipe = true;
	TArray<FRecipeEntryResultStruct> RecipeEntriesResults;
	
	for (const auto & RecipeEntry : Recipe)
	{
		FRecipeEntryResultStruct RecipeEntryResultStruct;
		
		TArray<UInv_InventoryItem*> PotentialRecipeItems = GetItemsOfType(RecipeEntry.Key->GetItemManifest().GetItemType());
		
		RecipeEntryResultStruct.TotalAmountOfItem = PotentialRecipeItems.Num();
		
		if (PotentialRecipeItems.Num() < RecipeEntry.Value)
		{
			bHaveEnoughItemsForRecipe = false;
		}

		for (int i = 0; i < RecipeEntry.Value; i++)
        {
			if (PotentialRecipeItems.IsValidIndex(i)) RecipeEntryResultStruct.ItemsNeededForEntry.Add(PotentialRecipeItems[i]);
        }
		
		RecipeEntriesResults.Add(RecipeEntryResultStruct);
	}
	return MakeTuple(bHaveEnoughItemsForRecipe, RecipeEntriesResults);
}

void UInv_PlayerInventoryComponent::RemoveRecipeQueryItems(TArray<FRecipeEntryResultStruct> RecipeEntryResultStructs)
{
	TArray<UInv_InventoryItem*> AllItemsNeededToCraft;
	
	// Remove the items from the players inventory that were used to craft the item
	for (const auto& RecipeEntry : RecipeEntryResultStructs)
	{
		for (const auto& Item : RecipeEntry.ItemsNeededForEntry)
		{
			RemoveItemFromEntry(Item);
			AllItemsNeededToCraft.Add(Item);
		}
	}
	
	RemoveItemsFromGrid(AllItemsNeededToCraft);
	RefreshInventory();
}

void UInv_PlayerInventoryComponent::OpenToolCustomizerMenu()
{
	if (!IsValid(ToolCustomizerMenu) || !IsValid(InventoryMenu)) return;
	
	OnMenuOpened();

	ToolCustomizerMenu->SetVisibility(ESlateVisibility::Visible);
	bToolCustomizerMenuOpen = true;
}

void UInv_PlayerInventoryComponent::CloseToolCustomizerMenu()
{
	if (!IsValid(ToolCustomizerMenu) || !IsValid(InventoryMenu)) return;
	ToolCustomizerMenu->SetVisibility(ESlateVisibility::Collapsed);
	bToolCustomizerMenuOpen = false;
}

void UInv_PlayerInventoryComponent::OpenSkyportCreatorMenu(USkyportCreatorMenu* SkyportMenu)
{
	if (!OwningController.IsValid()) return;
	OwningController->ActivateUI();
	
	SkyportMenu->AddToViewport();
	
	UnSelectAllHotbarSlots();
	DisableInteraction();
	
	SkyportCreatorMenu = SkyportMenu;
	bSkyportCreatorMenuOpen = true;
}

void UInv_PlayerInventoryComponent::CloseSkyportCreatorMenu()
{
	if (!IsValid(SkyportCreatorMenu)) return;
	if (!OwningController.IsValid()) return;
	OwningController->DeactivateUI();	
	
	EnableInteraction();
	
	SkyportCreatorMenu->RemoveFromParent();
	SkyportCreatorMenu = nullptr;
	
	bSkyportCreatorMenuOpen = false;
}

void UInv_PlayerInventoryComponent::OpenInventoryMenu()
{
	OnMenuOpened();
}

void UInv_PlayerInventoryComponent::ShowStorageMenu()
{
	if (!FriendInventoryComponent.IsValid()) return;
	
	FriendInventoryComponent->GetInventoryMenu()->SetVisibility(ESlateVisibility::SelfHitTestInvisible);
}

void UInv_PlayerInventoryComponent::HideStorageMenu()
{
	if (!FriendInventoryComponent.IsValid()) return;

	FriendInventoryComponent->GetInventoryMenu()->SetVisibility(ESlateVisibility::Collapsed);
}
