// Fill out your copyright notice in the Description page of Project Settings.


#include "Inventory/InventoryManagement/Components/InventoryComponent/Inv_InventoryComponent.h"

#include "Components/CanvasPanel.h"
#include "Components/CanvasPanelSlot.h"
#include "GameFramework/Pawn.h"
#include "GameFramework/PlayerController.h"
#include "Interaction/Component/InteractorComponent.h"
#include "Inventory/InventoryManagement/Utils/Inv_InventoryStatics.h"
#include "Net/UnrealNetwork.h"
#include "Inventory/Items/Component/Inv_ItemComponent.h"
#include "Inventory/Items/InventoryItem/Inv_InventoryItem.h"
#include "Inventory/Items/Fragments/FragmentTags/Inv_FragmentTags.h"
#include "Inventory/Items/Fragments/ItemFragment/Inv_ItemFragment.h"
#include "Kismet/GameplayStatics.h"
#include "Inventory/InventoryManagement/GridSlot/GridSlotStruct/Inv_GridSlotStruct.h"
#include "Inventory/Widgets/Inventory/GridSlots/Inv_GridSlotWidget.h"
#include "Inventory/Widgets/Inventory/HoverItem/Inv_DragDropHoverItem.h"
#include "Inventory/Widgets/Inventory/SlottedItems/Inv_InventorySlottedItem.h"
#include "Inventory/Widgets/Inventory/SlottedItems/Inv_SlottedItem.h"
#include "Inventory/Widgets/Inventory/Spatial/InventoryGrid/Inv_InventoryGrid.h"
#include "Inventory/Widgets/Inventory/Spatial/SpatialInventory/Inv_SpatialInventory.h"
#include "Inventory/Widgets/ItemDescription/DescriptionInput/Inv_DescriptionInput.h"
#include "Inventory/Widgets/ItemDescription/InventoryItemDescription/Inv_InventoryItemDescription.h"
#include "Inventory/Widgets/Utils/Inv_WidgetUtils.h"


// Sets default values for this component's properties
UInv_InventoryComponent::UInv_InventoryComponent() : InventoryList(this)
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;
	
	SetIsReplicatedByDefault(true);
	bReplicateUsingRegisteredSubObjectList = true;
	bInventoryMenuOpen = false;
}

void UInv_InventoryComponent::GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	
	DOREPLIFETIME(ThisClass, InventoryList);
}

void UInv_InventoryComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	
	if ((bInventoryMenuOpen == true) & (IsValid(Menu)))
	{
		const FVector2D CanvasPosition = UInv_WidgetUtils::GetWidgetPosition(Menu->GetInventoryGridCanvas());
		const FVector2D MousePosition = UWidgetLayoutLibrary::GetMousePositionOnViewport(GetOwningPlayer());
	
		if (CursorExitedCanvas(CanvasPosition, UInv_WidgetUtils::GetWidgetSize(Menu->GetInventoryGridCanvas()), MousePosition))
		{
			return;
		}
	
		// UpdateTileParameters(CanvasPosition, MousePosition);
		
		if (IsValid(ItemDescription))
		{
			SetItemDescriptionSizeAndPosition(ItemDescription, Menu->CanvasPanel);
		}
	}
}

bool UInv_InventoryComponent::TryAddItem(UInv_ItemComponent* ItemComponent)
{
	InventoryList.AddEntry(ItemComponent);
	
	bool bRoomForItem = AttemptRefreshInventory();
	
	if (bRoomForItem == false)
	{
		UInv_InventoryItem* FoundItem = InventoryList.FindFirstItemByType(ItemComponent->GetItemManifest().GetItemType());
		RemoveItemFromEntry(FoundItem);
		RefreshInventory();
		NoRoomInInventory.Broadcast();
		return false;
	}
	else
	{
		ItemComponent->PickedUp();
		return true;
	}
}

bool UInv_InventoryComponent::TryAddItem(UInv_InventoryItem* InventoryItem)
{
	InventoryList.AddEntry(InventoryItem);
	
	bool bRoomForItem = AttemptRefreshInventory();
	
	if (bRoomForItem == false)
	{
		RemoveItemFromEntry(InventoryItem);
		RefreshInventory();
		NoRoomInInventory.Broadcast();
		return false;
	}
	else
	{
		return true;
	}
}

