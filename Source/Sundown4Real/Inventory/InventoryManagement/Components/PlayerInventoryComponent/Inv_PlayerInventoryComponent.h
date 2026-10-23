// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "Inventory/InventoryManagement/Components/InventoryComponent/Inv_InventoryComponent.h"
#include "Inv_PlayerInventoryComponent.generated.h"


class UToolBuilderMenu;
struct FRecipeEntryResultStruct;
class USliceDataAsset;
class USkyportCreatorMenu;
class UInv_Hotbar;
class UInv_SuitCustomizerMenu;
class UInv_ToolCustomizerMenu;
class UInv_HotbarSlottedItem;
class UInv_HotbarSlot;
class UInv_EquippedSlottedItem;
class ASunsuitController;
class UInv_EquippedGridSlot;
class UInv_StorageInventoryComponent;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FItemEquipStatusChanged, UInv_InventoryItem*, Item);

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class SUNDOWN4REAL_API UInv_PlayerInventoryComponent : public UInv_InventoryComponent
{
	GENERATED_BODY()

public:
	// Sets default values for this component's properties
	UInv_PlayerInventoryComponent();
	virtual void GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const override;
	
	void ToggleMenus();
	void OpenCraftingMenu();
	void CloseCraftingMenu();
	void OpenSuitCustomizerMenu();
	void CloseSuitCustomizerMenu();
	void OpenToolCustomizerMenu();
	void CloseToolCustomizerMenu();
	void OpenSkyportCreatorMenu(USkyportCreatorMenu* SkyportMenu);
	void CloseSkyportCreatorMenu();
	virtual void OpenInventoryMenu() override;
	void SetIsInventoryOpen(bool bState);
	
	
	void RemoveRecipeQueryItems(TArray<FRecipeEntryResultStruct> RecipeEntryResultStructs);
	
	// Functions that will hide or show the storage menu if you're interacting with one
	void ShowStorageMenu();
	void HideStorageMenu();
	
	void SpawnDroppedItem(FInv_ItemManifest ItemManifest);
	void SpawnDroppedItem(UInv_InventoryItem* Item);
	void SpawnDroppedItem(UInv_ItemDataAsset* ItemDataAsset);
	
	void SelectHotbarSlot(int32 HotbarIndex);
	void DetermineHotbarSlotAction(int32 HotbarIndex, const UInv_HotbarSlot* HotbarSlot);
	TTuple<bool,TArray<FRecipeEntryResultStruct>> QueryRecipe(TMap<UInv_ItemDataAsset*, int32> Recipe);
	
	virtual void OnSlottedItemMouseUp(int32 GridIndex, const FPointerEvent& InMouseEvent) override;
	virtual void RemoveItemFromEntry(UInv_InventoryItem* Item) override;
	
	virtual void OnSlottedItemUnhovered() override;

	UInv_InventoryItemDescription* OnSlottedItemHovered(UInv_InventoryItem* Item);
	UInv_CraftingMenu* GetCraftingMenu() const { return CraftingMenu; }
	
	UFUNCTION(Server, Reliable)
	void Server_DropItem(UInv_InventoryItem* Item);
	
	UFUNCTION(Server, Reliable)
	void Server_ConsumeItem(UInv_InventoryItem* Item);
	
	UFUNCTION()
	void OnPopUpMenuDrop(int32 Index);

	UFUNCTION()
	void OnPopUpMenuConsume(int32 Index);
	
	UFUNCTION(Server, Reliable)
	void Server_EquipSlotClicked(UInv_InventoryItem* ItemToEquip, UInv_InventoryItem* ItemToUnequip);
	
	UFUNCTION(NetMulticast, Reliable)
	void Multicast_EquipSlotClicked(UInv_InventoryItem* ItemToEquip, UInv_InventoryItem* ItemToUnequip);
	
	UFUNCTION(NetMulticast, Reliable)
	void Multicast_ToolSwitch(UInv_InventoryItem* ItemToEquip, UInv_InventoryItem* ItemToUnequip);
	
	FItemEquipStatusChanged OnItemEquipped;
	FItemEquipStatusChanged OnItemUnequipped;
	
	FItemEquipStatusChanged OnToolEquipped;
	FItemEquipStatusChanged OnToolUnequipped;

	
protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;
	
private:
	
	virtual void OnInventoryGridDragRelease(const UDragDropOperation* InOperation) override;
	
	TWeakObjectPtr<ASunsuitController> OwningController;
	
	UPROPERTY()
	TObjectPtr<UInv_SuitCustomizerMenu> SuitCustomizerMenu;
	
	UPROPERTY()
	TObjectPtr<UInv_ToolCustomizerMenu> ToolCustomizerMenu;
	
	UPROPERTY()
	TObjectPtr<UInv_InventoryGrid> InventoryMenu;
	
	UPROPERTY()
	TArray<TObjectPtr<UInv_EquippedGridSlot>> EquippedGridSlots;
	
	virtual void ConstructInventory() override;
	void ConstructCraftingMenu();

	virtual void OnInventorySlottedItemHovered(UInv_InventoryItem* Item) override;
	void OnMenuOpened();
	void OnMenuClosed();
	
	UFUNCTION()
	void OnHotbarSlottedItemHovered(UInv_InventoryItem* Item);
	
	void MoveItemToToolCustomizer(int32 GridIndex);
	void MoveItemToSuitCustomizer(int32 GridIndex);
	
	void BroadcastSlotClickedDelegates(UInv_InventoryItem* ItemToEquip, UInv_InventoryItem* ItemToUnequip);
	
	// Hotbar functions
	UFUNCTION()
	void HotbarSlotDragDropped(int32 HotbarIndex, const UDragDropOperation* InOperation);
	void ConstructHotbar();
	void RemoveItemFromHotbarSlot(UInv_HotbarSlot* HotbarSlot);
	void RemoveItemFromHotbarSlot(UInv_HotbarSlottedItem* HotbarSlottedItem);
	bool RemoveExistingHotbarItem(UInv_InventoryItem* Item);
	void RemoveItemFromHotbarSlot(UInv_InventoryItem* Item);
	bool CanPutInHotbar(UInv_HotbarSlot* HotbarSlot, UInv_InventoryItem* Item);
	void CreateHotbarSlottedItem(UInv_InventoryItem* Item, UInv_HotbarSlot* HotbarSlot);
	UInv_HotbarSlot* GetHotbarSlotWithItem(UInv_InventoryItem* Item);
	void UnSelectAllHotbarSlots();

	UPROPERTY()
	TObjectPtr<UInv_Hotbar> HotbarMenu;
	
	UPROPERTY(EditAnywhere, Category = "Hotbar")
	TSubclassOf<UInv_Hotbar> HotbarMenuClass;
	
	UPROPERTY(EditAnywhere, Category = "Hotbar")
	TSubclassOf<UInv_HotbarSlot> HotbarSlotClass;
	
	UPROPERTY()
	TArray<TObjectPtr<UInv_HotbarSlot>> HotbarSlots;
	
	UPROPERTY()
	TObjectPtr<UInv_CraftingMenu> CraftingMenu;
	
	UPROPERTY(EditAnywhere, Category = "Hotbar")
	TSubclassOf<UInv_CraftingMenu> CraftingMenuClass;
	
	UPROPERTY()
	TObjectPtr<USkyportCreatorMenu> SkyportCreatorMenu;
	
	bool bPlayerMenuOpen;
	bool bCraftingMenuOpen;
	bool bSuitCustomizerMenuOpen;
	bool bToolCustomizerMenuOpen;
	bool bSkyportCreatorMenuOpen;
	
	UPROPERTY(EditAnywhere, Category = "Inventory")
	float DropSpawnAngleMin = -85.f;
	
	UPROPERTY(EditAnywhere, Category = "Inventory")
	float DropSpawnAngleMax = 85.f;
	
	UPROPERTY(EditAnywhere, Category = "Inventory")
	float DropSpawnDistanceMin = 10.f;
	
	UPROPERTY(EditAnywhere, Category = "Inventory")
	float DropSpawnDistanceMax = 50.f;
	
	UPROPERTY(EditAnywhere, Category = "Inventory")
	float RelativeSpawnElevation = 70.f;
	
	UPROPERTY(EditAnywhere, Category = "Inventory", meta = (Categories = "GameItems"))
	FGameplayTag ToolTypeTag;
	
	UPROPERTY(EditAnywhere, Category = "Inventory", meta = (Categories = "GameItems"))
	FGameplayTag SuitTypeTag;
	
	UPROPERTY(Replicated)
	FInv_InventoryFastArray EquipmentList;

	void EnableInteraction() const;
	void DisableInteraction() const;
	
	bool bMouseDownOnEquipmentSlottedItem;
	
	UPROPERTY(EditAnywhere, Category = "Hotbar")
	int32 HotbarLength;
	int32 LastHotbarSlotSelected { INDEX_NONE };

	TWeakObjectPtr<UInv_InventoryItem> ItemHoveringOver;
};
