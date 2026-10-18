// Fill out your copyright notice in the Description page of Project Settings.


#include "Inv_CraftingItemDescription.h"

#include "Components/HorizontalBox.h"
#include "Components/Image.h"
#include "Inventory/Crafting/Structs/RecipeEntryResultStruct/RecipeEntryResultStruct.h"
#include "Inventory/Crafting/Widgets/RecipeEntry/Inv_RecipeEntry.h"
#include "Inventory/Items/DataAssets/ItemDataAsset/Inv_ItemDataAsset.h"
#include "Inventory/Items/Fragments/FragmentTags/Inv_FragmentTags.h"
#include "Inventory/Items/Fragments/ItemFragment/Inv_ItemFragment.h"
#include "Inventory/Items/InventoryItem/Inv_InventoryItem.h"

void UInv_CraftingItemDescription::AssimilateRecipe(TMap<UInv_ItemDataAsset*, int32> Recipe, TArray<FRecipeEntryResultStruct> RecipeEntryResultStructs)
{
	RecipeHorizontalBox->ClearChildren();
	
	if (Recipe.IsEmpty()) return;
	
	int i = 0;
	for (const auto & RecipeEntry : Recipe)
	{
		// Create recipe entry widget based on this info
		FInv_ItemManifest RecipeEntryManifest = RecipeEntry.Key->GetItemManifest();
		const FInv_TextFragment* TextFragment = RecipeEntryManifest.GetFragmentOfTypeWithTag<FInv_TextFragment>(FragmentTags::ItemNameFragment);
		const FInv_ImageFragment* ImageFragment = RecipeEntryManifest.GetFragmentOfTypeWithTag<FInv_ImageFragment>(FragmentTags::IconFragment);
        	
		CreateRecipeEntry(RecipeEntryResultStructs[i].TotalAmountOfItem, RecipeEntry.Value, TextFragment->GetText(),ImageFragment->GetIcon());
		
		i++;
	}
}

void UInv_CraftingItemDescription::CreateRecipeEntry(int32 AmountOfItem, int32 AmountOfItemNeeded, FText ItemName, UTexture2D* ItemImage)
{
	UInv_RecipeEntry* RecipeEntry = CreateWidget<UInv_RecipeEntry>(GetOwningPlayer(), RecipeEntryClass);
	RecipeEntry->SetQuantity(AmountOfItem, AmountOfItemNeeded);
	RecipeEntry->SetItemName(ItemName);
	RecipeEntry->SetImageIcon(ItemImage);
	
	RecipeHorizontalBox->AddChild(RecipeEntry);
}
