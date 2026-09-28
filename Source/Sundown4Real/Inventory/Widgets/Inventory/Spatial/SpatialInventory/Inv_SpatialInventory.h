// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/CanvasPanel.h"
#include "Inv_SpatialInventory.generated.h"

class UInv_InventoryGrid;
class UCanvasPanel;
class UInv_ItemDescription;
class UInv_HoverItem;
class UInv_EquippedGridSlot;
struct FGameplayTag;

/**
 * 
 */
UCLASS()
class SUNDOWN4REAL_API UInv_SpatialInventory : public UUserWidget
{
	GENERATED_BODY()
	
public:
	
	virtual void NativeOnInitialized() override;
	UCanvasPanel* GetInventoryGridCanvas();
	UInv_InventoryGrid* GetInventoryGrid() { return InventoryGrid; }
	void AddWidgetToInventoryGrid(UWidget* Widget);
	
	UPROPERTY(meta = (BindWidget))
    TObjectPtr<UCanvasPanel> CanvasPanel;

private:
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UInv_InventoryGrid> InventoryGrid;

};
