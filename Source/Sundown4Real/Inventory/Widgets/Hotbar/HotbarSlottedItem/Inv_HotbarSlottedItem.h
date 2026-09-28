// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Inventory/Widgets/Inventory/SlottedItems/Inv_SlottedItem.h"
#include "Inv_HotbarSlottedItem.generated.h"

/**
 * 
 */
UCLASS()
class SUNDOWN4REAL_API UInv_HotbarSlottedItem : public UInv_SlottedItem
{
	GENERATED_BODY()
	
public:
	
	int32 GetHotbarIndex() const { return HotbarIndex; }
	void SetHotbarIndex(const int32 Index) { HotbarIndex = Index; }
	
private:
	
	int32 HotbarIndex;

};
