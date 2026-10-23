// Fill out your copyright notice in the Description page of Project Settings.


#include "ToolBuilderMenu.h"

#include "AssetRegistry/AssetRegistryModule.h"
#include "Building/DataAssets/BuildingDataAsset/BuildingDataAsset.h"
#include "Building/DataAssets/ExteriorStructureDataAsset/ExteriorStructureDataAsset.h"
#include "Building/DataAssets/InteriorModuleDataAsset/InteriorModuleDataAsset.h"
#include "Building/Widgets/BuildingSlot/BuildingMenuSlot.h"
#include "Components/Button.h"
#include "Components/WidgetSwitcher.h"
#include "Components/WrapBox.h"
#include "Inventory/Items/Fragments/FragmentTags/Inv_FragmentTags.h"
#include "Inventory/Items/Fragments/ItemFragment/Inv_ItemFragment.h"

void UToolBuilderMenu::NativeOnInitialized()
{
	Super::NativeOnInitialized();
	
	Button_Decoration->OnClicked.AddDynamic(this, &ThisClass::ShowDecorations);
	Button_Exterior->OnClicked.AddDynamic(this, &ThisClass::ShowExteriors);
	Button_InteriorUtility->OnClicked.AddDynamic(this, &ThisClass::ShowInteriorUtility);
	
	InitializeBuildingAssets();
	InitalizeExteriorAssets();
	ShowInteriorUtility();
}

void UToolBuilderMenu::InitializeBuildingAssets()
{
	TArray<FAssetData> BuidingDatas;

	FARFilter Filter;
	Filter.ClassPaths.Add(UInteriorModuleDataAsset::StaticClass()->GetClassPathName());
	
	FAssetRegistryModule::GetRegistry().GetAssets(Filter, BuidingDatas);
	
	int Index = 0;
	
	for (auto& BuildingData : BuidingDatas)
	{
		UInteriorModuleDataAsset* BuildingDataAsset = Cast<UInteriorModuleDataAsset>(BuildingData.GetAsset());
		
		if (!IsValid(BuildingDataAsset)) continue;
		
		InteriorDataAssets.Add(BuildingDataAsset);
		UBuildingMenuSlot* DockingSlot = CreateWidget<UBuildingMenuSlot>(GetOwningPlayer(), BuildingMenuSlotClass);
		DockingSlot->SetIndex(Index);
		
		const FInv_TextFragment* TextFragment = BuildingDataAsset->GetItemManifest().GetFragmentOfTypeWithTag<FInv_TextFragment>(FragmentTags::ItemNameFragment);
		const FInv_ImageFragment* ImageFragment = BuildingDataAsset->GetItemManifest().GetFragmentOfTypeWithTag<FInv_ImageFragment>(FragmentTags::IconFragment);
		if (TextFragment == nullptr || ImageFragment == nullptr) continue;
		
		DockingSlot->SetSliceImage(ImageFragment->GetIcon());
		DockingSlot->SetSliceName(TextFragment->GetText());
		DockingSlot->SliceSlotClicked.AddDynamic(this, &ThisClass::InteriorModuleClicked);
		
		Index++;
		
		if (BuildingDataAsset->GetItemManifest().GetItemType().MatchesTag(InteriorUtilityType))
		{
			WrapBox_InteriorUtility->AddChild(DockingSlot);
		}
		else if (BuildingDataAsset->GetItemManifest().GetItemType().MatchesTag(DecorationType))
		{
			WrapBox_Decoration->AddChild(DockingSlot);
		}
	}
}

void UToolBuilderMenu::InitalizeExteriorAssets()
{
	TArray<FAssetData> BuidingDatas;

	FARFilter Filter;
	Filter.ClassPaths.Add(UExteriorStructureDataAsset::StaticClass()->GetClassPathName());
	
	FAssetRegistryModule::GetRegistry().GetAssets(Filter, BuidingDatas);
	
	int Index = 0;
	
	for (auto& BuildingData : BuidingDatas)
	{
		UExteriorStructureDataAsset* BuildingDataAsset = Cast<UExteriorStructureDataAsset>(BuildingData.GetAsset());
		
		if (!IsValid(BuildingDataAsset)) continue;
		
		ExteriorDataAssets.Add(BuildingDataAsset);
		UBuildingMenuSlot* DockingSlot = CreateWidget<UBuildingMenuSlot>(GetOwningPlayer(), BuildingMenuSlotClass);
		DockingSlot->SetIndex(Index);
		
		const FInv_TextFragment* TextFragment = BuildingDataAsset->GetItemManifest().GetFragmentOfTypeWithTag<FInv_TextFragment>(FragmentTags::ItemNameFragment);
		const FInv_ImageFragment* ImageFragment = BuildingDataAsset->GetItemManifest().GetFragmentOfTypeWithTag<FInv_ImageFragment>(FragmentTags::IconFragment);
		if (TextFragment == nullptr || ImageFragment == nullptr) continue;
		
		DockingSlot->SetSliceImage(ImageFragment->GetIcon());
		DockingSlot->SetSliceName(TextFragment->GetText());
		DockingSlot->SliceSlotClicked.AddDynamic(this, &ThisClass::ExteriorStructureClicked);
		
		Index++;
		
		WrapBox_Exterior->AddChild(DockingSlot);
	}
}

void UToolBuilderMenu::ShowDecorations()
{
	SetActiveList(WrapBox_Decoration, Button_Decoration);
}	


void UToolBuilderMenu::ShowInteriorUtility()
{
	SetActiveList(WrapBox_InteriorUtility, Button_InteriorUtility);
}

void UToolBuilderMenu::ShowExteriors()
{
	SetActiveList(WrapBox_Exterior, Button_Exterior);
}

void UToolBuilderMenu::DisableButton(UButton* Button)
{
	Button_InteriorUtility->SetIsEnabled(true);
	Button_Decoration->SetIsEnabled(true);
	Button_Exterior->SetIsEnabled(true);
	Button->SetIsEnabled(false);
}

void UToolBuilderMenu::SetActiveList(UWrapBox* List, UButton* Button)
{
	DisableButton(Button);
	
	WrapBox_InteriorUtility->SetVisibility(ESlateVisibility::Collapsed);
	WrapBox_Decoration->SetVisibility(ESlateVisibility::Collapsed);
	WrapBox_Exterior->SetVisibility(ESlateVisibility::Collapsed);
	
	List->SetVisibility(ESlateVisibility::SelfHitTestInvisible);
}

void UToolBuilderMenu::InteriorModuleClicked(int32 Index, const FPointerEvent& MouseEvent)
{
	UInteriorModuleDataAsset* SelectedDataAsset = InteriorDataAssets[Index];
	MenuSpawnInteriorModule.Broadcast(SelectedDataAsset);
}

void UToolBuilderMenu::ExteriorStructureClicked(int32 Index, const FPointerEvent& MouseEvent)
{
	UExteriorStructureDataAsset* SelectedDataAsset = ExteriorDataAssets[Index];
	MenuSpawnExteriorStructure.Broadcast(SelectedDataAsset);
}
