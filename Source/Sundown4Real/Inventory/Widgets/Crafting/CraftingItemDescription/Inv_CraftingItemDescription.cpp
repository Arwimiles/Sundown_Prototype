// Fill out your copyright notice in the Description page of Project Settings.


#include "Inv_CraftingItemDescription.h"

#include "Components/HorizontalBox.h"
#include "Components/Image.h"
#include "Inventory/Widgets/Crafting/RecipeEntry/Inv_RecipeEntry.h"

void UInv_CraftingItemDescription::ClearRecipeEntries()
{
	RecipeHorizontalBox->ClearChildren();
}

void UInv_CraftingItemDescription::CreateRecipeEntry(int32 AmountOfItem, int32 AmountOfItemNeeded, FText ItemName, UTexture2D* ItemImage)
{
	UInv_RecipeEntry* RecipeEntry = CreateWidget<UInv_RecipeEntry>(GetOwningPlayer(), RecipeEntryClass);
	RecipeEntry->SetQuantity(AmountOfItem, AmountOfItemNeeded);
	RecipeEntry->SetItemName(ItemName);
	RecipeEntry->SetImageIcon(ItemImage);
	
	RecipeHorizontalBox->AddChild(RecipeEntry);
}