// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "Inventory/Widgets/Inventory/GridSlots/Inv_GridSlotWidget.h"
#include "Inv_EquippedGridSlot.generated.h"

class UInv_SlottedItem;
class UOverlay;
class UInv_EquippedSlottedItem;
DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FEquippedGridSlotDragDropped, UInv_EquippedGridSlot*, GridSlot, const UDragDropOperation*, InOperation, const FGameplayTag&, EquipmentTypeTag);

UCLASS()
class SUNDOWN4REAL_API UInv_EquippedGridSlot : public UInv_GridSlotWidget
{
	GENERATED_BODY()
public:
	virtual void NativeOnDragLeave(const FDragDropEvent& InDragDropEvent, UDragDropOperation* InOperation) override;
	virtual void NativeOnDragEnter(const FGeometry& InGeometry, const FDragDropEvent& InDragDropEvent, UDragDropOperation* InOperation) override;
	virtual bool NativeOnDrop(const FGeometry& InGeometry, const FDragDropEvent& InDragDropEvent, UDragDropOperation* InOperation) override;
	
	UInv_EquippedSlottedItem* CreateEquipmentSlottedItem(UInv_InventoryItem* Item, const FGameplayTag& AttachmentTag, float TileSize);
	UInv_EquippedSlottedItem* GetEquippedSlottedItem();
	void SetEquippedSlottedItem(UInv_EquippedSlottedItem* Item) { EquippedSlottedItem = Item; }
	UInv_InventoryItem* GetInventoryItem() const;
	bool IsAvailable() const { return bAvailable; }
	void SetAvailable(bool bIsAvailable) { bAvailable = bIsAvailable; }
	void SetAttachmentTypeTag(const FGameplayTag Tag) { AttachmentTypeTag = Tag; }
	FGameplayTag GetAttachmentTypeTag() const { return AttachmentTypeTag; }
	
	FEquippedGridSlotDragDropped EquippedGridSlotDragDropped;
	
	void HighlightSlot();
	void UnHighlightSlot();
	
private:
	bool bAvailable{true};
	
	UPROPERTY(EditAnywhere, Category = "Inventory", meta = (Categories = "GameItems"))
	FGameplayTag AttachmentTypeTag;
	
	UPROPERTY(EditAnywhere, Category = "Inventory")
	TSubclassOf<UInv_EquippedSlottedItem> EquippedSlottedItemClass;
	
	UPROPERTY()
	TObjectPtr<UInv_EquippedSlottedItem> EquippedSlottedItem;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UOverlay> Overlay_Root;
	
	UPROPERTY(EditAnywhere, Category = "Inventory")
	FSlateBrush Brush_Occupied;
	
	UPROPERTY(EditAnywhere, Category = "Inventory")
	FSlateBrush Brush_Unoccupied;

};
