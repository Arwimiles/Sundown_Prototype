// Fill out your copyright notice in the Description page of Project Settings.


#include "SkyportCreatorMenu.h"

#include "AssetRegistry/AssetRegistryModule.h"
#include "Building/DataAssets/SliceDataAsset/SliceDataAsset.h"
#include "Building/Widgets/SliceItemDescription/SliceItemDescription.h"
#include "Building/Widgets/BuildingSlot/BuildingMenuSlot.h"
#include "Components/CanvasPanel.h"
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
	
	SliceItemDescription = CreateWidget<USliceItemDescription>(GetOwningPlayer(), SliceItemDescriptionClass);
	SliceItemDescription->SetVisibility(ESlateVisibility::Collapsed);
	CanvasPanel->AddChild(SliceItemDescription);
}

void USkyportCreatorMenu::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);
	
	if (bHoveringOverSlot) InventoryComponent->SetItemDescriptionSizeAndPosition(SliceItemDescription, CanvasPanel);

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
		UBuildingMenuSlot* DockingSlot = CreateWidget<UBuildingMenuSlot>(GetOwningPlayer(), SliceMenuSlotClass);
		DockingSlot->SetIndex(Index);
		
		const FInv_TextFragment* TextFragment = SliceDataAsset->GetItemManifest().GetFragmentOfTypeWithTag<FInv_TextFragment>(FragmentTags::ItemNameFragment);
		const FInv_ImageFragment* ImageFragment = SliceDataAsset->GetItemManifest().GetFragmentOfTypeWithTag<FInv_ImageFragment>(FragmentTags::IconFragment);
		if (TextFragment == nullptr || ImageFragment == nullptr) continue;
		
		DockingSlot->SetSliceImage(ImageFragment->GetIcon());
		DockingSlot->SetSliceName(TextFragment->GetText());
		DockingSlot->SliceSlotClicked.AddDynamic(this, &ThisClass::DockingSlotClicked);
		DockingSlot->SliceSlotHovered.AddDynamic(this, &ThisClass::DockingSlotHovered);
		DockingSlot->SliceSlotUnhovered.AddDynamic(this, &ThisClass::DockingSlotUnhovered);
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
		
	InventoryComponent->RemoveRecipeQueryItems(QueryRecipeResult.Value);
	
	USliceDataAsset* ClickedSlot = DockingDataAssets[Index];
	CreateSkyport.Broadcast(ClickedSlot);
	InventoryComponent->CloseSkyportCreatorMenu();
}

void USkyportCreatorMenu::DockingSlotHovered(int Index)
{
	bHoveringOverSlot = true;
	
	USliceDataAsset* SliceDataAsset = DockingDataAssets[Index];
	
	const auto& Manifest = SliceDataAsset->GetItemManifest();
	SliceItemDescription->SetVisibility(ESlateVisibility::HitTestInvisible);
	Manifest.AssimilateInventoryFragments(SliceItemDescription);
	
	TMap<UInv_ItemDataAsset*, int32> Recipe = SliceDataAsset->GetRecipe();
	QueryRecipeResult = InventoryComponent->QueryRecipe(Recipe);
	
	SliceItemDescription->AssimilateRecipe(Recipe, QueryRecipeResult.Value);
    SliceItemDescription->SetSliceDescriptionStats(SliceDataAsset->GetIntegrityModifier(), SliceDataAsset->GetEnergyModifier(), SliceDataAsset->GetVisibilityModifier());
}

void USkyportCreatorMenu::DockingSlotUnhovered()
{
	SliceItemDescription->SetVisibility(ESlateVisibility::Collapsed);
	bHoveringOverSlot = false;
}

