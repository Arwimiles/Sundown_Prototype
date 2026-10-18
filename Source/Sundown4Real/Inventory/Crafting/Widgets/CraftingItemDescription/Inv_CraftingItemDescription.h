// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Inventory/Widgets/ItemDescription/ItemDescription/Inv_ItemDescription.h"
#include "Inv_CraftingItemDescription.generated.h"

struct FRecipeEntryResultStruct;
class UInv_ItemDataAsset;
class UInv_RecipeEntry;
class UImage;
class UHorizontalBox;
/**
 * 
 */
UCLASS()
class SUNDOWN4REAL_API UInv_CraftingItemDescription : public UInv_ItemDescription
{
	GENERATED_BODY()
	
public:
	
	void AssimilateRecipe(TMap<UInv_ItemDataAsset*, int32> Recipe, TArray<FRecipeEntryResultStruct> RecipeEntryResultStructs);
	
private:
	
	void CreateRecipeEntry(int32 AmountOfItem, int32 AmountOfItemNeeded, FText ItemName, UTexture2D* ItemImage);

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UHorizontalBox> RecipeHorizontalBox;
	
	UPROPERTY(EditAnywhere, Category = "Crafting")
	TSubclassOf<UInv_RecipeEntry> RecipeEntryClass;
};