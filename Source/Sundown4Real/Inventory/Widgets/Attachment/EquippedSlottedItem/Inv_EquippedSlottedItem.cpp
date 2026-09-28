// Fill out your copyright notice in the Description page of Project Settings.


#include "Inv_EquippedSlottedItem.h"

FReply UInv_EquippedSlottedItem::NativeOnMouseButtonUp(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
	OnEquippedSlottedItemMouseUp.Broadcast(this, InMouseEvent);
	return FReply::Handled();
}
