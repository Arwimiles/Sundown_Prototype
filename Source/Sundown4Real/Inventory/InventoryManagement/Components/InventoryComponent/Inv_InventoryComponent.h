// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include <Components/ActorComponent.h>

#include "Inventory/InventoryManagement/FastArray/Inv_FastArray.h"
#include "Inventory/InventoryManagement/GridSlot/GridTypes/Inv_GridTypes.h"
#include "Inv_InventoryComponent.generated.h"

class UInv_ItemDescription;
class UInv_InventorySlottedItem;
class UDragDropOperation;
enum class EInv_GridSlotState : uint8;
struct FInv_ImageFragment;
struct FInv_GridFragment;
struct FInv_ItemManifest;
class UInv_CraftingMenu;
class UInv_ItemPopUp;
class UInv_SlottedItem;
class UInv_GridSlotWidget;
class UInv_GridSlotStruct;
class UInv_SpatialInventory;
class UInv_InventoryItemDescription;
class UInv_InventoryGrid;
class UCanvasPanel;
class UInv_HoverItem;
class UInv_ItemDataAsset;
class UInv_InventoryItem;
class UInv_InventoryBase;
class UUserWidget;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FInventoryItemChange, UInv_InventoryItem*, Item);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FNoRoomInInventory);

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent), Blueprintable)
class SUNDOWN4REAL_API UInv_InventoryComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	// Sets default values for this component's properties
	UInv_InventoryComponent();
	virtual void GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const override;
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;
	
	UFUNCTION(BlueprintCallable, BlueprintAuthorityOnly, Category = "Inventory")
	bool TryAddItem(UInv_ItemComponent* ItemComponent);
	bool TryAddItem(UInv_InventoryItem* InventoryItem);
	UFUNCTION(BlueprintCallable, BlueprintAuthorityOnly, Category = "Inventory")
	bool TryAddItemFromAsset(UInv_ItemDataAsset* ItemDataAsset);
	bool TryAddRecipe(TMap<UInv_ItemDataAsset*, int32> Recipe);
	
	FInv_SlotAvailabilityResult HasRoomForItem(UInv_ItemDataAsset* ItemDataAsset);
	FInv_SlotAvailabilityResult HasRoomForItem(const UInv_ItemComponent* ItemComponent);
	FInv_SlotAvailabilityResult HasRoomForItem(const UInv_InventoryItem* Item);

	void AddItemToGrid(UInv_InventoryItem* Item); 
	void AddItemToGrid(UInv_InventoryItem* Item, FInv_SlotAvailabilityResult Result);
	
	void RemoveItemsFromGrid(TArray<UInv_InventoryItem*> Items);
	
	virtual void OpenInventoryMenu() {}
    virtual void CloseInventoryMenu() {}
	
	void SetFriendInventoryComponent(UInv_InventoryComponent* Component);
	void RefreshInventory();

	void AddRepSubObj(UObject* SubObj);
	UInv_SpatialInventory* GetInventoryMenu() const { return Menu; }
	
	// Crafting functions
	UFUNCTION(BlueprintCallable, Category = "Inventory")
	TArray<UInv_InventoryItem*> GetItemsOfType(FGameplayTag QueryItemType);
	virtual void RemoveItemFromEntry(UInv_InventoryItem* Item);
	
	FInventoryItemChange OnItemAdded;
	FInventoryItemChange OnItemRemoved;
	FNoRoomInInventory NoRoomInInventory;
	
	void SetItemDescriptionSizeAndPosition(UInv_ItemDescription* Description, UCanvasPanel* Canvas) const;
	
	UFUNCTION()
	UInv_InventoryItemDescription* GetItemDescription();

