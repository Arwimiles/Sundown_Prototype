// Fill out your copyright notice in the Description page of Project Settings.


#include "SliceMenuSlot.h"

#include "Components/Image.h"
#include "Components/TextBlock.h"

FReply USliceMenuSlot::NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
	SliceSlotClicked.Broadcast(Index, InMouseEvent);
	return FReply::Handled();
}

void USliceMenuSlot::SetSliceImage(UTexture2D* Image)
{
	Image_Icon->SetBrushFromTexture(Image);
}

void USliceMenuSlot::SetSliceName(FText Text)
{
	Text_Name->SetText(Text);
}

void USliceMenuSlot::SetIndex(int IndexToSet)
{
	Index = IndexToSet;
}