void UInv_InventoryComponent::SetFriendInventoryComponent(UInv_InventoryComponent* Component)
{
	FriendInventoryComponent = Component;
}

void UInv_InventoryComponent::AddRepSubObj(UObject* SubObj)
{
	if (IsUsingRegisteredSubObjectList() && IsReadyForReplication() && IsValid(SubObj))
	{
		AddReplicatedSubObject(SubObj);
	}
}

// Called when the game starts
void UInv_InventoryComponent::BeginPlay()
{
	Super::BeginPlay();

	ConstructGridStructs();
	ConstructInventory();
}

bool UInv_InventoryComponent::TryAddItemFromAsset(UInv_ItemDataAsset* ItemDataAsset)
{
	FInv_ItemManifest& Manifest = ItemDataAsset->GetItemManifest();
	
	InventoryList.AddEntry(ItemDataAsset);
	
	bool bRoomForItem = AttemptRefreshInventory();
	
	if (bRoomForItem == false)
	{
		UInv_InventoryItem* FoundItem = InventoryList.FindFirstItemByType(Manifest.GetItemType());
		RemoveItemFromEntry(FoundItem);
		RefreshInventory();
		NoRoomInInventory.Broadcast();
		return false;
	}
	return true;
}

bool UInv_InventoryComponent::TryAddRecipe(TMap<UInv_ItemDataAsset*, int32> Recipe)
{
	bool bInventoryHasRoomForItems = true;
	TArray<UInv_ItemDataAsset*> ItemsAttemptedToAdd;
	for (auto& RecipeEntry : Recipe)
	{
		for (int i = 0; i < RecipeEntry.Value; i++)
		{
			bool bSuccessFullyAddedItem = TryAddItemFromAsset(RecipeEntry.Key);
			if (bSuccessFullyAddedItem == false)
			{
				bInventoryHasRoomForItems = false;
				
				for (auto& ItemAttemptedToAdd : ItemsAttemptedToAdd)
				{
					UInv_InventoryItem* FoundItem = InventoryList.FindFirstItemByType(ItemAttemptedToAdd->GetItemManifest().GetItemType());
					RemoveItemFromEntry(FoundItem);
				}
				
				RefreshInventory();
				
				break;
			}
			else
			{
				ItemsAttemptedToAdd.Add(RecipeEntry.Key);
			}
		}
	}
	
	return bInventoryHasRoomForItems;
}

void UInv_InventoryComponent::OnInventorySlottedItemHovered(UInv_InventoryItem* Item)
{
	const auto& Manifest = Item->GetItemManifest();
	UInv_InventoryItemDescription* DescriptionWidget = GetItemDescription();
	DescriptionWidget->SetVisibility(ESlateVisibility::HitTestInvisible);
	DescriptionWidget->ClearInputWidgets();
	Manifest.AssimilateInventoryFragments(DescriptionWidget);
	
	if (FriendInventoryComponent.IsValid())
	{
		DescriptionWidget->AddInputWidget(EInv_InputType::Transfer);
	}
}

void UInv_InventoryComponent::OnSlottedItemUnhovered()
{
	GetItemDescription()->SetVisibility(ESlateVisibility::Collapsed);
	GetItemDescription()->ClearInputWidgets();
}

APlayerController* UInv_InventoryComponent::GetOwningPlayer() const
{
	APlayerController* PlayerController = UGameplayStatics::GetPlayerController(GetWorld(), 0);
	return PlayerController;
}

UInv_InventoryItemDescription* UInv_InventoryComponent::GetItemDescription()
{
	if (!IsValid(ItemDescription))
	{
		ItemDescription = CreateWidget<UInv_InventoryItemDescription>(GetOwningPlayer(), ItemDescriptionClass);
		Menu->CanvasPanel->AddChild(ItemDescription);
	}
	return ItemDescription;
}

void UInv_InventoryComponent::BindInventoryGridEvent()
{
	Menu->GetInventoryGrid()->OnInventoryGridDragRelease.AddDynamic(this, &ThisClass::OnInventoryGridDragRelease);
}

