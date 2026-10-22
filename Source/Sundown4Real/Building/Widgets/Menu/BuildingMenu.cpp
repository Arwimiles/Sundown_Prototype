// Fill out your copyright notice in the Description page of Project Settings.


#include "BuildingMenu.h"

#include "Components/ScrollBox.h"
#include "Components/VerticalBox.h"
#include "Building/Widgets/SkyportBuilderButton/SkyportBuilderButton.h"
#include "Building/Widgets/BuildingSlot/BuildingMenuSlot.h"

void UBuildingMenu::NativeOnInitialized()
{
	Super::NativeOnInitialized();
	
	SetMenuType(Closed);
	CancelButton->SetVisibility(ESlateVisibility::Collapsed);
	ConfirmButton->SetVisibility(ESlateVisibility::Collapsed);
	DeconstructButton->SetVisibility(ESlateVisibility::Collapsed);
}

FReply UBuildingMenu::NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
	BuildingMenuMouseDown.Broadcast();
	return FReply::Handled();
}

FReply UBuildingMenu::NativeOnMouseButtonUp(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
	BuildingMenuMouseUp.Broadcast();
	return FReply::Handled();
}

void UBuildingMenu::AddWidgetToSkyportSliceVerticalBox(UUserWidget* Widget)
{
	VerticalBox_SkyportSlices->AddChild(Widget);
}

void UBuildingMenu::AddMenuSliceToMainScrollBox(UBuildingMenuSlot* SliceSlot)
{
	ScrollBox_MainSlices->AddChild(SliceSlot);
}

void UBuildingMenu::AddMenuSliceToBaseScrollBox(UBuildingMenuSlot* SliceSlot)
{
	ScrollBox_BaseSlices->AddChild(SliceSlot);
}

void UBuildingMenu::ClearSkyportSliceVerticalBox()
{
	VerticalBox_SkyportSlices->ClearChildren();
}

void UBuildingMenu::SetMenuType(ESliceMenuType MenuType)
{
	switch (MenuType)
	{
	case Main:
		ScrollBox_MainSlices->SetVisibility(ESlateVisibility::Visible);
		ScrollBox_BaseSlices->SetVisibility(ESlateVisibility::Collapsed);
		break;
	case Base:
		ScrollBox_MainSlices->SetVisibility(ESlateVisibility::Collapsed);
		ScrollBox_BaseSlices->SetVisibility(ESlateVisibility::Visible);
		break;
	case Closed:
		ScrollBox_MainSlices->SetVisibility(ESlateVisibility::Collapsed);
		ScrollBox_BaseSlices->SetVisibility(ESlateVisibility::Collapsed);
		break;
	}
}

void UBuildingMenu::SetCancelButtonVisibility(ESlateVisibility SlateVisibility)
{
	CancelButton->SetVisibility(SlateVisibility);
}

void UBuildingMenu::SetConfirmButtonVisibility(ESlateVisibility SlateVisibility)
{
	ConfirmButton->SetVisibility(SlateVisibility);
}

void UBuildingMenu::SetDeconstructButtonVisibility(ESlateVisibility SlateVisibility)
{
	DeconstructButton->SetVisibility(SlateVisibility);
}