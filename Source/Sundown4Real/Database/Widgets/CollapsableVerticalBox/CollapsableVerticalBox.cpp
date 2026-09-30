// Fill out your copyright notice in the Description page of Project Settings.


#include "CollapsableVerticalBox.h"

#include "Components/VerticalBox.h"
#include "Database/Widgets/DatabankDisplay/DatabankDisplay.h"
#include "Database/Widgets/DatabankEntryButton/DatabankEntryButton.h"
#include "Database/Widgets/DatabaseMenu/DatabaseMenu.h"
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

void UCollapsableVerticalBox::SetHierarchyLevel(int32 Level)
{
	Hierarchy_Level = Level;
	Button_Collapse->SetSpacer(Hierarchy_Level);
}

void UCollapsableVerticalBox::SetDatabaseMenu(UDatabaseMenu* DatabaseMenu)
{
	DatabaseMenuReference = DatabaseMenu;
}

void UCollapsableVerticalBox::AddChildVerticalBox(UCollapsableVerticalBox* VerticalBox)
{
	VerticalBox->SetHierarchyLevel(Hierarchy_Level + 1);
	ChildVerticalBoxes.Add(VerticalBox);
	VerticalBox_Collapsable->AddChild(VerticalBox);
}

void UCollapsableVerticalBox::AddDatabankEntryButton(UDatabankEntryButton* Button)
{
	Button->SetSpacer(Hierarchy_Level);
	Button->OnDatabankEntryButtonClicked.AddDynamic(this, &ThisClass::OnDatabaseEntryButtonClicked);
	DatabankEntryButtons.Add(Button);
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

void UCollapsableVerticalBox::OnDatabaseEntryButtonClicked(UDatabankDataAsset* DataAsset)
{
	DatabaseMenuReference->GetDatabankDisplay()->SetDatabankDisplay(DataAsset);
	DatabaseMenuReference->UnselectButtons();
}

void UCollapsableVerticalBox::ExpandVerticalBox()
{
	Button_Collapse->OnExpanded();
	VerticalBox_Collapsable->SetVisibility(ESlateVisibility::Visible);
	bIsCollapsed = false;
}

void UCollapsableVerticalBox::CollapseVerticalBox()
{
	Button_Collapse->OnCollapsed();
	VerticalBox_Collapsable->SetVisibility(ESlateVisibility::Collapsed);
	bIsCollapsed = true;
}

void UCollapsableVerticalBox::CollapseVerticalBoxWithChildren()
{
	for (auto& ChildVerticalBox : ChildVerticalBoxes)
	{
		ChildVerticalBox->CollapseVerticalBoxWithChildren();
	}
	
	CollapseVerticalBox();
}

void UCollapsableVerticalBox::UnselectButtons()
{
	for (auto& Button : DatabankEntryButtons)
	{
		Button->UnselectButton();
	}
	
	for (auto& VerticalBox : ChildVerticalBoxes)
	{
		VerticalBox->UnselectButtons();
	}
}

