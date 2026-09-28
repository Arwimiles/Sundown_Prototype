// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Inv_HotbarSlot.generated.h"

class UImage;
class UOverlay;
class UInv_InventoryItem;
class UInv_HotbarSlottedItem;
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FHotbarSlotDragDropped, int32, HotbarIndex, const UDragDropOperation*,
											 InOperation);

UCLASS()
class SUNDOWN4REAL_API UInv_HotbarSlot : public UUserWidget
{
	GENERATED_BODY()
	
public:
	int32 GetHotbarIndex() const { return HotbarIndex; }
	void SetHotbarIndex(const int32 Index) { HotbarIndex = Index; }
	UInv_InventoryItem* GetInventoryItem() const;
	UInv_HotbarSlottedItem* CreateHotbarSlottedItem(UInv_InventoryItem* Item, int32 Index);
	UInv_HotbarSlottedItem* GetHotbarSlottedItem();
	void SetHotbarSlottedItem(UInv_HotbarSlottedItem* Item) { HotbarSlottedItem = Item; }
	void HighlightSlot() const;
	void UnHighlightSlot() const;

	virtual bool NativeOnDrop(const FGeometry& InGeometry, const FDragDropEvent& InDragDropEvent, UDragDropOperation* InOperation) override;
	
	bool IsAvailable() const { return bAvailable; }
	void SetAvailable(bool bIsAvailable) { bAvailable = bIsAvailable; }
	
	FHotbarSlotDragDropped HotbarSlotDragDropped;
	
private:
	bool bAvailable{true};

	UPROPERTY()
	TObjectPtr<UInv_HotbarSlottedItem> HotbarSlottedItem;
	
	UPROPERTY(EditAnywhere, Category = "Hotbar")
	TSubclassOf<UInv_HotbarSlottedItem> HotbarSlottedItemClass;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UOverlay> Overlay_Root;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UImage> Image_Selected;
	
	int32 HotbarIndex;
};
