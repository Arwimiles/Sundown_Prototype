// Fill out your copyright notice in the Description page of Project Settings.


#include "Inv_RecipeMenu.h"

#include "AssetRegistry/AssetRegistryModule.h"
#include "Components/ScrollBox.h"
#include "Inventory/Crafting/Widgets/CraftingItemDescription/Inv_CraftingItemDescription.h"
#include "Inventory/Crafting/Widgets/RecipeMenu/ItemSlot/RecipeMenuItemSlot.h"
#include "Inventory/Crafting/Widgets/RecipeMenu/RecipeMenuCategory/RecipeMenuCategory.h"
#include "Inventory/InventoryManagement/Components/PlayerInventoryComponent/Inv_PlayerInventoryComponent.h"
#include "Inventory/InventoryManagement/Utils/Inv_InventoryStatics.h"
#include "Inventory/Items/DataAssets/CraftedItemDataAsset/Inv_CraftedItemDataAsset.h"
#include "Inventory/Items/Fragments/FragmentTags/Inv_FragmentTags.h"
#include "Inventory/Items/Fragments/ItemFragment/Inv_ItemFragment.h"
#include "Inventory/Widgets/Inventory/Spatial/PlayerSpatialInventory/Inv_PlayerMenu.h"

void UInv_RecipeMenu::NativeOnInitialized()
{
	Super::NativeOnInitialized();
	
	PopulateMenu();
}

void UInv_RecipeMenu::SetItemDescriptionSizeAndPosition()
{
	UInv_InventoryStatics::GetPlayerInventoryComponent(GetOwningPlayer())->SetItemDescriptionSizeAndPosition(CraftingItemDescription, CanvasPanel);
}

void UInv_RecipeMenu::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);
	
	CanvasPanel = UInv_InventoryStatics::GetInventoryWidget(GetOwningPlayer())->CanvasPanel;
	
	if (bHoveringOverSlot == false || !IsValid(CraftingItemDescription)) return;
	
	SetItemDescriptionSizeAndPosition();
}

void UInv_RecipeMenu::PopulateMenu()
{
	TArray<URecipeMenuCategory*> MenuCategories;
	
	TArray<FText*> CategoryNames;
	
	for (auto& Category : Categories)
	{
		URecipeMenuCategory* RecipeMenuCategory = CreateWidget<URecipeMenuCategory>(GetOwningPlayer(), RecipeMenuCategoryClass);
		RecipeMenuCategory->SetCategoryName(Category.GetCategoryName());
		ScrollBox->AddChild(RecipeMenuCategory);
		
		MenuCategories.Add(RecipeMenuCategory);
		CategoryNames.Add(Category.GetCategoryName());
	}
	
	TArray<FAssetData> CraftingDataAssets;
	
	FARFilter Filter;
	Filter.ClassPaths.Add(UInv_CraftedItemDataAsset::StaticClass()->GetClassPathName());
	
	FAssetRegistryModule::GetRegistry().GetAssets(Filter, CraftingDataAssets);
	
	for (auto& CraftingData : CraftingDataAssets)
	{
		UInv_CraftedItemDataAsset* CraftedItemDataAsset = Cast<UInv_CraftedItemDataAsset>(CraftingData.GetAsset());
		if (!IsValid(CraftedItemDataAsset)) return;
		
		for (auto& Category : Categories)
		{
			if (CraftedItemDataAsset->GetItemManifest().GetItemType().MatchesTag(Category.GetCategoryTag()))
			{
				int32 index = CategoryNames.Find(Category.GetCategoryName());
				URecipeMenuCategory* RecipeMenuCategory = MenuCategories[index];
				
				URecipeMenuItemSlot* RecipeMenuItemSlot = RecipeMenuCategory->AddBlueprint(CraftedItemDataAsset);
				RecipeMenuItemSlot->OnRecipeMenuItemSlotHovered.AddDynamic(this, &ThisClass::RecipeItemSlotHovered);
				RecipeMenuItemSlot->OnRecipeMenuItemSlotUnHovered.AddDynamic(this, &ThisClass::RecipeItemSlotUnHovered);
				
				break;
			}
		}
	}
}

UInv_CraftingItemDescription* UInv_RecipeMenu::GetCraftingItemDescription()
{
	if (!IsValid(CraftingItemDescription))
	{
		CraftingItemDescription = CreateWidget<UInv_CraftingItemDescription>(GetOwningPlayer(), CraftingItemDescriptionClass);
		CraftingItemDescription->SetVisibility(ESlateVisibility::Collapsed);
		CanvasPanel->AddChild(CraftingItemDescription);
	}
	return CraftingItemDescription;
}

void UInv_RecipeMenu::RecipeItemSlotHovered(UInv_CraftedItemDataAsset* CraftedItemDataAsset)
{
	const auto& Manifest = CraftedItemDataAsset->GetItemManifest();
	UInv_CraftingItemDescription* DescriptionWidget = GetCraftingItemDescription();
	DescriptionWidget->SetVisibility(ESlateVisibility::HitTestInvisible);
	Manifest.AssimilateInventoryFragments(DescriptionWidget);
	
	DescriptionWidget->ClearRecipeEntries();
	
	TMap<UInv_ItemDataAsset*, int32> Recipe = CraftedItemDataAsset->GetRecipe();
	
	
	if (!Recipe.IsEmpty())
	{
		for (const auto & RecipeEntry : Recipe)
        {
        	const TArray<UInv_InventoryItem*> FoundEntries = UInv_InventoryStatics::GetPlayerInventoryComponent(GetOwningPlayer())->GetItemsOfType(RecipeEntry.Key->GetItemManifest().GetItemType());
        	
        	// Create recipe entry widget based on this info
        	FInv_ItemManifest RecipeEntryManifest = RecipeEntry.Key->GetItemManifest();
        	const FInv_TextFragment* TextFragment = RecipeEntryManifest.GetFragmentOfTypeWithTag<FInv_TextFragment>(FragmentTags::ItemNameFragment);
        	const FInv_ImageFragment* ImageFragment = RecipeEntryManifest.GetFragmentOfTypeWithTag<FInv_ImageFragment>(FragmentTags::IconFragment);
        	
        	CraftingItemDescription->CreateRecipeEntry(FoundEntries.Num(), 
        												RecipeEntry.Value, 
        												TextFragment->GetText(), 
        												ImageFragment->GetIcon());
        }
	}
	
	SetItemDescriptionSizeAndPosition();
	bHoveringOverSlot = true;
}

void UInv_RecipeMenu::RecipeItemSlotUnHovered()
{
	CraftingItemDescription->SetVisibility(ESlateVisibility::Collapsed);
	
	bHoveringOverSlot = false;
}
