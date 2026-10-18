// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Inventory/Crafting/Widgets/CraftingItemDescription/Inv_CraftingItemDescription.h"
#include "SliceItemDescription.generated.h"

class UTextBlock;

UCLASS()
class SUNDOWN4REAL_API USliceItemDescription : public UInv_CraftingItemDescription
{
	GENERATED_BODY()
	
public:
	
	void SetSliceDescriptionStats(int32 Integrity, int32 Energy, int32 VisibilityStat);
	
private:
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> Text_Integrity;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> Text_Visibility;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> Text_Energy;

};
