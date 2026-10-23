// Fill out your copyright notice in the Description page of Project Settings.


#include "Inventory/InventoryManagement/Utils/Inv_InventoryStatics.h"

#include "Building/Skyport/Components/BuilderComponent.h"
#include "Building/ToolBuilding/ToolBuilderComponent/ToolBuilderComponent.h"
#include "GameFramework/PlayerController.h"
#include "Interaction/Component/InteractorComponent.h"
#include "Inventory/InventoryManagement/Components/PlayerInventoryComponent/Inv_PlayerInventoryComponent.h"
#include "Inventory/Widgets/Inventory/Spatial/PlayerSpatialInventory/Inv_PlayerMenu.h"

UInv_PlayerInventoryComponent* UInv_InventoryStatics::GetPlayerInventoryComponent(const APlayerController* PlayerController)
{
	if (!IsValid(PlayerController)) return nullptr;
	
	UInv_PlayerInventoryComponent* InventoryComponent = PlayerController->FindComponentByClass<UInv_PlayerInventoryComponent>();
	return InventoryComponent;
}

UBuilderComponent* UInv_InventoryStatics::GetPlayerBuilderComponent(const APlayerController* PlayerController)
{
	if (!IsValid(PlayerController)) return nullptr;
	
	UBuilderComponent* BuilderComponent = PlayerController->FindComponentByClass<UBuilderComponent>();
	return BuilderComponent;
}

UToolBuilderComponent* UInv_InventoryStatics::GetToolBuilderComponent(const APlayerController* PlayerController)
{
	if (!IsValid(PlayerController)) return nullptr;
	
	UToolBuilderComponent* ToolBuilderComponent = PlayerController->FindComponentByClass<UToolBuilderComponent>();
	return ToolBuilderComponent;
}

UInteractorComponent* UInv_InventoryStatics::GetInteractorComponent(const APlayerController* PlayerController)
{
	if (!IsValid(PlayerController)) return nullptr;
	
	UInteractorComponent* InteractorComponent = PlayerController->FindComponentByClass<UInteractorComponent>();
	return InteractorComponent;
}

UInv_PlayerMenu* UInv_InventoryStatics::GetInventoryWidget(APlayerController* PC)
{
	UInv_PlayerInventoryComponent* IC = GetPlayerInventoryComponent(PC);
	if (!IsValid(IC)) return nullptr;
	
	UInv_PlayerMenu* PlayerMenu = Cast<UInv_PlayerMenu>(IC->GetInventoryMenu());
	if (!IsValid(PlayerMenu)) return nullptr;
	
	return PlayerMenu;
}
