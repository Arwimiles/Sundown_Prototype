// Fill out your copyright notice in the Description page of Project Settings.


#include "DatabaseMenu.h"

#include "Components/ScrollBox.h"
#include "Database/Data Asset/DatabankDataAsset.h"
#include "Database/Widgets/NewButton/NewButtonComeOnPlease.h"
#include "Database/Widgets/CollapsableVerticalBox/CollapsableVerticalBox.h"
#include "Database/Structs/DatabankStruct/DatabankStruct.h"
#include "Database/Widgets/DatabankEntryButton/DatabankEntryButton.h"
#include "Scanning/Component/DiscoverabilityComponent.h"

void UDatabaseMenu::NativeOnInitialized()
{
	Super::NativeOnInitialized();
	
	DiscoverabilityComponentReference = Cast<UDiscoverabilityComponent>(GetOwningPlayer()->GetComponentByClass(UDiscoverabilityComponent::StaticClass()));
	if (!DiscoverabilityComponentReference.IsValid()) return;
	
	for (auto& ExpandableList : ExpandableLists)
	{
		const FDatabankStruct& DatabankStruct = ExpandableList.Get();
		
		UCollapsableVerticalBox* VerticalBox = CreateWidget<UCollapsableVerticalBox>(GetOwningPlayer(), CollapsableVerticalBoxClass);
		VerticalBox->SetCollapseButtonName(DatabankStruct.GetName());
		VerticalBox->SetHierarchyLevel(0);
		ScrollBox_Parent->AddChild(VerticalBox);
		ChildVerticalBoxes.Add(VerticalBox);
		
		for (auto& DataAsset : DatabankStruct.GetExpandableButtons())
		{
			UDatabankEntryButton* Button = CreateWidget<UDatabankEntryButton>(GetOwningPlayer(), DatabankButtonClass);
			Button->SetButtonName(DataAsset->GetEntryName());
			VerticalBox->AddDatabankEntryButton(Button);
		}

		for (auto& List : DatabankStruct.GetExpandableLists())
		{
			PopulateList(VerticalBox, List.Get());
		}
		
		RefreshDatabankMenu();
	}
}

void UDatabaseMenu::UnselectButtons()
{
	for (auto& VerticalBox : ChildVerticalBoxes)
	{
		VerticalBox->UnselectButtons();
	}
}

UDiscoverabilityComponent* UDatabaseMenu::GetDiscoverabilityComponent() const
{
	if (!DiscoverabilityComponentReference.IsValid()) return nullptr;
	return DiscoverabilityComponentReference.Get();
}

void UDatabaseMenu::PopulateList(UCollapsableVerticalBox* ParentVerticalBox, const FDatabankStruct& DatabankStruct)
{
	// Create vertical box for the list and add it to parent vertical box
	
	UCollapsableVerticalBox* VerticalBox = CreateWidget<UCollapsableVerticalBox>(GetOwningPlayer(), CollapsableVerticalBoxClass);
	VerticalBox->SetCollapseButtonName(DatabankStruct.GetName());
	VerticalBox->SetDatabaseMenu(this);
	ParentVerticalBox->AddChildVerticalBox(VerticalBox);
	
	for (auto& DataAsset : DatabankStruct.GetExpandableButtons())
	{
		UDatabankEntryButton* Button = CreateWidget<UDatabankEntryButton>(GetOwningPlayer(), DatabankButtonClass);
		Button->SetButtonName(DataAsset->GetEntryName());
		Button->SetDatabankDataAsset(DataAsset);
		VerticalBox->AddDatabankEntryButton(Button);
	}

	for (auto& List : DatabankStruct.GetExpandableLists())
	{
		PopulateList(VerticalBox, List.Get());
	}
}

void UDatabaseMenu::RefreshDatabankMenu()
{
	for (auto& VerticalBox : ChildVerticalBoxes)
	{
		VerticalBox->RefreshListVisibility();
		VerticalBox->CollapseVerticalBoxWithChildren();
	}
}
