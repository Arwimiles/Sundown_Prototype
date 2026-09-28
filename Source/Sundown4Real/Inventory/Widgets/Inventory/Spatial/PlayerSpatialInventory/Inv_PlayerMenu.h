// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Inventory/Widgets/Inventory/Spatial/SpatialInventory/Inv_SpatialInventory.h"
#include "Inv_PlayerMenu.generated.h"


class UInv_ToolCustomizerMenu;
class UInv_SuitCustomizerMenu;

UCLASS()
class SUNDOWN4REAL_API UInv_PlayerMenu : public UInv_SpatialInventory
{
	GENERATED_BODY()
	
private:
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UInv_SuitCustomizerMenu> SuitCustomizerMenu;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UInv_ToolCustomizerMenu> ToolCustomizerMenu;
	
};
 