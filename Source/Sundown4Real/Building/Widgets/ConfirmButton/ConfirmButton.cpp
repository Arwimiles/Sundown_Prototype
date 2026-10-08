// Fill out your copyright notice in the Description page of Project Settings.


#include "ConfirmButton.h"

FReply UConfirmButton::NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
	ConfirmButtonClicked.Broadcast(InMouseEvent);
	return FReply::Handled();
}
