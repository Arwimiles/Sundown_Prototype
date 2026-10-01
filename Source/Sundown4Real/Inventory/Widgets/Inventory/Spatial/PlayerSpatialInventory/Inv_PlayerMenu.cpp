// Fill out your copyright notice in the Description page of Project Settings.


#include "Inv_PlayerMenu.h"

#include "Components/Button.h"
#include "Components/WidgetSwitcher.h"
#include "Inventory/InventoryManagement/Components/PlayerInventoryComponent/Inv_PlayerInventoryComponent.h"
#include "Inventory/InventoryManagement/Utils/Inv_InventoryStatics.h"
#include "Inventory/Crafting/Widgets//RecipeMenu/Menu/Inv_RecipeMenu.h"
#include "Inventory/Widgets/Inventory/Spatial/InventoryGrid/Inv_InventoryGrid.h"
#include "Database/Widgets/DatabaseMenu/DatabaseMenu.h"

void UInv_PlayerMenu::NativeOnInitialized()
{
	Super::NativeOnInitialized();
	
	Button_Inventory->OnClicked.AddDynamic(this, &ThisClass::ShowInventory);
	Button_Recipes->OnClicked.AddDynamic(this, &ThisClass::ShowRecipes);
	Button_Database->OnClicked.AddDynamic(this, &ThisClass::ShowDatabase);
	
	InventoryComponent = UInv_InventoryStatics::GetPlayerInventoryComponent(GetOwningPlayer());
}

void UInv_PlayerMenu::ShowInventory()
{
	DisableButton(Button_Inventory);
	
	MenuSwitcher->SetActiveWidget(InventoryGrid);
	
	if (InventoryComponent.IsValid())
	{
		InventoryComponent->ShowStorageMenu();
		InventoryComponent->SetIsInventoryOpen(true);
	}
}

void UInv_PlayerMenu::ShowRecipes()
{
	DisableButton(Button_Recipes);
	
	MenuSwitcher->SetActiveWidget(RecipeMenu);
	
	if (InventoryComponent.IsValid())
	{
		InventoryComponent->HideStorageMenu();
		InventoryComponent->SetIsInventoryOpen(false);
	}
}

void UInv_PlayerMenu::ShowDatabase()
{
	DisableButton(Button_Database);
	
	MenuSwitcher->SetActiveWidget(DatabaseMenu);
	
	if (InventoryComponent.IsValid())
	{
		InventoryComponent->HideStorageMenu();
		InventoryComponent->SetIsInventoryOpen(false);
	}
}

void UInv_PlayerMenu::DisableButton(UButton* Button)
{
	Button_Inventory->SetIsEnabled(true);
	Button_Recipes->SetIsEnabled(true);
	Button_Database->SetIsEnabled(true);
	Button->SetIsEnabled(false);
}
