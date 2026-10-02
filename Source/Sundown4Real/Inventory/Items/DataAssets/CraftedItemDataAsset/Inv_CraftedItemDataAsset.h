// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Inventory/Items/DataAssets/ItemDataAsset/Inv_ItemDataAsset.h"
#include "Inv_CraftedItemDataAsset.generated.h"

/**
 * 
 */
UCLASS()
class SUNDOWN4REAL_API UInv_CraftedItemDataAsset : public UInv_ItemDataAsset
{
	GENERATED_BODY()
	
public:
	
	UFUNCTION(BlueprintCallable, BlueprintPure)
	TMap<UInv_ItemDataAsset*, int32> GetRecipe() const { return Recipe; }

	UFUNCTION(BlueprintCallable, BlueprintPure)
	uint8 GetCraftingLevel() const { return CraftingLevel; }
	
private:
	
	UPROPERTY(EditAnywhere, Category = "Crafting")
	TMap<UInv_ItemDataAsset*, int32> Recipe;
	
	UPROPERTY(EditAnywhere, Category = "Crafting")
	uint8 CraftingLevel {0};
};