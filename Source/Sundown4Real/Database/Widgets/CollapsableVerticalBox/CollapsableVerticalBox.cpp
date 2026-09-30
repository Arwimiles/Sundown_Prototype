// Fill out your copyright notice in the Description page of Project Settings.


#include "CollapsableVerticalBox.h"

#include "Components/VerticalBox.h"
#include "Database/Widgets/NewButton/NewButtonComeOnPlease.h"


void UCollapsableVerticalBox::NativeOnInitialized()
{
	Super::NativeOnInitialized();
	
	Button_Collapse->OnCollapseButtonClicked.AddDynamic(this, &ThisClass::ToggleCollapse);
}

void UCollapsableVerticalBox::SetCollapseButtonName(FText Name)
{
	Button_Collapse->SetButtonName(Name);
}

void UCollapsableVerticalBox::AddChildVerticalBox(UCollapsableVerticalBox* VerticalBox)
{
	ChildVerticalBoxes.Add(VerticalBox);
	VerticalBox_Collapsable->AddChild(VerticalBox);
}

void UCollapsableVerticalBox::AddDatabankEntryButton(UNewButtonComeOnPlease* Button)
{
	VerticalBox_Collapsable->AddChild(Button);
}

void UCollapsableVerticalBox::ToggleCollapse()
{
	if (bIsCollapsed)
	{
		ExpandVerticalBox();
	}
	else
	{
		CollapseVerticalBox();
	}
}

void UCollapsableVerticalBox::ExpandVerticalBox()
{
	VerticalBox_Collapsable->SetVisibility(ESlateVisibility::Visible);
	bIsCollapsed = false;
}

void UCollapsableVerticalBox::CollapseVerticalBox()
{
	for (auto& ChildVerticalBox : ChildVerticalBoxes)
	{
		ChildVerticalBox->CollapseVerticalBox();
	}
	
	VerticalBox_Collapsable->SetVisibility(ESlateVisibility::Collapsed);
	bIsCollapsed = true;
}