// Fill out your copyright notice in the Description page of Project Settings.


#include "RecipeMenuItemSlot.h"

void URecipeMenuItemSlot::NativeOnMouseEnter(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
	OnRecipeMenuItemSlotHovered.Broadcast(CraftedItemDataAsset);
}

void URecipeMenuItemSlot::NativeOnMouseLeave(const FPointerEvent& InMouseEvent)
{
	OnRecipeMenuItemSlotUnHovered.Broadcast();
}

void URecipeMenuItemSlot::SetCraftedItemDataAsset(UInv_CraftedItemDataAsset* Asset)
{
	CraftedItemDataAsset = Asset;
}
