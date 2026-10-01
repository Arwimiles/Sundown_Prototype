// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Inventory/Crafting/Widgets/Inv_ItemDisplay.h"
#include "RecipeMenuItemSlot.generated.h"

class UInv_CraftedItemDataAsset;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FRecipeMenuItemSlotHovered, UInv_CraftedItemDataAsset*, CraftedItemDataAsset);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FRecipeMenuItemSlotUnHovered);


UCLASS()
class SUNDOWN4REAL_API URecipeMenuItemSlot : public UInv_ItemDisplay
{
	GENERATED_BODY()
	
public:
	
	virtual void NativeOnMouseEnter(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent) override;
	virtual void NativeOnMouseLeave(const FPointerEvent& InMouseEvent) override;
	
	void SetCraftedItemDataAsset(UInv_CraftedItemDataAsset* Asset);
	
	FRecipeMenuItemSlotHovered OnRecipeMenuItemSlotHovered;
	FRecipeMenuItemSlotUnHovered OnRecipeMenuItemSlotUnHovered;
	
private:
	
	UPROPERTY()
	UInv_CraftedItemDataAsset* CraftedItemDataAsset;
};
