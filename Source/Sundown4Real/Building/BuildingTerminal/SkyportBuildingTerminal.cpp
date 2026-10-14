// Fill out your copyright notice in the Description page of Project Settings.


#include "SkyportBuildingTerminal.h"

#include "Building/Components/BuilderComponent.h"
#include "Building/SkyportParent/SkyportParent.h"
#include "Interaction/Component/InteractorComponent.h"
#include "Inventory/InventoryManagement/Components/PlayerInventoryComponent/Inv_PlayerInventoryComponent.h"
#include "Inventory/InventoryManagement/Utils/Inv_InventoryStatics.h"


// Sets default values
ASkyportBuildingTerminal::ASkyportBuildingTerminal()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;
}

// Called when the game starts or when spawned
void ASkyportBuildingTerminal::BeginPlay()
{
	Super::BeginPlay();
	
}

void ASkyportBuildingTerminal::Interact(UInteractorComponent* InteractInstigator)
{
	// Get the slice this terminal is attached to, and then get the skyport that slice is attached to
	ASkyportParent* Skyport = Cast<ASkyportParent>(GetAttachParentActor()->GetAttachParentActor());
	if (!IsValid(Skyport)) return;
	
	APlayerController* PlayerController = Cast<APlayerController>(InteractInstigator->GetOwner());
	UBuilderComponent* BuilderComponent = UInv_InventoryStatics::GetPlayerBuilderComponent(PlayerController);
	
	BuilderComponent->BeginBuilding(Skyport);
	
}
