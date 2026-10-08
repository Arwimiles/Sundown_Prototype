// Fill out your copyright notice in the Description page of Project Settings.


#include "BlueprintPickup.h"

#include "Building/DataAssets/BuildingDataAsset/BuildingDataAsset.h"
#include "Interaction/Component/InteractorComponent.h"
#include "Inventory/Items/Fragments/FragmentTags/Inv_FragmentTags.h"
#include "Inventory/Items/Fragments/ItemFragment/Inv_ItemFragment.h"
#include "Scanning/Component/DiscoverabilityComponent.h"


// Sets default values
ABlueprintPickup::ABlueprintPickup()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;
	
	PickupPrompt =  FString("E - Pick Up");
}

void ABlueprintPickup::BeginPlay()
{
	Super::BeginPlay();
	
	const FInv_TextFragment* TextFragment = BuildingDataAsset->GetItemManifest().GetFragmentOfTypeWithTag<FInv_TextFragment>(FragmentTags::ItemNameFragment);
	if (TextFragment == nullptr) return;
	
	PickupMessage = PickupPrompt + TextFragment->GetText().ToString();
}

void ABlueprintPickup::Interact(UInteractorComponent* InteractInstigator)
{
	UDiscoverabilityComponent* DiscoverabilityComponent = Cast<UDiscoverabilityComponent>(InteractInstigator->GetOwner()->GetComponentByClass(UDiscoverabilityComponent::StaticClass()));
	DiscoverabilityComponent->DiscoverBuildingRecipe(BuildingDataAsset);
	
	Destroy();
}
