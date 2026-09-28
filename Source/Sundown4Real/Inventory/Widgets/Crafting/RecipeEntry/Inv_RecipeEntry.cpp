// Fill out your copyright notice in the Description page of Project Settings.


#include "Inv_RecipeEntry.h"

#include "Components/Image.h"
#include "Components/TextBlock.h"

void UInv_RecipeEntry::SetQuantity(const int32 AmountOfItem, const int32 AmountOfItemNeeded) const
{
	FString Quantity = FString::FromInt(AmountOfItem) + FString("/") + FString::FromInt(AmountOfItemNeeded);
	
	Text_ItemQuantity->SetText(FText::FromString(Quantity));
	
	if (AmountOfItem < AmountOfItemNeeded) Text_ItemQuantity->SetColorAndOpacity(NotEnoughItemColor);
}

void UInv_RecipeEntry::SetImageIcon(UTexture2D* Image) const
{
	Image_Icon->SetBrushFromTexture(Image);
}

void UInv_RecipeEntry::SetItemName(const FText& ItemName) const
{
	Text_ItemName->SetText(ItemName);
}