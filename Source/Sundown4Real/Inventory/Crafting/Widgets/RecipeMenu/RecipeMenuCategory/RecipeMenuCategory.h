// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "RecipeMenuCategory.generated.h"


class UInv_RecipeMenu;
class URecipeMenuItemSlot;
class UWrapBox;
class UInv_CraftedItemDataAsset;
class UTextBlock;

UCLASS()
class SUNDOWN4REAL_API URecipeMenuCategory : public UUserWidget
{
	GENERATED_BODY()
	
public:
	
	void SetCategoryName(FText* Name);
	URecipeMenuItemSlot* AddBlueprint(UInv_CraftedItemDataAsset* ItemDataAsset);
	
private:
	
	UPROPERTY(EditAnywhere, Category = "Inventory")
	TSubclassOf<URecipeMenuItemSlot> RecipeMenuItemSlotClass;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> Text_CategoryName;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UWrapBox> WrapBox_Items;
	
};
