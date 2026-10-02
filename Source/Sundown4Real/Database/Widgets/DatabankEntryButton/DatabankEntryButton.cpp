// Fill out your copyright notice in the Description page of Project Settings.


#include "DatabankEntryButton.h"

#include "Components/Image.h"
#include "Components/Spacer.h"
#include "Components/TextBlock.h"
#include "Database/Data Asset/DatabankDataAsset.h"

FReply UDatabankEntryButton::NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
	if (!DatabankDataAsset.IsValid()) return FReply::Handled();
	OnDatabankEntryButtonClicked.Broadcast(DatabankDataAsset.Get());
	bButtonSelected = true;
	Image_Background->SetBrushFromTexture(Background_Selected);
	
	return FReply::Handled();
}

void UDatabankEntryButton::SetButtonName(const FText& Name)
{
	Text_ButtonName->SetText(Name);
}

void UDatabankEntryButton::SetSpacer(int32 HierarchyLevel)
{
	FVector2D SpacerSize;
	SpacerSize.Y = 0;
	SpacerSize.X = (HierarchyLevel * SpacerLength) + Spacer_Hierarchy->GetSize().X;
	Spacer_Hierarchy->SetSize(SpacerSize);
}

void UDatabankEntryButton::SetDatabankDataAsset(UDatabankDataAsset* Asset)
{
	DatabankDataAsset = Asset;
}

void UDatabankEntryButton::UnselectButton()
{
	Image_Background->SetBrushFromTexture(Background_Unselected);
	bButtonSelected = false;
}

void UDatabankEntryButton::NativeOnMouseEnter(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
	Super::NativeOnMouseEnter(InGeometry, InMouseEvent);
	
	if (bButtonSelected == false)
	{
		Image_Background->SetBrushFromTexture(Background_Hovered);
	}
}

void UDatabankEntryButton::NativeOnMouseLeave(const FPointerEvent& InMouseEvent)
{
	Super::NativeOnMouseLeave(InMouseEvent);
	
	if (bButtonSelected == false)
	{
		Image_Background->SetBrushFromTexture(Background_Unselected);
	}
}

UDatabankDataAsset* UDatabankEntryButton::GetDatabankDataAsset()
{
	if (!DatabankDataAsset.IsValid()) return nullptr;
	return DatabankDataAsset.Get();
}
