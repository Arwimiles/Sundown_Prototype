#pragma once

#include "RecipeEntryResultStruct.generated.h"

class UInv_InventoryItem;

USTRUCT()
struct FRecipeEntryResultStruct
{
	GENERATED_BODY()
	
	FRecipeEntryResultStruct() {}
	
	UPROPERTY()
	TArray<UInv_InventoryItem*> ItemsNeededForEntry;
	
	int32 TotalAmountOfItem{0};
};