// Fill out your copyright notice in the Description page of Project Settings.


#include "Inv_ItemDisplay.h"

#include "Components/Image.h"
#include "Components/TextBlock.h"

void UInv_ItemDisplay::SetImageIcon(UTexture2D* Image) const
{
	Image_Icon->SetBrushFromTexture(Image);
}

void UInv_ItemDisplay::SetItemName(const FText& ItemName) const
{
	Text_ItemName->SetText(ItemName);
}