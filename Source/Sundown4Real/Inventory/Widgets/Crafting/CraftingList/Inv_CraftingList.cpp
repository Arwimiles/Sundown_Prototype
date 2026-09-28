// Fill out your copyright notice in the Description page of Project Settings.


#include "Inv_CraftingList.h"

#include "AssetRegistry/AssetRegistryModule.h"
#include "Components/ScrollBox.h"
#include "Inventory/InventoryManagement/Components/PlayerInventoryComponent/Inv_PlayerInventoryComponent.h"
#include "Inventory/InventoryManagement/Utils/Inv_InventoryStatics.h"
#include "Inventory/Items/DataAssets/CraftedItemDataAsset/Inv_CraftedItemDataAsset.h"
#include "Inventory/Items/Fragments/FragmentTags/Inv_FragmentTags.h"
#include "Inventory/Items/Fragments/ItemFragment/Inv_ItemFragment.h"
#include "Inventory/Widgets/Crafting/CraftingItemDescription/Inv_CraftingItemDescription.h"
#include "Inventory/Widgets/Crafting/CraftingSlot/Inv_CraftingSlot.h"
#include "Inventory/Widgets/Inventory/Spatial/SpatialInventory/Inv_SpatialInventory.h"

void UInv_CraftingList::NativeOnInitialized()
{
	Super::NativeOnInitialized();
	
	InventoryComponent = UInv_InventoryStatics::GetPlayerInventoryComponent(GetOwningPlayer());
	
	CraftingItemDescription->SetVisibility(ESlateVisibility::Collapsed);
}

void UInv_CraftingList::RefreshCraftingList()
{
	// First remove all references to previous crafting items
	CraftedItemDataAssets.Empty();
	ScrollBox->ClearChildren();
	
	TArray<FAssetData> CraftingDataAssets;
	
	FARFilter Filter;
	Filter.ClassPaths.Add(UInv_CraftedItemDataAsset::StaticClass()->GetClassPathName());
	
	FAssetRegistryModule::GetRegistry().GetAssets(Filter, CraftingDataAssets);

	for (auto CraftingData : CraftingDataAssets)
	{
		UInv_CraftedItemDataAsset* CraftedItemDataAsset = Cast<UInv_CraftedItemDataAsset>(CraftingData.GetAsset());
		if (IsValid(CraftedItemDataAsset))
		{		
			CraftedItemDataAssets.Add(CraftedItemDataAsset);
			int32 Index = CraftedItemDataAssets.IndexOfByKey(CraftedItemDataAsset); 

			UInv_CraftingSlot* CraftingSlot = CreateCraftingSlot(CraftedItemDataAsset, Index);
			AddSlotToScrollBox(CraftingSlot);
			
		}
	}
}

UInv_CraftingSlot* UInv_CraftingList::CreateCraftingSlot(UInv_CraftedItemDataAsset* CraftAsset, const int32 Index)
{
	
	UInv_CraftingSlot* CraftingSlot = CreateWidget<UInv_CraftingSlot>(GetOwningPlayer(), CraftingSlotClass);
	
	// Set Image
	FInv_ItemManifest& Manifest = CraftAsset->GetItemManifest();
	const FInv_ImageFragment* ImageFragment = Manifest.GetFragmentOfType<FInv_ImageFragment>(); 
	CraftingSlot->SetImageIcon(ImageFragment->GetIcon());
	CraftingSlot->SetListIndex(Index);
	
	
	CraftingSlot->OnCraftingItemClicked.AddDynamic(this, &ThisClass::OnCraftingItemClicked);
	CraftingSlot->OnCraftingItemHovered.AddDynamic(this, &ThisClass::OnCraftingItemHovered);
	
	return CraftingSlot;
}

void UInv_CraftingList::OnCraftingItemClicked(int32 ListIndex, const FPointerEvent& InMouseEvent)
{
	if (!IsLeftClick(InMouseEvent)) return;
	
	if (CanCraftItem == false) return;
		
	UInv_CraftedItemDataAsset* CraftedItemDataAsset = CraftedItemDataAssets[ListIndex];
	
	// Remove the items from the players inventory that were used to craft the item
    for (const auto Item : AllItemsNeededToCraft)
    {
        InventoryComponent->RemoveItemFromEntry(Item);
        InventoryComponent->RemoveItemsFromGrid(AllItemsNeededToCraft);
    }

	// Spawn the item
	InventoryComponent->SpawnDroppedItem(CraftedItemDataAsset);
	
	// Refresh all the widgets by calling hovered again
	OnCraftingItemHovered(ListIndex);
}

void UInv_CraftingList::OnCraftingItemHovered(int32 ListIndex)
{
	CraftingItemDescription->ClearRecipeEntries();
	CraftingItemDescription->SetVisibility(ESlateVisibility::Visible);
	
	CanCraftItem = true;
	UInv_CraftedItemDataAsset* CraftedItemDataAsset = CraftedItemDataAssets[ListIndex];
	
	const auto& Manifest = CraftedItemDataAsset->GetItemManifest();
	Manifest.AssimilateInventoryFragments(CraftingItemDescription.Get());
	
		
	TMap<UInv_ItemDataAsset*, int32> Recipe = CraftedItemDataAsset->GetRecipe();
	if (Recipe.IsEmpty()) return;

	AllItemsNeededToCraft.Empty();
	for (const auto & RecipeEntry : Recipe)
	{
		const TArray<UInv_InventoryItem*> FoundEntries = InventoryComponent->GetItemsOfType(RecipeEntry.Key->GetItemManifest().GetItemType());
		
		// Create recipe entry widget based on this info
		FInv_ItemManifest RecipeEntryManifest = RecipeEntry.Key->GetItemManifest();
		const FInv_TextFragment* TextFragment = RecipeEntryManifest.GetFragmentOfTypeWithTag<FInv_TextFragment>(FragmentTags::ItemNameFragment);
		const FInv_ImageFragment* ImageFragment = RecipeEntryManifest.GetFragmentOfTypeWithTag<FInv_ImageFragment>(FragmentTags::IconFragment);
		
		CraftingItemDescription->CreateRecipeEntry(FoundEntries.Num(), 
													RecipeEntry.Value, 
													TextFragment->GetText(), 
													ImageFragment->GetIcon());
		
		// Check if we have enough of the item. 
		// If we do, add the number of Entries as are needed to fulfill the recipe. 
		if (FoundEntries.Num() >= RecipeEntry.Value)
		{
			int32 AmountOfEntriesToAdd = RecipeEntry.Value;
			for (auto& Entry : FoundEntries)
			{
				if (AmountOfEntriesToAdd <= 0) break;
				
				AllItemsNeededToCraft.Add(Entry);
				AmountOfEntriesToAdd = AmountOfEntriesToAdd - 1;
			}
		}
		// If we don't have enough of the item, stop the whole thing, we failed
		else
		{
			CanCraftItem = false;
		}
	}
	
}

bool UInv_CraftingList::IsRightClick(const FPointerEvent& InMouseEvent) const
{
	return InMouseEvent.GetEffectingButton() == EKeys::RightMouseButton;
}

void UInv_CraftingList::AddSlotToScrollBox(UInv_CraftingSlot* CraftingSlot)
{
	ScrollBox->AddChild(CraftingSlot);
}

bool UInv_CraftingList::IsLeftClick(const FPointerEvent& InMouseEvent) const
{
	return InMouseEvent.GetEffectingButton() == EKeys::LeftMouseButton;
}