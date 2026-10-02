// Fill out your copyright notice in the Description page of Project Settings.


#include "ParentCreaturePawn.h"

#include "Database/Data Asset/DatabankDataAsset.h"
#include "Database/Widgets/DatabaseMenu/DatabaseMenu.h"
#include "Interaction/Component/InteractorComponent.h"
#include "Inventory/InventoryManagement/Utils/Inv_InventoryStatics.h"
#include "Inventory/Widgets/Inventory/Spatial/PlayerSpatialInventory/Inv_PlayerMenu.h"
#include "Scanning/Component/DiscoverabilityComponent.h"
#include "Scanning/Structs/ScanningStruct.h"


// Sets default values
AParentCreaturePawn::AParentCreaturePawn()
{
	// Set this pawn to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
}

// Called when the game starts or when spawned
void AParentCreaturePawn::BeginPlay()
{
	Super::BeginPlay();
	
	UDatabankDataAsset* DatabankDataAsset = ScanningInfo->GetDatabankDataAsset();
	if (!IsValid(DatabankDataAsset)) return;
	
	ScanMessage = ScanningInfo->GetScanPrompt() + DatabankDataAsset->GetEntryName().ToString();
	
}

// Called every frame
void AParentCreaturePawn::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}


void AParentCreaturePawn::Interact(UInteractorComponent* InteractInstigator)
{
	UDatabankDataAsset* DatabankDataAsset = ScanningInfo->GetDatabankDataAsset();
	if (!IsValid(DatabankDataAsset)) return;
	
	UDiscoverabilityComponent* DiscoverabilityComponent = Cast<UDiscoverabilityComponent>(InteractInstigator->GetOwner()->GetComponentByClass(UDiscoverabilityComponent::StaticClass()));
	DiscoverabilityComponent->DiscoverDatabankEntry(DatabankDataAsset);
}