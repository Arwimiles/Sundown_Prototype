// Fill out your copyright notice in the Description page of Project Settings.


#include "CancelButton.h"

FReply UCancelButton::NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
	CancelButonClicked.Broadcast(InMouseEvent);
	return FReply::Handled();
}
