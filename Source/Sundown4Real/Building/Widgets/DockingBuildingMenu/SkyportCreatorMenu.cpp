// Fill out your copyright notice in the Description page of Project Settings.


#include "SkyportCreatorMenu.h"

#include "AssetRegistry/AssetRegistryModule.h"
#include "Building/DataAssets/SliceDataAsset/SliceDataAsset.h"
#include "Building/Widgets/SliceMenuSlot/SliceMenuSlot.h"
#include "Components/WrapBox.h"
#include "Inventory/InventoryManagement/Components/PlayerInventoryComponent/Inv_PlayerInventoryComponent.h"
#include "Inventory/InventoryManagement/Utils/Inv_InventoryStatics.h"
#include "Inventory/Items/Fragments/FragmentTags/Inv_FragmentTags.h"
#include "Inventory/Items/Fragments/ItemFragment/Inv_ItemFragment.h"
#include "Sunpod/ShipPawn/ShipPawn.h"

void USkyportCreatorMenu::NativeOnInitialized()
{
	Super::NativeOnInitialized();
	
	InventoryComponent = UInv_InventoryStatics::GetPlayerInventoryComponent(GetOwningPlayer());
	InitializeDockingList();
}

void USkyportCreatorMenu::InitializeDockingList()
{
	TArray<FAssetData> SliceDatas;

	FARFilter Filter;
	Filter.ClassPaths.Add(USliceDataAsset::StaticClass()->GetClassPathName());
	
	FAssetRegistryModule::GetRegistry().GetAssets(Filter, SliceDatas);
	
	int Index = 0;
	
	for (auto& SliceData : SliceDatas)
	{
		USliceDataAsset* SliceDataAsset = Cast<USliceDataAsset>(SliceData.GetAsset());
		
		if (!IsValid(SliceDataAsset)) continue;
		if (!SliceDataAsset->GetItemManifest().GetItemType().MatchesTag(DockingRoofType)) continue;
		
		DockingDataAssets.Add(SliceDataAsset);
		USliceMenuSlot* DockingSlot = CreateWidget<USliceMenuSlot>(GetOwningPlayer(), SliceMenuSlotClass);
		DockingSlot->SetIndex(Index);
		
		const FInv_TextFragment* TextFragment = SliceDataAsset->GetItemManifest().GetFragmentOfTypeWithTag<FInv_TextFragment>(FragmentTags::ItemNameFragment);
		const FInv_ImageFragment* ImageFragment = SliceDataAsset->GetItemManifest().GetFragmentOfTypeWithTag<FInv_ImageFragment>(FragmentTags::IconFragment);
		if (TextFragment == nullptr || ImageFragment == nullptr) continue;
		
		DockingSlot->SetSliceImage(ImageFragment->GetIcon());
		DockingSlot->SetSliceName(TextFragment->GetText());
		DockingSlot->SliceSlotClicked.AddDynamic(this, &ThisClass::DockingSlotClicked);
		WrapBox_Docking->AddChild(DockingSlot);
		
		Index++;
	}
}

void USkyportCreatorMenu::SetShipReference(AShipPawn* Ship)
{
	ShipPawn = Ship;
}

void USkyportCreatorMenu::DockingSlotClicked(int Index, const FPointerEvent& MouseEvent)
{
	// TODO: if (bCanCraftItem == false) return;
		
	USliceDataAsset* ClickedSlot = DockingDataAssets[Index];
	
	// Remove the items from the players inventory that were used to craft the item
	for (const auto Item : AllItemsNeededToCraft)
	{
		InventoryComponent->RemoveItemFromEntry(Item);
		InventoryComponent->RemoveItemsFromGrid(AllItemsNeededToCraft);
	}
	
	CreateSkyport.Broadcast(ClickedSlot);
	InventoryComponent->CloseSkyportCreatorMenu();
}

void USkyportCreatorMenu::DockingSlotHovered(int Index)
{
	// TODO: CraftingItemDescription->ClearRecipeEntries();
	// TODO: CraftingItemDescription->SetVisibility(ESlateVisibility::Visible);
	
	bCanCraftItem = true;
	USliceDataAsset* CraftedItemDataAsset = DockingDataAssets[Index];
	
	const auto& Manifest = CraftedItemDataAsset->GetItemManifest();
	// TODO: Manifest.AssimilateInventoryFragments(CraftingItemDescription.Get());
	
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
		
		// TODO: CraftingItemDescription->CreateRecipeEntry(FoundEntries.Num(), RecipeEntry.Value, TextFragment->GetText(), ImageFragment->GetIcon());
		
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
			bCanCraftItem = false;
		}
	}
}

