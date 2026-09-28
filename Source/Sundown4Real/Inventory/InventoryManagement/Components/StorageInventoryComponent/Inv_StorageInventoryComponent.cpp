// Fill out your copyright notice in the Description page of Project Settings.


#include "Inv_StorageInventoryComponent.h"

#include "Interaction/Component/Inv_InteractorComponent.h"
#include "Inventory/InventoryManagement/Components/PlayerInventoryComponent/Inv_PlayerInventoryComponent.h"
#include "Inventory/InventoryManagement/Utils/Inv_InventoryStatics.h"
#include "Inventory/Widgets/Inventory/SlottedItems/Inv_SlottedItem.h"
#include "Inventory/Widgets/Inventory/Spatial/SpatialInventory/Inv_SpatialInventory.h"
#include "Inventory/Widgets/ItemDescription/InventoryItemDescription/Inv_InventoryItemDescription.h"

// Sets default values for this component's properties
UInv_StorageInventoryComponent::UInv_StorageInventoryComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}

// Called when the game starts
void UInv_StorageInventoryComponent::BeginPlay()
{
	Super::BeginPlay();
	
	AddStarterItems();
}

// Called every frame
void UInv_StorageInventoryComponent::TickComponent(float DeltaTime, ELevelTick TickType,
                                          FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}

void UInv_StorageInventoryComponent::AddStarterItems()
{
	for (auto Item : StarterItems)
	{
		TryAddItemFromAsset(Item);
	}
}

void UInv_StorageInventoryComponent::Interact(UInv_InteractorComponent* InteractInstigator)
{
	PlayerController = InteractInstigator->GetPlayerController();
	FriendInventoryComponent = UInv_InventoryStatics::GetPlayerInventoryComponent(PlayerController.Get());
	FriendInventoryComponent->SetFriendInventoryComponent(this);
	
	if ((!PlayerController.IsValid()) || (!FriendInventoryComponent.IsValid())) return;
	
	OpenInventoryMenu();
}

void UInv_StorageInventoryComponent::OpenInventoryMenu()
{
    InventoryMenu = CreateWidget<UInv_SpatialInventory>(PlayerController.Get(), InventoryMenuClass);
    InventoryMenu->AddToViewport();
	bInventoryMenuOpen = true;

    BindInventoryGridEvent();
    ConstructGridSlotWidgets();
    ConstructSlottedItemWidgets();
	
	FriendInventoryComponent->OpenInventoryMenu();

}

void UInv_StorageInventoryComponent::CloseInventoryMenu()
{
	bInventoryMenuOpen = false;
	FriendInventoryComponent = nullptr;
	if (IsValid(ItemDescription))
	{
		ItemDescription->RemoveFromParent();
        ItemDescription = nullptr;
	}
	InventoryMenu->RemoveFromParent();
	InventoryMenu = nullptr;
}