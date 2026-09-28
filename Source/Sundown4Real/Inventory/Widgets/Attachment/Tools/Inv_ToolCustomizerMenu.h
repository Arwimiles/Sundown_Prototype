// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "Blueprint/UserWidget.h"
#include "Inv_ToolCustomizerMenu.generated.h"

class UInv_EquippedSlottedItem;
class UInv_PlayerInventoryComponent;
class UInv_EquippedGridSlot;
class UHorizontalBox;
class UCanvasPanel;
class UInv_InventoryItem;

UCLASS()
class SUNDOWN4REAL_API UInv_ToolCustomizerMenu : public UUserWidget
{
	GENERATED_BODY()
	
public:
	
	virtual void NativeConstruct() override;
	
	void SetInventoryComponent(UInv_PlayerInventoryComponent* Component) { InventoryComponent = Component; }
	void RemoveItem(UInv_InventoryItem* Item);
	bool TryAddItem(UInv_InventoryItem* Item);
	
	void AddTool(UInv_EquippedGridSlot* EquippedGridSlot, const FGameplayTag& EquipmentTypeTag, UInv_InventoryItem* Item);
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UCanvasPanel> CanvasPanel;


private:
	
	void ClearAttachmentSlots();
	void AddAttachmentWidget(FGameplayTag AttachmentTag, UInv_InventoryItem* Attachment, UInv_EquippedGridSlot* AttachmentGridSlot);
	void AddAttachment(FGameplayTag AttachmentTag, UInv_InventoryItem* Attachment, UInv_EquippedGridSlot* AttachmentGridSlot);
	void RefreshToolCustomizeMenu(const UInv_InventoryItem* Tool);
	
	UFUNCTION()
	void OnToolDragDropped(UInv_EquippedGridSlot* GridSlot, const UDragDropOperation* InOperation, const FGameplayTag& EquipmentTypeTag);
	
	UFUNCTION()
	void OnAttachmentDragDropped(UInv_EquippedGridSlot* GridSlot, const UDragDropOperation* InOperation, const FGameplayTag& EquipmentTypeTag);
	
	UFUNCTION()
	void OnToolItemMouseUp(UInv_EquippedSlottedItem* SlottedItem, const FPointerEvent& InMouseEvent);
	
	UFUNCTION()
	void OnAttachmentItemMouseUp(UInv_EquippedSlottedItem* SlottedItem, const FPointerEvent& InMouseEvent);
	
	UFUNCTION()
	void OnSlottedItemHovered(UInv_InventoryItem* InventoryItem);
	
	UFUNCTION()
	void OnSlottedItemUnHovered();
	
	TWeakObjectPtr<UInv_PlayerInventoryComponent> InventoryComponent;
	
	UPROPERTY()
	TArray<UInv_EquippedGridSlot*> AttachmentSlots;
	
	UPROPERTY(EditAnywhere, Category = "Inventory")
	TSubclassOf<UInv_EquippedGridSlot> EquippedGridSlotClass;
	
	UPROPERTY()
	TObjectPtr<UInv_InventoryItem> ToolItem;
	
	// A list of the attachments you're displaying on the tool. Purely to prevent garbage collection when you're in the menu and can be cleared right after.
	UPROPERTY()
	TArray<TObjectPtr<UInv_InventoryItem>> TempAttachmentItems;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UHorizontalBox> HorizontalBox_Attachments;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UInv_EquippedGridSlot> EquippedGridSlot_Tool;
	
	bool bMouseDownOnTool {false};
};
