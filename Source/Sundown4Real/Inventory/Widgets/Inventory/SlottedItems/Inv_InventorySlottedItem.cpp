// Fill out your copyright notice in the Description page of Project Settings.


#include "Inv_InventorySlottedItem.h"

#include "Components/Image.h"

void UInv_InventorySlottedItem::SetBackgroundBrush(const FSlateBrush& Brush) const
{
	Image_Background->SetBrush(Brush);
}