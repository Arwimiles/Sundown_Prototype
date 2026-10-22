// Fill out your copyright notice in the Description page of Project Settings.


#include "BuildingMenuSlot.h"

#include "Components/Image.h"
#include "Components/TextBlock.h"

FReply UBuildingMenuSlot::NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
	SliceSlotClicked.Broadcast(Index, InMouseEvent);
	return FReply::Handled();
}

void UBuildingMenuSlot::NativeOnMouseEnter(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
	SliceSlotHovered.Broadcast(Index);
}

void UBuildingMenuSlot::NativeOnMouseLeave(const FPointerEvent& InMouseEvent)
{
	SliceSlotUnhovered.Broadcast();	
}

void UBuildingMenuSlot::SetSliceImage(UTexture2D* Image)
{
	Image_Icon->SetBrushFromTexture(Image);
}

void UBuildingMenuSlot::SetSliceName(FText Text)
{
	Text_Name->SetText(Text);
}

void UBuildingMenuSlot::SetIndex(int IndexToSet)
{
	Index = IndexToSet;
}
