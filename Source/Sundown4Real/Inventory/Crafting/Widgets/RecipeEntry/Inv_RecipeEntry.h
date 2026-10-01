// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Inventory/Crafting/Widgets/Inv_ItemDisplay.h"
#include "Inv_RecipeEntry.generated.h"

class UTextBlock;
class UImage;

UCLASS()
class SUNDOWN4REAL_API UInv_RecipeEntry : public UInv_ItemDisplay
{
	GENERATED_BODY()
	
public:
	
	void SetQuantity(int32 AmountOfItem, int32 AmountOfItemNeeded) const;

private:
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> Text_ItemQuantity;
	
	UPROPERTY(EditDefaultsOnly)
	FSlateColor NotEnoughItemColor;
};