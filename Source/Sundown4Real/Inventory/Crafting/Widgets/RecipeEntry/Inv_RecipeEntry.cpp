// Fill out your copyright notice in the Description page of Project Settings.


#include "Inv_RecipeEntry.h"

#include "Components/TextBlock.h"

void UInv_RecipeEntry::SetQuantity(const int32 AmountOfItem, const int32 AmountOfItemNeeded) const
{
	FString Quantity = FString::FromInt(AmountOfItem) + FString("/") + FString::FromInt(AmountOfItemNeeded);
	
	Text_ItemQuantity->SetText(FText::FromString(Quantity));
	
	if (AmountOfItem < AmountOfItemNeeded) Text_ItemQuantity->SetColorAndOpacity(NotEnoughItemColor);
}