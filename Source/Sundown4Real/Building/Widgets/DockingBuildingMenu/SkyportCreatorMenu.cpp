// Fill out your copyright notice in the Description page of Project Settings.


#include "SkyportCreatorMenu.h"

#include "AssetRegistry/AssetRegistryModule.h"
#include "Building/DataAssets/SliceDataAsset/SliceDataAsset.h"
#include "Building/Widgets/SliceMenuSlot/SliceMenuSlot.h"
#include "Components/WrapBox.h"
#include "Inventory/Crafting/Structs/RecipeEntryResultStruct/RecipeEntryResultStruct.h"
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
		DockingSlot->SliceSlotHovered.AddDynamic(this, &ThisClass::DockingSlotHovered);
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
	if (QueryRecipeResult.Key == false) return;
		
	TArray<UInv_InventoryItem*> AllItemsNeededToCraft;
	
	// Remove the items from the players inventory that were used to craft the item
	for (const auto& RecipeEntry : QueryRecipeResult.Value)
	{
		for (const auto& Item : RecipeEntry.ItemsNeededForEntry)
		{
			InventoryComponent->RemoveItemFromEntry(Item);
			AllItemsNeededToCraft.Add(Item);
		}
	}
	
	InventoryComponent->RemoveItemsFromGrid(AllItemsNeededToCraft);
	
	USliceDataAsset* ClickedSlot = DockingDataAssets[Index];
	CreateSkyport.Broadcast(ClickedSlot);
	InventoryComponent->CloseSkyportCreatorMenu();
}

void USkyportCreatorMenu::DockingSlotHovered(int Index)
{
	// TODO: CraftingItemDescription->ClearRecipeEntries();
	// TODO: CraftingItemDescription->SetVisibility(ESlateVisibility::Visible);
	
	USliceDataAsset* CraftedItemDataAsset = DockingDataAssets[Index];
	
	const auto& Manifest = CraftedItemDataAsset->GetItemManifest();
	// TODO: Manifest.AssimilateInventoryFragments(CraftingItemDescription.Get());
	
	TMap<UInv_ItemDataAsset*, int32> Recipe = CraftedItemDataAsset->GetRecipe();

	QueryRecipeResult = InventoryComponent->QueryRecipe(Recipe);
	
}

