// Fill out your copyright notice in the Description page of Project Settings.


#include "DiscoverabilityComponent.h"

#include "AssetRegistry/AssetRegistryModule.h"
#include "Building/DataAssets/BuildingDataAsset/BuildingDataAsset.h"
#include "Database/Data Asset/DatabankDataAsset.h"
#include "Database/Widgets/DatabaseMenu/DatabaseMenu.h"
#include "Inventory/InventoryManagement/Utils/Inv_InventoryStatics.h"
#include "Inventory/Items/Fragments/FragmentTags/Inv_FragmentTags.h"
#include "Inventory/Items/Fragments/ItemFragment/Inv_ItemFragment.h"
#include "Inventory/Widgets/Inventory/Spatial/PlayerSpatialInventory/Inv_PlayerMenu.h"


// Sets default values for this component's properties
UDiscoverabilityComponent::UDiscoverabilityComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = false;

	// ...
}

// Called when the game starts
void UDiscoverabilityComponent::BeginPlay()
{
	Super::BeginPlay();
	
	
}

void UDiscoverabilityComponent::PopulateDatabankCatalogue()
{
	TArray<FAssetData> DatabankAssets;
	
	FARFilter Filter;
	Filter.ClassPaths.Add(UDatabankDataAsset::StaticClass()->GetClassPathName());
	
	FAssetRegistryModule::GetRegistry().GetAssets(Filter, DatabankAssets);
	
	for (auto& DatabankAsset : DatabankAssets)
	{
		UDatabankDataAsset* DatabankDataAsset = Cast<UDatabankDataAsset>(DatabankAsset.GetAsset());
		bool bDiscovered = false;
		if (DatabankDataAsset->GetIsDiscoveredByDefault()) bDiscovered = true;
		DatabankCatalogue.Add(DatabankDataAsset, bDiscovered);
	}
}

void UDiscoverabilityComponent::PopulateBuildingCatalogue()
{
	TArray<FAssetData> BuildingAssets;
	
	FARFilter Filter;
	Filter.ClassPaths.Add(UBuildingDataAsset::StaticClass()->GetClassPathName());
	
	FAssetRegistryModule::GetRegistry().GetAssets(Filter, BuildingAssets);
	
	for (auto& BuildingAsset : BuildingAssets)
	{
		UBuildingDataAsset* BuildingDataAsset = Cast<UBuildingDataAsset>(BuildingAsset.GetAsset());
		bool bDiscovered = false;
		if (BuildingDataAsset->GetIsDiscoveredByDefault()) bDiscovered = true;
		BuildingCatalogue.Add(BuildingDataAsset, bDiscovered);
	}
}

void UDiscoverabilityComponent::DiscoverDatabankEntry(UDatabankDataAsset* DatabankDataAsset)
{
	DatabankCatalogue.Emplace(DatabankDataAsset, true);
	
	APlayerController* Controller = CastChecked<APlayerController>(GetOwner());
	if (!IsValid(Controller)) return;
	
	UInv_InventoryStatics::GetInventoryWidget(Controller)->GetDatabaseMenu()->RefreshDatabankMenu();
}

void UDiscoverabilityComponent::DiscoverBuildingRecipe(UBuildingDataAsset* BuildingDataAsset)
{
	BuildingCatalogue.Emplace(BuildingDataAsset, true);

	
	// If this building has a databank asset, discover it too
	const FInv_DatabankFragment* DatabankFragment = BuildingDataAsset->GetItemManifest().GetFragmentOfTypeWithTag<FInv_DatabankFragment>(FragmentTags::DatabankFragment);
	if (DatabankFragment == nullptr) return;
	
	DiscoverDatabankEntry(DatabankFragment->GetDatabankAsset());
}


bool UDiscoverabilityComponent::IsDatabankEntryDiscovered(const UDatabankDataAsset* DatabankDataAsset)
{
	if (DatabankCatalogue.IsEmpty()) return false;
	if (DatabankCatalogue.Contains(DatabankDataAsset)) return DatabankCatalogue[DatabankDataAsset];
	return false;
}

bool UDiscoverabilityComponent::IsBuildingRecipeDiscovered(const UBuildingDataAsset* BuildingDataAsset)
{
	if (BuildingCatalogue.IsEmpty()) return false;
	if (BuildingCatalogue.Contains(BuildingDataAsset)) return BuildingCatalogue[BuildingDataAsset];
	return false;
}