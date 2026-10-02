// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Inventory/Widgets/Inventory/Spatial/SpatialInventory/Inv_SpatialInventory.h"
#include "Inv_PlayerMenu.generated.h"


class UInv_PlayerInventoryComponent;
class USizeBox;
class UDatabaseMenu;
class UInv_RecipeMenu;
class UButton;
class UWidgetSwitcher;
class UImage;
class UInv_CraftingMenu;
class UInv_ToolCustomizerMenu;
class UInv_SuitCustomizerMenu;

UCLASS()
class SUNDOWN4REAL_API UInv_PlayerMenu : public UInv_SpatialInventory
{
	GENERATED_BODY()
	
public:
	
	virtual void NativeOnInitialized() override;
	
	UInv_SuitCustomizerMenu* GetSuitCustomizerMenu() { return SuitCustomizerMenu; }
	UInv_ToolCustomizerMenu* GetToolCustomizerMenu() { return ToolCustomizerMenu; }
	UDatabaseMenu* GetDatabaseMenu() { return DatabaseMenu; }
	UImage* GetImageBackground() { return ImageBackground; }
	
	UFUNCTION()
	void ShowInventory();
	
private:
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UWidgetSwitcher> MenuSwitcher;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UImage> ImageBackground;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UInv_SuitCustomizerMenu> SuitCustomizerMenu;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UInv_ToolCustomizerMenu> ToolCustomizerMenu;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<USizeBox> SizeBox_FriendInventory;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UInv_RecipeMenu> RecipeMenu;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UDatabaseMenu> DatabaseMenu;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> Button_Inventory;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> Button_Recipes;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> Button_Database;
	
	TWeakObjectPtr<UInv_PlayerInventoryComponent> InventoryComponent;
	
	UFUNCTION()
	void ShowRecipes();
	
	UFUNCTION()
	void ShowDatabase();
	
	void DisableButton(UButton* Button);
};
 