void UInv_InventoryComponent::SetItemDescriptionSizeAndPosition(UInv_ItemDescription* Description,
                                                                UCanvasPanel* Canvas) const
{
	UCanvasPanelSlot* ItemDescriptionCPS = UWidgetLayoutLibrary::SlotAsCanvasSlot(Description);
	if (!IsValid(ItemDescriptionCPS)) return;
	
	const FVector2D ItemDescriptionSize = Description->GetBoxSize();
	ItemDescriptionCPS->SetSize(ItemDescriptionSize);
	
	FVector2D ClampedPosition = UInv_WidgetUtils::GetClampedWidgetPosition(
		UInv_WidgetUtils::GetWidgetSize(Canvas),
		ItemDescriptionSize,
		UWidgetLayoutLibrary::GetMousePositionOnViewport(GetOwningPlayer()));
	
	ItemDescriptionCPS->SetPosition(ClampedPosition);
}

void UInv_InventoryComponent::HideItemDescription() const
{
	if (!IsValid(ItemDescription)) return;
	
	ItemDescription->SetVisibility(ESlateVisibility::Collapsed);
}

void UInv_InventoryComponent::ConstructGridSlotWidgets()
{
	for (auto& GridSlotStruct : GridSlots)
	{
		UInv_GridSlotWidget* GridSlotWidget = CreateWidget<UInv_GridSlotWidget>(Menu.Get(), GridSlotClass);
		Menu->AddWidgetToInventoryGrid(GridSlotWidget);
		
		UCanvasPanelSlot* GridCPS = UWidgetLayoutLibrary::SlotAsCanvasSlot(GridSlotWidget);
		GridCPS->SetSize(FVector2D(TileSize));
		GridCPS->SetPosition(GridSlotStruct->GetTilePosition() * TileSize);
		
		GridSlotWidget->SetTileIndex(GridSlotStruct->GetIndex());
		
		GridSlotStruct->SetGridSlotWidget(GridSlotWidget);
	}
}

void UInv_InventoryComponent::ConstructSlottedItemWidgets()
{
	for (auto& GridSlotStruct : GridSlots)
	{
		// If this is the upper left slot for an item, use it to construct the slotted item widget
		if ((GridSlotStruct->GetUpperLeftIndex() == GridSlotStruct->GetIndex()) & (GridSlotStruct->GetIndex() != INDEX_NONE) & HasValidItem(GridSlotStruct))
		{
			UInv_InventoryItem* Item = GridSlotStruct->GetInventoryItem().Get();
			int32 Index = GridSlotStruct->GetUpperLeftIndex();
			AddItemWidgetToGridAtIndex(Item, Index);
			UpdateGridSlots(Item, Index);
		}
	}
}

FInv_SlotAvailabilityResult UInv_InventoryComponent::HasRoomForItem(const UInv_ItemComponent* ItemComponent)
{
	return HasRoomForItem(ItemComponent->GetItemManifest());
}

FInv_SlotAvailabilityResult UInv_InventoryComponent::HasRoomForItem(const UInv_InventoryItem* Item)
{
	return HasRoomForItem(Item->GetItemManifest());
}

FInv_SlotAvailabilityResult UInv_InventoryComponent::HasRoomForItem(UInv_ItemDataAsset* ItemDataAsset)
{
	return HasRoomForItem(ItemDataAsset->GetItemManifest());
}

FInv_SlotAvailabilityResult UInv_InventoryComponent::HasRoomForItem(const FInv_ItemManifest& Manifest)
{
	// Creates SlotAvailabilityResult with defaults. That means bAvailableSlot will be set to false unless it gets changed during this function
	FInv_SlotAvailabilityResult Result;

	TSet<int32> CheckedIndices;
	// For each Grid Slot:
	for (const auto& GridSlot : GridSlots)
	{
		// Is the item in grid bounds?
		if (!IsInGridBounds(GridSlot->GetIndex(), GetItemDimensions(Manifest))) continue;
		
		// Can the item fit here? (i.e. is it out of grid bounds?)
		TSet<int32> TentativelyClaimed;
		if (!HasRoomAtGridIndex(GridSlot, GetItemDimensions(Manifest), CheckedIndices, TentativelyClaimed, Manifest.GetItemType()))
		{
			continue;
		}
		
		if (HasValidItem(GridSlot) == true) continue;
		
		Result.Index = HasValidItem(GridSlot) ? GridSlot->GetUpperLeftIndex() : GridSlot->GetIndex();
		// Only once passing all those checks do we set bAvailableSlot to true
		Result.bAvailableSlot = true;
		
		return Result;
	}
	
	return Result;
}

