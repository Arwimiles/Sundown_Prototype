// Fill out your copyright notice in the Description page of Project Settings.


#include "NewButtonComeOnPlease.h"

#include "Components/Image.h"
#include "Components/TextBlock.h"

FReply UNewButtonComeOnPlease::NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
	OnCollapseButtonClicked.Broadcast();
	
	return FReply::Handled();
}

void UNewButtonComeOnPlease::SetButtonName(FText Name)
{
	Text_ButtonName->SetText(Name);
}

void UNewButtonComeOnPlease::SetCollapsed()
{
	if (!IsValid(ArrowRight)) return;
	
	Image_Arrow->SetBrushFromTexture(ArrowRight);
}

void UNewButtonComeOnPlease::SetExpanded()
{
	if (!IsValid(ArrowDown)) return;
	
	Image_Arrow->SetBrushFromTexture(ArrowDown);
}
