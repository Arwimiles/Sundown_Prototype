// Fill out your copyright notice in the Description page of Project Settings.


#include "SkyportCreatorTerminal.h"

#include "Interaction/Component/InteractorComponent.h"
#include "Player/PlayerController/SunsuitController.h"
#include "Building/Widgets/DockingBuildingMenu/SkyportCreatorMenu.h"
#include "Inventory/InventoryManagement/Components/PlayerInventoryComponent/Inv_PlayerInventoryComponent.h"
#include "Inventory/InventoryManagement/Utils/Inv_InventoryStatics.h"
#include "Sunpod/ShipPawn/ShipPawn.h"


// Sets default values
ASkyportConstructTerminal::ASkyportConstructTerminal()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;
}

// Called when the game starts or when spawned
void ASkyportConstructTerminal::BeginPlay()
{
	Super::BeginPlay();
	
}

void ASkyportConstructTerminal::Interact(UInteractorComponent* InteractInstigator)
{
	ASunsuitController* PlayerController = CastChecked<ASunsuitController>(InteractInstigator->GetPlayerController());
	if (IsValid(PlayerController))
	{
		UInv_PlayerInventoryComponent* PlayerInventoryComponent = UInv_InventoryStatics::GetPlayerInventoryComponent(PlayerController);
		USkyportCreatorMenu* SkyportCreatorMenu = CreateWidget<USkyportCreatorMenu>(PlayerController, SkyportCreatorMenuClass);
		
		PlayerInventoryComponent->OpenSkyportCreatorMenu(SkyportCreatorMenu);
		
		AShipPawn* OwningShip = Cast<AShipPawn>(GetParentActor());
		if (!IsValid(OwningShip)) return;
		
		SkyportCreatorMenu->CreateSkyport.AddDynamic(OwningShip, &AShipPawn::CreateSkyport);
	}
}
