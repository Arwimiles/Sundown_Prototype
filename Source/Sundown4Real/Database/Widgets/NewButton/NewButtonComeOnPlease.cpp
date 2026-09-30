// Fill out your copyright notice in the Description page of Project Settings.


#include "NewButtonComeOnPlease.h"

#include "Components/Image.h"
#include "Components/Spacer.h"
#include "Components/TextBlock.h"

FReply UNewButtonComeOnPlease::NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
	OnCollapseButtonClicked.Broadcast();
	
	return FReply::Handled();
}

void UNewButtonComeOnPlease::SetButtonName(const FText& Name)
{
	Text_ButtonName->SetText(Name);
}

void UNewButtonComeOnPlease::SetSpacer(int32 HierarchyLevel)
{
	FVector2D SpacerSize;
	SpacerSize.Y = 0;
	SpacerSize.X = (HierarchyLevel * SpacerLength) + Spacer_Hierarchy->GetSize().X;
	Spacer_Hierarchy->SetSize(SpacerSize);
}

void UNewButtonComeOnPlease::OnCollapsed()
{
	if (!IsValid(ArrowRight)) return;
	
	Image_Arrow->SetBrushFromTexture(ArrowRight);
}

void UNewButtonComeOnPlease::OnExpanded()
{
	if (!IsValid(ArrowDown)) return;
	
	Image_Arrow->SetBrushFromTexture(ArrowDown);
}

void UNewButtonComeOnPlease::NativeOnMouseEnter(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
	Super::NativeOnMouseEnter(InGeometry, InMouseEvent);
	
	Image_Background->SetBrushFromTexture(Background_Hovered);
}

void UNewButtonComeOnPlease::NativeOnMouseLeave(const FPointerEvent& InMouseEvent)
{
	Super::NativeOnMouseLeave(InMouseEvent);
	
	Image_Background->SetBrushFromTexture(Background_Unhovered);

}