bool UInv_InventoryComponent::HasRoomAtGridIndex(const UInv_GridSlotStruct* GridSlot, const FIntPoint& Dimensions,
                                                 const TSet<int32>& CheckedIndices, TSet<int32>& OutTentativelyClaimed, const FGameplayTag& ItemType)
{
	// Is there room at this index? (i.e. are there other items in the way?)
	bool bHasRoomAtIndex = true;
	UInv_InventoryStatics::ForEach2D(GridSlots, GridSlot->GetIndex(), Dimensions, Columns, [&](const UInv_GridSlotStruct* SubGridSlot)
	{
		if (CheckSlotConstraints(GridSlot, SubGridSlot, CheckedIndices, OutTentativelyClaimed, ItemType))
		{
			OutTentativelyClaimed.Add(SubGridSlot->GetIndex());
		}
		else
		{
			bHasRoomAtIndex = false;
		}
	});
	
	return bHasRoomAtIndex;
}

bool UInv_InventoryComponent::CheckSlotConstraints(const UInv_GridSlotStruct* GridSlot,
													const UInv_GridSlotStruct* SubGridSlot,
													const TSet<int32>& CheckedIndices,
													TSet<int32>& OutTentativelyClaimed,
													const FGameplayTag& ItemType) const
{
	// Index claimed?
	if (IsGridIndexClaimed(CheckedIndices, SubGridSlot->GetIndex())) return false;
	
	// Has valid item?
	if (!HasValidItem(SubGridSlot))
	{
		OutTentativelyClaimed.Add(SubGridSlot->GetIndex());
		return true;
	}
	
	// Is this Grid Slot an upper left slot?
	if (!IsUpperLeftSlot(GridSlot, SubGridSlot)) return false;
	
	const UInv_InventoryItem* SubItem = SubGridSlot->GetInventoryItem().Get();
	if (!DoesItemTypeMatch(SubItem, ItemType)) return false;
	
	return true;
}

FIntPoint UInv_InventoryComponent::GetItemDimensions(const FInv_ItemManifest& Manifest) const
{
	const FInv_GridFragment* GridFragment = Manifest.GetFragmentOfType<FInv_GridFragment>();
	return GridFragment ? GridFragment->GetGridSize() : FIntPoint(1,1);
}

void UInv_InventoryComponent::ConstructGridStructs()
{
	GridSlots.Reserve(Rows *  Columns);
	
	for (int32 j = 0; j < Rows; ++j)
	{
		for (int32 i = 0; i < Columns; ++i)
		{
			UInv_GridSlotStruct* GridSlot = NewObject<UInv_GridSlotStruct>(this);
			
			const FIntPoint TilePosition(i, j);
			GridSlot->SetTilePosition(TilePosition);
			GridSlot->SetIndex(UInv_WidgetUtils::GetIndexFromPosition(FIntPoint(TilePosition), Columns));
			
			GridSlots.Add(GridSlot);
		}
	}
}

bool UInv_InventoryComponent::HasValidItem(const UInv_GridSlotStruct* GridSlot) const
{
	return GridSlot->GetInventoryItem().IsValid();
}

bool UInv_InventoryComponent::IsUpperLeftSlot(const UInv_GridSlotStruct* GridSlot,
	const UInv_GridSlotStruct* SubGridSlot) const
{
	return SubGridSlot->GetUpperLeftIndex() == GridSlot->GetIndex();
}

void UInv_InventoryComponent::UpdateGridSlots(UInv_InventoryItem* NewItem, const int32 Index)
{
	check(GridSlots.IsValidIndex(Index));
	
	const FInv_GridFragment* GridFragment = GetFragment<FInv_GridFragment>(NewItem, FragmentTags::GridFragment);
	if (!GridFragment) return;

	const FIntPoint Dimensions = GridFragment ? GridFragment->GetGridSize() : FIntPoint(1,1);
	
	UInv_InventoryStatics::ForEach2D(GridSlots, Index, Dimensions, Columns, [&](UInv_GridSlotStruct* GridSlotStruct)
	{
		GridSlotStruct->SetInventoryItem(NewItem);
		GridSlotStruct->SetUpperLeftIndex(Index);
		GridSlotStruct->SetAvailable(false);
	});
}

