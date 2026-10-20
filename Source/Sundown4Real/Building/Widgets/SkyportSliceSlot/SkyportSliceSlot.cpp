// Fill out your copyright notice in the Description page of Project Settings.


#include "SkyportSliceSlot.h"

#include "Components/Image.h"
#include "Components/TextBlock.h"

void USkyportSliceSlot::SetSliceLevel(FText Level)
{
	Text_SliceLevel->SetText(Level);
}

void USkyportSliceSlot::SetSliceName(FText SliceName)
{
	Text_SliceName->SetText(SliceName);
}

FReply USkyportSliceSlot::NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
	SkyportSliceSlotClicked.Broadcast(Index, InMouseEvent);
	// GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Yellow, FString::FromInt(Index));	
	return FReply::Handled();
}

void USkyportSliceSlot::SelectSlot()
{
	Image_Background->SetBrushFromTexture(Background_Selected);
}

void USkyportSliceSlot::UnselectSlot()
{
	Image_Background->SetBrushFromTexture(Background_UnSelected);
}
