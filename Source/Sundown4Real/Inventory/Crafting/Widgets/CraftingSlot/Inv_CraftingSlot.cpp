// Fill out your copyright notice in the Description page of Project Settings.


#include "Inv_CraftingSlot.h"

#include "Components/Image.h"

FReply UInv_CraftingSlot::NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
	OnCraftingItemClicked.Broadcast(ListIndex, InMouseEvent);
	return FReply::Handled();
}

void UInv_CraftingSlot::NativeOnMouseEnter(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
	OnCraftingItemHovered.Broadcast(ListIndex);
}

void UInv_CraftingSlot::NativeOnMouseLeave(const FPointerEvent& InMouseEvent)
{
	Super::NativeOnMouseLeave(InMouseEvent);
}

void UInv_CraftingSlot::SetImageIcon(UTexture2D* Image) const
{
	Image_Icon->SetBrushFromTexture(Image);
}

void UInv_CraftingSlot::SetListIndex(int32 Index)
{
	ListIndex = Index;
}