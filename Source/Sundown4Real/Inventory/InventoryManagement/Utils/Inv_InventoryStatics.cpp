// Fill out your copyright notice in the Description page of Project Settings.


#include "Inventory/InventoryManagement/Utils/Inv_InventoryStatics.h"

#include "GameFramework/PlayerController.h"
#include "Interaction/Component/Inv_InteractorComponent.h"
#include "Inventory/InventoryManagement/Components/PlayerInventoryComponent/Inv_PlayerInventoryComponent.h"

UInv_PlayerInventoryComponent* UInv_InventoryStatics::GetPlayerInventoryComponent(const APlayerController* PlayerController)
{
	if (!IsValid(PlayerController)) return nullptr;
	
	UInv_PlayerInventoryComponent* InventoryComponent = PlayerController->FindComponentByClass<UInv_PlayerInventoryComponent>();
	return InventoryComponent;
}

UInv_InteractorComponent* UInv_InventoryStatics::GetInteractorComponent(const APlayerController* PlayerController)
{
	if (!IsValid(PlayerController)) return nullptr;
	
	UInv_InteractorComponent* InteractorComponent = PlayerController->FindComponentByClass<UInv_InteractorComponent>();
	return InteractorComponent;
}

UInv_SpatialInventory* UInv_InventoryStatics::GetInventoryWidget(APlayerController* PC)
{
	UInv_InventoryComponent* IC = GetPlayerInventoryComponent(PC);
	if (!IsValid(IC)) return nullptr;
	
	return IC->GetInventoryMenu();
}
