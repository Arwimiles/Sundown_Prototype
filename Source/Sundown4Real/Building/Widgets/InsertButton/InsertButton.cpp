// Fill out your copyright notice in the Description page of Project Settings.


#include "InsertButton.h"

#include "Components/Image.h"


FReply UInsertButton::NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
	InsertButtonClicked.Broadcast(IndexOfAbove, InMouseEvent);
	// GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Yellow, FString::FromInt(IndexOfAbove));	
	return FReply::Handled();
}

void UInsertButton::SelectButton()
{
	Image_InsertButton->SetBrushFromTexture(InsertButton_Selected);
}

void UInsertButton::UnselectButton()
{
	Image_InsertButton->SetBrushFromTexture(InsertButton_UnSelected);
}