bool UInv_InventoryComponent::IsGridIndexClaimed(const TSet<int32>& CheckedIndices, const int32 Index) const
{
	return CheckedIndices.Contains(Index);
}

void UInv_InventoryComponent::OnSlottedItemMouseDown(int32 GridIndex, const FPointerEvent& InMouseEvent)
{
	bMouseDownOnSlottedItem = true;
}

void UInv_InventoryComponent::OnSlottedItemMouseUp(int32 GridIndex, const FPointerEvent& InMouseEvent)
{
	bMouseDownOnSlottedItem = false;
	
	if (IsLeftClick(InMouseEvent))
	{
		if (FriendInventoryComponent.IsValid())
		{
			TransferItemAtIndex(GridIndex);
			OnSlottedItemUnhovered();
			return;
		}
	}
}

void UInv_InventoryComponent::OnInventoryGridDragRelease(const UDragDropOperation* InOperation)
{
	const UInv_DragDropHoverItem* DragDropHoverItem = Cast<UInv_DragDropHoverItem>(InOperation);
	if (!IsValid(DragDropHoverItem)) return;
	UInv_SlottedItem* SlottedItem = DragDropHoverItem->WidgetReference;
	
	// Make sure the slotted item comes from a different inventory so we don't add the item to the inventory it came from
	if (!InventoryHasSlottedItem(SlottedItem) && FriendInventoryComponent.IsValid())
	{
		UInv_InventoryItem* Item = SlottedItem->GetInventoryItem();
        bool bAbleToAddItem = TryAddItem(Item);
        
        if (bAbleToAddItem == true)
        {
            FriendInventoryComponent->RemoveItemFromEntry(Item);
            FriendInventoryComponent->RefreshInventory();
        }
	}
}

FVector2D UInv_InventoryComponent::GetDrawSize(const FInv_GridFragment* GridFragment) const
{
	const float IconTileWidth = TileSize - GridFragment->GetGridPadding() * 2;
	return GridFragment->GetGridSize() * IconTileWidth;
}

void UInv_InventoryComponent::SetSlottedItemImage(const UInv_InventorySlottedItem* SlottedItem, const FInv_GridFragment* GridFragment, const FInv_ImageFragment* ImageFragment) const
{
	FSlateBrush Brush;
	Brush.SetResourceObject(ImageFragment->GetIcon());
	Brush.DrawAs = ESlateBrushDrawType::Image;
	Brush.ImageSize = GetDrawSize(GridFragment);
	SlottedItem->SetImageBrush(Brush);
}

void UInv_InventoryComponent::SetSlottedItemBackground(const UInv_InventorySlottedItem* SlottedItem, const FInv_GridFragment* GridFragment) const
{
	FVector4d RadiusVector;
	float Radius = (TileSize - SlottedItem->GetBackgroundPadding() * 2) / 2;
	RadiusVector.X = Radius;
	RadiusVector.Y = Radius;
	RadiusVector.Z = Radius;
	RadiusVector.W = Radius;
	
	FSlateRoundedBoxBrush Brush(SlottedItem->GetBackgroundColor(), RadiusVector, GetDrawSize(GridFragment));
	Brush.ImageSize = GetDrawSize(GridFragment);
	SlottedItem->SetBackgroundBrush(Brush);
}

void UInv_InventoryComponent::AddItemWidgetToGridAtIndex(UInv_InventoryItem* Item, const int32 Index)
{
	const FInv_GridFragment* GridFragment = GetFragment<FInv_GridFragment>(Item, FragmentTags::GridFragment);
	const FInv_ImageFragment* ImageFragment = GetFragment<FInv_ImageFragment>(Item, FragmentTags::IconFragment);
	if (!GridFragment || !ImageFragment) return;
        
	UInv_InventorySlottedItem* SlottedItem = CreateSlottedItem(Item, GridFragment, ImageFragment, Index);
	SlottedItem->SetSlottedItemSource(EInv_SlottedItemSource::Inventory);
	AddSlottedItemToCanvas(Index, GridFragment, SlottedItem);
	
	SlottedItems.Add(Index, SlottedItem);
}

