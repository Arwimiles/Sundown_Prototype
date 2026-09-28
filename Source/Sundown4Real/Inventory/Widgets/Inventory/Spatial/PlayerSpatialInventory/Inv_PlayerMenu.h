// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Inventory/Widgets/Inventory/Spatial/SpatialInventory/Inv_SpatialInventory.h"
#include "Inv_PlayerMenu.generated.h"


class UImage;
class UInv_CraftingList;
class UInv_ToolCustomizerMenu;
class UInv_SuitCustomizerMenu;

UCLASS()
class SUNDOWN4REAL_API UInv_PlayerMenu : public UInv_SpatialInventory
{
	GENERATED_BODY()
	
public:
	
	UInv_SuitCustomizerMenu* GetSuitCustomizerMenu() { return SuitCustomizerMenu; }
	UInv_ToolCustomizerMenu* GetToolCustomizerMenu() { return ToolCustomizerMenu; }
	UInv_CraftingList* GetCraftingMenu() { return CraftingMenu; }
	UImage* GetImageBackground() { return ImageBackground; }
	
private:
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UImage> ImageBackground;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UInv_SuitCustomizerMenu> SuitCustomizerMenu;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UInv_ToolCustomizerMenu> ToolCustomizerMenu;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UInv_CraftingList> CraftingMenu;
	
};
 