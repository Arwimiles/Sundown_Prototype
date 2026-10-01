// Fill out your copyright notice in the Description page of Project Settings.


#include "RecipeMenuCategory.h"

#include "Components/TextBlock.h"
#include "Components/WrapBox.h"
#include "Inventory/Crafting/Widgets/RecipeMenu/ItemSlot/RecipeMenuItemSlot.h"
#include "Inventory/Items/DataAssets/CraftedItemDataAsset/Inv_CraftedItemDataAsset.h"
#include "Inventory/Items/Fragments/FragmentTags/Inv_FragmentTags.h"
#include "Inventory/Items/Fragments/ItemFragment/Inv_ItemFragment.h"
#include "Inventory/Items/Manifest/Inv_ItemManifest.h"

void URecipeMenuCategory::SetCategoryName(FText* Name)
{
	Text_CategoryName->SetText(*Name);
}

URecipeMenuItemSlot* URecipeMenuCategory::AddBlueprint(UInv_CraftedItemDataAsset* ItemDataAsset)
{
	URecipeMenuItemSlot* RecipeMenuItemSlot = CreateWidget<URecipeMenuItemSlot>(GetOwningPlayer(), RecipeMenuItemSlotClass);
	FInv_ItemManifest RecipeEntryManifest = ItemDataAsset->GetItemManifest();
	const FInv_TextFragment* TextFragment = RecipeEntryManifest.GetFragmentOfTypeWithTag<FInv_TextFragment>(FragmentTags::ItemNameFragment);
	const FInv_ImageFragment* ImageFragment = RecipeEntryManifest.GetFragmentOfTypeWithTag<FInv_ImageFragment>(FragmentTags::IconFragment);
	RecipeMenuItemSlot->SetImageIcon(ImageFragment->GetIcon());
	RecipeMenuItemSlot->SetItemName(TextFragment->GetText());
	RecipeMenuItemSlot->SetCraftedItemDataAsset(ItemDataAsset);
	
	WrapBox_Items->AddChild(RecipeMenuItemSlot);
	
	return RecipeMenuItemSlot;
}
