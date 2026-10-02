// Fill out your copyright notice in the Description page of Project Settings.


#include "CollapsableVerticalBox.h"

#include "Components/VerticalBox.h"
#include "Database/Data Asset/DatabankDataAsset.h"
#include "Database/Widgets/DatabankDisplay/DatabankDisplay.h"
#include "Database/Widgets/DatabankEntryButton/DatabankEntryButton.h"
#include "Database/Widgets/DatabaseMenu/DatabaseMenu.h"
#include "Database/Widgets/NewButton/NewButtonComeOnPlease.h"
#include "Scanning/Component/DiscoverabilityComponent.h"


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
	
	UDatabankDataAsset* DataAsset = Button->GetDatabankDataAsset();
	if (!IsValid(DataAsset)) return;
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
	
	for (auto& Button : DatabankEntryButtons)
	{
		UDatabankDataAsset* DataAsset = Button->GetDatabankDataAsset();
		if (!IsValid(DataAsset))
		{
			Button->SetVisibility(ESlateVisibility::Collapsed);
			continue;
		}
		
		if (DataAsset->GetIsDiscoveredByDefault() == true)
		{
			Button->SetVisibility(ESlateVisibility::Visible);
			continue;
		}

		if ((DatabaseMenuReference->GetDiscoverabilityComponent()->IsDatabankEntryDiscovered(DataAsset) == true)) 
		{
			Button->SetVisibility(ESlateVisibility::Visible);
		}
	}
	
	bIsCollapsed = false;
}

void UCollapsableVerticalBox::CollapseVerticalBox()
{
	Button_Collapse->OnCollapsed();
	VerticalBox_Collapsable->SetVisibility(ESlateVisibility::Collapsed);
	
	for (auto& Button : DatabankEntryButtons)
	{
		Button->SetVisibility(ESlateVisibility::Collapsed);
	}
	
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

void UCollapsableVerticalBox::RefreshListVisibility()
{
	if (DoesListContainButtons() == false)
	{
		VerticalBox_Overall->SetVisibility(ESlateVisibility::Collapsed);
	}
	else
	{
		VerticalBox_Overall->SetVisibility(ESlateVisibility::Visible);
	}
	
	for (auto& ChildVerticalBox : ChildVerticalBoxes)
	{
		ChildVerticalBox->RefreshListVisibility();
	}
}

bool UCollapsableVerticalBox::DoesListContainButtons()
{
	for (auto& ChildVerticalBox : ChildVerticalBoxes)
	{
		bool bContainsButtons = ChildVerticalBox->DoesListContainButtons();
		if (bContainsButtons == true) return true;
	}
	
	for (auto& Button : DatabankEntryButtons)
	{
		UDatabankDataAsset* DataAsset = Button->GetDatabankDataAsset();
		if (!IsValid(DataAsset)) continue;
		
		if (DataAsset->GetIsDiscoveredByDefault() == true) return true; 
		
		if (DatabaseMenuReference->GetDiscoverabilityComponent()->IsDatabankEntryDiscovered(DataAsset) == true) return true;
	}
	
	return false;
}