void UInv_InventoryComponent::AddItemToGrid(UInv_InventoryItem* Item)
{
	FInv_SlotAvailabilityResult Result = HasRoomForItem(Item);
	UpdateGridSlots(Item, Result.Index);
	
	if (!IsValid(Menu)) return;
	AddItemWidgetToGridAtIndex(Item, Result.Index);	
}

void UInv_InventoryComponent::AddItemToGrid(UInv_InventoryItem* Item, FInv_SlotAvailabilityResult Result)
{
	UpdateGridSlots(Item, Result.Index);
	
	if (!IsValid(Menu)) return;
	AddItemWidgetToGridAtIndex(Item, Result.Index);	
}

UInv_InventorySlottedItem* UInv_InventoryComponent::CreateSlottedItem(UInv_InventoryItem* Item, const FInv_GridFragment* GridFragment, const FInv_ImageFragment* ImageFragment, const int32 Index)
{
	UInv_InventorySlottedItem* SlottedItem = CreateWidget<UInv_InventorySlottedItem>(GetOwningPlayer(),SlottedItemClass);
	SlottedItem->SetInventoryItem(Item);
	SetSlottedItemImage(SlottedItem, GridFragment, ImageFragment);
	SetSlottedItemBackground(SlottedItem, GridFragment);
	SlottedItem->SetGridIndex(Index);
	SlottedItem->OnSlottedItemMouseDown.AddDynamic(this, &ThisClass::OnSlottedItemMouseDown);
	SlottedItem->OnSlottedItemMouseUp.AddDynamic(this, &ThisClass::OnSlottedItemMouseUp);
	SlottedItem->OnSlottedItemHovered.AddDynamic(this, &ThisClass::OnInventorySlottedItemHovered);
	SlottedItem->OnSlottedItemUnHovered.AddDynamic(this, &ThisClass::OnSlottedItemUnhovered);
	SlottedItem->OnSlottedItemDragDropped.AddDynamic(this, &ThisClass::OnSwap);
	
	return SlottedItem;
}

void UInv_InventoryComponent::AddSlottedItemToCanvas(const int32 Index, const FInv_GridFragment* GridFragment,  UInv_InventorySlottedItem* SlottedItem) const
{
	Menu->AddWidgetToInventoryGrid(SlottedItem);
	UCanvasPanelSlot* CanvasSlot = UWidgetLayoutLibrary::SlotAsCanvasSlot(SlottedItem);
	CanvasSlot->SetSize(GetDrawSize(GridFragment));
	const FVector2D DrawPos = UInv_WidgetUtils::GetPositionFromIndex(Index, Columns) * TileSize;
	const FVector2D DrawPosWithPadding = DrawPos + FVector2D(GridFragment->GetGridPadding());
	CanvasSlot->SetPosition(DrawPosWithPadding);
}

bool UInv_InventoryComponent::DoesItemTypeMatch(const UInv_InventoryItem* SubItem, const FGameplayTag& ItemType) const
{
	return SubItem->GetItemManifest().GetItemType().MatchesTagExact(ItemType);
}

bool UInv_InventoryComponent::IsInGridBounds(const int32 StartIndex, const FIntPoint& ItemDimensions) const
{
	if (StartIndex < 0 || StartIndex >= GridSlots.Num()) return false;
	const int32 EndColumn = (StartIndex % Columns) + ItemDimensions.X;
	const int32 EndRow = (StartIndex / Columns) + ItemDimensions.Y;
	return EndColumn <= Columns && EndRow <= Rows;
}

bool UInv_InventoryComponent::IsRightClick(const FPointerEvent& InMouseEvent) const
{
	return InMouseEvent.GetEffectingButton() == EKeys::RightMouseButton;
}

bool UInv_InventoryComponent::IsLeftClick(const FPointerEvent& InMouseEvent) const
{
	return InMouseEvent.GetEffectingButton() == EKeys::LeftMouseButton;
}

