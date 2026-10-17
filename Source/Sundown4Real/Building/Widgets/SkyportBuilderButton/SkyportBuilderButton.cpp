// Fill out your copyright notice in the Description page of Project Settings.


#include "SkyportBuilderButton.h"

FReply USkyportBuilderButton::NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
	SkyportButtonClicked.Broadcast(InMouseEvent);
	return FReply::Handled();
}