protected:
	
	// Called when the game starts
	virtual void BeginPlay() override;
	
	UPROPERTY()
    TObjectPtr<UInv_SpatialInventory> Menu;

	UPROPERTY(EditAnywhere, Category = "Inventory")
    TSubclassOf<UInv_SpatialInventory> MenuClass;
	
	UPROPERTY()
	TArray<TObjectPtr<UInv_GridSlotStruct>> GridSlots;
	
	UPROPERTY()
    TMap<int32, TObjectPtr<UInv_InventorySlottedItem>> SlottedItems;
	
	UPROPERTY(Replicated)
	FInv_InventoryFastArray InventoryList;
	
	UPROPERTY()
	TObjectPtr<UInv_InventoryItemDescription> ItemDescription;
	
	UPROPERTY(EditAnywhere, Category = "Inventory")
	TSubclassOf<UInv_InventoryItemDescription> ItemDescriptionClass;
	
	UPROPERTY(EditAnywhere, Category = "Inventory")
	float TileSize;
	
	TWeakObjectPtr<UInv_InventoryComponent> FriendInventoryComponent;
	
	bool bInventoryMenuOpen;
	
	void ConstructGridSlotWidgets();
	void ConstructSlottedItemWidgets();
	void RemoveItemFromGrid(UInv_InventoryItem* InventoryItem, const int32 GridIndex);
	bool IsRightClick(const FPointerEvent& InMouseEvent) const;
	bool IsLeftClick(const FPointerEvent& InMouseEvent) const;
	APlayerController* GetOwningPlayer() const;
	void BindInventoryGridEvent();
	bool InventoryHasSlottedItem(UInv_SlottedItem* SlottedItem);
	bool CursorExitedCanvas(const FVector2D& CanvasPosition, const FVector2D& CanvasSize, const FVector2D& Location);

	/**
	* A less lightweight version of RefreshInventory that checks if there is room every time it adds an item
	* and returns false if any of them did not have room. Otherwise it just acts like RefreshInventory.
	* This is to be used when you attempt to add an item to the players inventory.
	*/
	bool AttemptRefreshInventory();
	
	UFUNCTION()
    virtual void OnSlottedItemMouseDown(int32 GridIndex, const FPointerEvent& InMouseEvent);
	
	UFUNCTION()
	virtual void OnSlottedItemMouseUp(int32 GridIndex, const FPointerEvent& InMouseEvent);
	
	UFUNCTION()
	virtual void OnInventorySlottedItemHovered(UInv_InventoryItem* Item);
	
	UFUNCTION()
	virtual void OnSlottedItemUnhovered();
	
	UFUNCTION()
	void OnSwap(const UDragDropOperation* InOperation, UInv_SlottedItem* ItemDroppedOn);
	
	UFUNCTION()
	virtual void OnInventoryGridDragRelease(const UDragDropOperation* InOperation);

	
private:
	
	virtual void ConstructInventory() {}
	
	void HideItemDescription() const;
	
	void ConstructGridStructs();
	FInv_SlotAvailabilityResult HasRoomForItem(const FInv_ItemManifest& Manifest);
	FVector2D GetDrawSize(const FInv_GridFragment* GridFragment) const;
	void SetSlottedItemImage(const UInv_InventorySlottedItem* SlottedItem, const FInv_GridFragment* GridFragment, const FInv_ImageFragment* ImageFragment) const;
	void SetSlottedItemBackground(const UInv_InventorySlottedItem* SlottedItem, const FInv_GridFragment* GridFragment) const;
	void AddItemWidgetToGridAtIndex(UInv_InventoryItem* Item, const int32 Index);
	UInv_InventorySlottedItem* CreateSlottedItem(UInv_InventoryItem* Item,
		const FInv_GridFragment* GridFragment,
		const FInv_ImageFragment* ImageFragment,
		const int32 Index);
	void AddSlottedItemToCanvas(const int32 Index, const FInv_GridFragment* GridFragment, UInv_InventorySlottedItem* SlottedItem) const;
	void UpdateGridSlots(UInv_InventoryItem* NewItem, const int32 Index);
	bool IsGridIndexClaimed(const TSet<int32>& CheckedIndices, const int32 Index) const;
	bool HasRoomAtGridIndex(const UInv_GridSlotStruct* GridSlot,
		const FIntPoint& Dimensions,
		const TSet<int32>& CheckedIndices,
		TSet<int32>& OutTentativelyClaimed,
		const FGameplayTag& ItemType);
	bool CheckSlotConstraints(const UInv_GridSlotStruct* GridSlot,
		const UInv_GridSlotStruct* SubGridSlot,
		const TSet<int32>& CheckedIndices,
		TSet<int32>& OutTentativelyClaimed, 
		const FGameplayTag& ItemType) const;
	FIntPoint GetItemDimensions(const FInv_ItemManifest& Manifest) const;
	bool HasValidItem(const UInv_GridSlotStruct* GridSlot) const;
	bool IsUpperLeftSlot(const UInv_GridSlotStruct* GridSlot, const UInv_GridSlotStruct* SubGridSlot) const;
	bool DoesItemTypeMatch(const UInv_InventoryItem* SubItem, const FGameplayTag& ItemType) const;
	bool IsInGridBounds(const int32 StartIndex, const FIntPoint& ItemDimensions) const;
	void ClearGridSlotsOfInfo();
	void TransferItemAtIndex(int32 Index);
	
	UFUNCTION(BlueprintCallable)
	TArray<UInv_InventoryItem*> SortInventory();
	
	
	UPROPERTY(EditAnywhere, Category = "Inventory")
	TSubclassOf<UInv_GridSlotWidget> GridSlotClass;
	
	UPROPERTY(EditAnywhere, Category = "Inventory")
	TSubclassOf<UInv_InventorySlottedItem> SlottedItemClass;
	
	UPROPERTY(EditAnywhere, Category = "Inventory")
	int32 Rows;
	
	UPROPERTY(EditAnywhere, Category = "Inventory")
	int32 Columns;
	
	bool bMouseDownOnSlottedItem;
	
	
	// Index where an item would be placed if we click on the grid at a valid location
	int32 ItemDropIndex{INDEX_NONE};
	FInv_SpaceQueryResult CurrentQueryResult;
	bool bMouseWithinCanvas;
	bool bLastMouseWithinCanvas;
};