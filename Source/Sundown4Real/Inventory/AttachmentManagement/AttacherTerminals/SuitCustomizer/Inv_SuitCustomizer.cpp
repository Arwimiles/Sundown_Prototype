// Fill out your copyright notice in the Description page of Project Settings.


#include "Inv_SuitCustomizer.h"

#include "Interaction/Component/Inv_InteractorComponent.h"
#include "Inventory/InventoryManagement/Components/PlayerInventoryComponent/Inv_PlayerInventoryComponent.h"
#include "Inventory/InventoryManagement/Utils/Inv_InventoryStatics.h"


// Sets default values
AInv_SuitCustomizer::AInv_SuitCustomizer()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;
}

// Called when the game starts or when spawned
void AInv_SuitCustomizer::BeginPlay()
{
	Super::BeginPlay();
	
}

void AInv_SuitCustomizer::Interact(UInv_InteractorComponent* InteractInstigator)
{
	APlayerController* PlayerController = InteractInstigator->GetPlayerController();
	UInv_PlayerInventoryComponent* InventoryComponent = UInv_InventoryStatics::GetPlayerInventoryComponent(PlayerController);
	
	if ((!IsValid(PlayerController)) || (!IsValid(InventoryComponent))) return;
	
	InventoryComponent->OpenSuitCustomizerMenu();
}