void UInv_InventoryComponent::RemoveItemFromGrid(UInv_InventoryItem* InventoryItem, const int32 GridIndex)
{
	const FInv_GridFragment* GridFragment = GetFragment<FInv_GridFragment>(InventoryItem, FragmentTags::GridFragment);
	if (!GridFragment) return;
	
	UInv_InventoryStatics::ForEach2D(GridSlots, GridIndex, GridFragment->GetGridSize(), Columns, [&](UInv_GridSlotStruct* GridSlotStruct)
	{
		GridSlotStruct->SetInventoryItem(nullptr);
		GridSlotStruct->SetUpperLeftIndex(INDEX_NONE);
		GridSlotStruct->SetAvailable(true);
	});
	
	if (SlottedItems.Contains(GridIndex))
	{
		TObjectPtr<UInv_InventorySlottedItem> FoundSlottedItem;
		SlottedItems.RemoveAndCopyValue(GridIndex, FoundSlottedItem);
		FoundSlottedItem->RemoveFromParent();
	}
}

void UInv_InventoryComponent::RemoveItemsFromGrid(TArray<UInv_InventoryItem*> Items)
{
	for (auto Item : Items)
	{
		for (auto GridSlot : GridSlots)
		{
			if (GridSlot.Get()->GetInventoryItem() == Item)
			{
				int32 Index = GridSlot->GetIndex();
				RemoveItemFromGrid(Item, Index);
        		
				break;
			}
		}
	}
}

bool UInv_InventoryComponent::CursorExitedCanvas(const FVector2D& CanvasPosition, const FVector2D& CanvasSize, const FVector2D& Location)
{
	bLastMouseWithinCanvas = bMouseWithinCanvas;
	bMouseWithinCanvas = UInv_WidgetUtils::IsWithinBounds(CanvasPosition, CanvasSize, Location);
	if (!bMouseWithinCanvas && bLastMouseWithinCanvas)
	{
		return true;
	}
	return false;
}

void UInv_InventoryComponent::TransferItemAtIndex(int32 Index)
{
	UInv_InventoryItem* RightClickedItem = GridSlots[Index]->GetInventoryItem().Get();
	if (!IsValid(RightClickedItem)) return;
	
	FriendInventoryComponent->InventoryList.AddEntry(RightClickedItem);
	bool bRoomForItem = FriendInventoryComponent->AttemptRefreshInventory();
	
	if (bRoomForItem == true)
	{
		RemoveItemFromEntry(RightClickedItem);
		RefreshInventory();
	}
	else
	{
		FriendInventoryComponent->RemoveItemFromEntry(RightClickedItem);
		FriendInventoryComponent->RefreshInventory();
	}
}


/* ------------------------------------------------- Crafting ------------------------------------------------- */

TArray<UInv_InventoryItem*> UInv_InventoryComponent::GetItemsOfType(FGameplayTag QueryItemType)
{
	// Create an array to fill with all the indexes of items you already have found to make sure you don't use the same and to count if you have enough
	TArray<UInv_InventoryItem*> FoundEntries;
	
	for (auto EntryIt = InventoryList.Entries.CreateIterator(); EntryIt; ++EntryIt)
	{
		FInv_InventoryEntry Entry = *EntryIt;
		
		UInv_InventoryItem* Item = Entry.Item.Get();
		if (!IsValid(Item)) continue;

		
		if (Item->GetItemManifest().GetItemType() == QueryItemType)
		{
			// Add this index to found indexes
			FoundEntries.Add(Item);
			
			// GEngine->AddOnScreenDebugMessage(-1, 3.0f, FColor::Yellow, TEXT("Item!"));	
		}
	}
	return FoundEntries;
}

void UInv_InventoryComponent::RemoveItemFromEntry(UInv_InventoryItem* Item)
{
	InventoryList.RemoveEntry(Item);
}

void UInv_InventoryComponent::RefreshInventory()
{
	// Wipe gridslots of info
	ClearGridSlotsOfInfo();
	
	// Remove all widgets
	for (auto& SlottedWidget : SlottedItems)
	{
		SlottedWidget.Value->RemoveFromParent();
	}
	
	// Sort Items
	TArray<UInv_InventoryItem*> SortedItems = SortInventory();
	
	// Add all the items to the grid
	for (auto Item : SortedItems)
	{
		AddItemToGrid(Item);
	}
}

