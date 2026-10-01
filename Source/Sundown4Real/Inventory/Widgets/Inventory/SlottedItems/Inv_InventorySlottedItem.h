// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Inv_SlottedItem.h"
#include "Inv_InventorySlottedItem.generated.h"

class UImage;

UCLASS()
class SUNDOWN4REAL_API UInv_InventorySlottedItem : public UInv_SlottedItem
{
	GENERATED_BODY()
	
public:
	
	void SetBackgroundBrush(const FSlateBrush& Brush) const;
	FLinearColor GetBackgroundColor() const { return BackgroundColor; }
	float GetBackgroundPadding() const { return BackgroundPadding; }

private:
	
	UPROPERTY(EditAnywhere, Category = "Inventory")
	float BackgroundPadding;
	
	UPROPERTY(EditAnywhere, Category = "Inventory")
	FLinearColor BackgroundColor;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UImage> Image_Background;
	
};
