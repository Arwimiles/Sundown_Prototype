// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Inv_RecipeEntry.generated.h"

class UTextBlock;
class UImage;
/**
 * 
 */
UCLASS()
class SUNDOWN4REAL_API UInv_RecipeEntry : public UUserWidget
{
	GENERATED_BODY()
	
public:
	
	void SetQuantity(int32 AmountOfItem, int32 AmountOfItemNeeded) const;
	void SetImageIcon(UTexture2D* Image) const;
	void SetItemName(const FText& ItemName) const;
	
private:
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UImage> Image_Icon;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> Text_ItemName;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> Text_ItemQuantity;
	
	UPROPERTY(EditDefaultsOnly)
	FSlateColor NotEnoughItemColor;
};