bool UInv_InventoryComponent::AttemptRefreshInventory()
{
	// Wipe gridslots of info
	ClearGridSlotsOfInfo();
	
	// Remove all widgets
	for (auto& SlottedWidget : SlottedItems)
	{
		SlottedWidget.Value->RemoveFromParent();
	}
	
	// Sort Items
	TArray<UInv_InventoryItem*> SortedItems = SortInventory();
	
	// Add items and see if everything can fit
	bool bRoomForAllItems = true;
	for (auto Item : SortedItems)
	{
		FInv_SlotAvailabilityResult Result = HasRoomForItem(Item);
		if (Result.bAvailableSlot == false)
		{
			bRoomForAllItems = false;
			break;
		}
		AddItemToGrid(Item, Result);
	}
	
	return bRoomForAllItems;
}

TArray<UInv_InventoryItem*> UInv_InventoryComponent::SortInventory()
{
	TArray<UInv_InventoryItem*> SortedList = InventoryList.GetAllItems();

	int32 size = SortedList.Num();
	for (int i = 0; i < size - 1; i++)
	{
		for (int j = 0; j < size - i - 1; j++)
		{
			const FInv_GridFragment* GridFragment = SortedList[j]->GetItemManifest().GetFragmentOfType<FInv_GridFragment>();
			int32 CurrentWeight = GridFragment->GetGridSize().X * GridFragment->GetGridSize().Y;
			
			GridFragment = SortedList[j + 1]->GetItemManifest().GetFragmentOfType<FInv_GridFragment>();
			int32 NextWeight = GridFragment->GetGridSize().X * GridFragment->GetGridSize().Y;
			
			if (CurrentWeight < NextWeight)
			{
				UInv_InventoryItem* temp = SortedList[j];
				SortedList[j] = SortedList[j + 1];
				SortedList[j + 1] = temp;
			}
		}
	}
	return SortedList;
}

void UInv_InventoryComponent::ClearGridSlotsOfInfo()
{
	for (auto& GridSlot : GridSlots)
	{
		GridSlot->SetInventoryItem(nullptr);
		GridSlot->SetUpperLeftIndex(INDEX_NONE);
		GridSlot->SetAvailable(true);
	}
}

bool UInv_InventoryComponent::InventoryHasSlottedItem(UInv_SlottedItem* SlottedItem)
{
	TArray<TObjectPtr<UInv_InventorySlottedItem>> SlottedItemArray;
	SlottedItems.GenerateValueArray(SlottedItemArray);
	
	return SlottedItemArray.Contains(SlottedItem);
}

void UInv_InventoryComponent::OnSwap(const UDragDropOperation* InOperation, UInv_SlottedItem* OurSlottedItem)
{
	const UInv_DragDropHoverItem* DragDropHoverItem = Cast<UInv_DragDropHoverItem>(InOperation);
	if (!IsValid(DragDropHoverItem)) return;
	UInv_SlottedItem* FriendSlottedItem = DragDropHoverItem->WidgetReference;
	
	if (!InventoryHasSlottedItem(FriendSlottedItem) && FriendInventoryComponent.IsValid())
	{
		UInv_InventoryItem* OurItem = OurSlottedItem->GetInventoryItem();
		UInv_InventoryItem* FriendItem = FriendSlottedItem->GetInventoryItem();
		
		// Attempt to swap both items
		InventoryList.AddEntry(FriendItem);
		RemoveItemFromEntry(OurItem);
		FriendInventoryComponent->InventoryList.AddEntry(OurItem);
		FriendInventoryComponent->RemoveItemFromEntry(FriendItem);
		
		bool bSwapSucceeded = AttemptRefreshInventory() && FriendInventoryComponent->AttemptRefreshInventory();
		if (bSwapSucceeded == false)
		{
			RemoveItemFromEntry(FriendItem);
			InventoryList.AddEntry(OurItem);
			FriendInventoryComponent->RemoveItemFromEntry(OurItem);
			FriendInventoryComponent->InventoryList.AddEntry(FriendItem);
			
			RefreshInventory();
			FriendInventoryComponent->RefreshInventory();
		}
	}
}