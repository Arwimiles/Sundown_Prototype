// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Inv_CraftingMenu.generated.h"

struct FCraftingStruct;
class UInv_PlayerInventoryComponent;
class UInv_CraftingItemDescription;
class UInv_InventoryGrid;
class UInv_InventoryItem;
class UInv_CraftedItemDataAsset;
class UInv_CraftingSlot;
class UScrollBox;


UCLASS()
class SUNDOWN4REAL_API UInv_CraftingMenu : public UUserWidget
{
	GENERATED_BODY()
	
public:
	
	virtual void NativeOnInitialized() override;
	
	void RefreshCraftingList();

private:
	
	TWeakObjectPtr<UInv_PlayerInventoryComponent> InventoryComponent;
	
	bool IsLeftClick(const FPointerEvent& InMouseEvent) const;
	bool IsRightClick(const FPointerEvent& InMouseEvent) const;
	
	
	void AddSlotToScrollBox(UInv_CraftingSlot* CraftingSlot);
	
	UFUNCTION()
	void OnCraftingItemClicked(int32 ListIndex, const FPointerEvent& InMouseEvent);
	
	UFUNCTION()
	void OnCraftingItemHovered(int32 ListIndex);
	
	UFUNCTION()
	UInv_CraftingSlot* CreateCraftingSlot(UInv_CraftedItemDataAsset* CraftAsset, const int32 Index);
    
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UScrollBox> ScrollBox;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UInv_CraftingItemDescription> CraftingItemDescription;
    
	UPROPERTY(EditAnywhere, Category = "Crafting")
	TSubclassOf<UInv_CraftingSlot> CraftingSlotClass;

	UPROPERTY()
	TArray <UInv_CraftedItemDataAsset*> CraftedItemDataAssets;
	
	UPROPERTY()
	UInv_InventoryGrid* InventoryGrid;	
	
	UPROPERTY(EditAnywhere, Category = "Crafting")
	TArray<TInstancedStruct<FCraftingStruct>> CraftingList;	
	
	bool CanCraftItem;
                                      	
	UPROPERTY()
	TArray<UInv_InventoryItem*> AllItemsNeededToCraft;
	
};