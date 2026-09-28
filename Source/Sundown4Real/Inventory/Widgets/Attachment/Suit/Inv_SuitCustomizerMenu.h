// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "Blueprint/UserWidget.h"
#include "Inventory/Widgets/Attachment/EquippedSlottedItem/Inv_EquippedSlottedItem.h"
#include "Inventory/Widgets/Inventory/SlottedItems/Inv_SlottedItem.h"
#include "Inventory/Widgets/ItemDescription/InventoryItemDescription/Inv_InventoryItemDescription.h"
#include "Inv_SuitCustomizerMenu.generated.h"

class UCanvasPanel;
class UInv_EquippedGridSlot;
class UInv_PlayerInventoryComponent;
/**
 * 
 */
UCLASS()
class SUNDOWN4REAL_API UInv_SuitCustomizerMenu : public UUserWidget
{
	GENERATED_BODY()
	
public:
	
	virtual void NativeOnInitialized() override;
	void AddEquippedSlottedItem(UInv_EquippedGridSlot* EquippedGridSlot, const FGameplayTag& AttachmentTypeTag, UInv_InventoryItem* Item);

	bool CanEquipHoverItem(UInv_EquippedGridSlot* EquippedGridSlot, UInv_SlottedItem* SlottedItem, const FGameplayTag& AttachmentTypeTag) const;
	UInv_EquippedGridSlot* FindSlotWithEquippedItem(UInv_InventoryItem* EquippedItem) const;
	void ClearSlotOfItem(UInv_EquippedGridSlot* EquippedGridSlot);
	void RemoveEquippedSlottedItem(UInv_EquippedSlottedItem* EquippedSlottedItem);
	UInv_EquippedGridSlot* FindMatchingEquipmentSlot(FGameplayTag Tag);
	bool TryAddItem(UInv_InventoryItem* Item);
	
	void MoveEquipmentToInventory(UInv_EquippedSlottedItem* EquippedSlottedItem, UInv_InventoryItem* InventoryItem);
	
	UFUNCTION()
	void SuitGridSlotDragDropped(UInv_EquippedGridSlot* EquippedGridSlot, const UDragDropOperation* InOperation, const FGameplayTag& AttachmentTypeTag);
	
	UFUNCTION()
	void OnEquipmentItemMouseUp(UInv_EquippedSlottedItem* EquippedSlottedItem, const FPointerEvent& InMouseEvent);
	
	UFUNCTION()
	void OnEquipmentSlottedItemHovered(UInv_InventoryItem* Item);
	
	UFUNCTION()
	void OnSlottedItemUnhovered();
	
	void SetInventoryComponent(UInv_PlayerInventoryComponent* Component) { InventoryComponent = Component; }
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UCanvasPanel> CanvasPanel_SuitCustomizer;

private:
	
	TWeakObjectPtr<UInv_PlayerInventoryComponent> InventoryComponent;
	
	TArray<TObjectPtr<UInv_InventoryItem>> EquippedItems;
	
	
	UPROPERTY()
	TArray<UInv_EquippedGridSlot*> SuitGridSlots;
	
	UPROPERTY()
	TObjectPtr<UInv_InventoryItemDescription> ItemDescription;
	
	UPROPERTY(EditAnywhere, Category = "Inventory")
	TSubclassOf<UInv_InventoryItemDescription> ItemDescriptionClass;
	
	UPROPERTY(EditAnywhere, Category = "Inventory")
	float TileSize;
	
};
