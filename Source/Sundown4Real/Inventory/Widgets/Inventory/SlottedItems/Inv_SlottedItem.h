// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Inv_SlottedItem.generated.h"

enum class EInv_SlottedItemSource : uint8
{
	Hotbar,
	Inventory,
	SuitCustomizer,
	ToolCustomizer,
	Default,
};


class UInv_InventoryItem;
class UImage;
class UTextBlock;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FSlottedItemDragDropped, const UDragDropOperation*, InOperation, UInv_SlottedItem*, ItemDroppedOn);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FSlottedItemMouseEvent, int32, GridIndex, const FPointerEvent&, MouseEvent);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FSlottedItemHovered, UInv_InventoryItem*, InventoryItem);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FSlottedItemUnHovered);

UCLASS()
class SUNDOWN4REAL_API UInv_SlottedItem : public UUserWidget
{
	GENERATED_BODY()
	
public:
	virtual FReply NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent) override;
	virtual FReply NativeOnMouseButtonUp(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent) override;
	virtual void NativeOnMouseEnter(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent) override;
	virtual void NativeOnMouseLeave(const FPointerEvent& InMouseEvent) override;
	virtual void NativeOnDragDetected(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent, UDragDropOperation*& OutOperation) override;
	virtual void NativeOnDragLeave(const FDragDropEvent& InDragDropEvent, UDragDropOperation* InOperation) override;
	virtual bool NativeOnDrop(const FGeometry& InGeometry, const FDragDropEvent& InDragDropEvent, UDragDropOperation* InOperation) override;

	
	UImage* GetImageIcon() const { return Image_Icon; }
	void SetGridIndex(int32 Index) { GridIndex = Index; }
	int32 GetGridIndex() const { return GridIndex; }
	void SetGridDimensions(const FIntPoint& Dimensions) { GridDimensions = Dimensions; }
	FIntPoint GetGridDimensions() const { return GridDimensions; }
	void SetInventoryItem(UInv_InventoryItem* Item);
	UInv_InventoryItem* GetInventoryItem() const { return InventoryItem.Get(); }
	void SetImageBrush(const FSlateBrush& Brush) const;
	void SetSlottedItemSource(const EInv_SlottedItemSource Source) { SlottedItemSource = Source; }
	EInv_SlottedItemSource GetSlottedItemSource() const { return SlottedItemSource; }
	
	FSlottedItemMouseEvent OnSlottedItemMouseDown;
	FSlottedItemMouseEvent OnSlottedItemMouseUp;
	FSlottedItemHovered OnSlottedItemHovered;
	FSlottedItemUnHovered OnSlottedItemUnHovered;
	FSlottedItemDragDropped OnSlottedItemDragDropped;
	
private:
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UImage> Image_Icon;
	
	int32 GridIndex;
	FIntPoint GridDimensions;
	EInv_SlottedItemSource SlottedItemSource;
	TWeakObjectPtr<UInv_InventoryItem> InventoryItem;
	
	FEventReply ReplyResult;
};
