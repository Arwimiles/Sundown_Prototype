// Fill out your copyright notice in the Description page of Project Settings.


#include "DatabaseMenu.h"

#include "Database/Data Asset/DatabankDataAsset.h"
#include "Database/Widgets/NewButton/NewButtonComeOnPlease.h"
#include "Database/Widgets/CollapsableVerticalBox/CollapsableVerticalBox.h"
#include "Database/Structs/DatabankStruct/DatabankStruct.h"

void UDatabaseMenu::NativeOnInitialized()
{
	Super::NativeOnInitialized();
	
	for (auto& List : ExpandableLists)
	{
		PopulateList(VerticalBox_Parent, List.Get());
	}
}

void UDatabaseMenu::PopulateList(UCollapsableVerticalBox* ParentVerticalBox, const FDatabankStruct& DatabankStruct)
{
	// Create vertical box for the list and add it to parent vertical box
	
	UCollapsableVerticalBox* VerticalBox = CreateWidget<UCollapsableVerticalBox>(GetOwningPlayer(), CollapsableVerticalBoxClass);
	VerticalBox->SetCollapseButtonName(DatabankStruct.GetName());
	ParentVerticalBox->AddChildVerticalBox(VerticalBox);
	
	for (auto& DataAsset : DatabankStruct.GetExpandableButtons())
	{
		UNewButtonComeOnPlease* Button = CreateWidget<UNewButtonComeOnPlease>(GetOwningPlayer(), DatabankButtonClass);
		Button->SetButtonName(DataAsset->GetEntryName());
		VerticalBox->AddDatabankEntryButton(Button);
	}

	for (auto& List : DatabankStruct.GetExpandableLists())
	{
		
		PopulateList(VerticalBox, List.Get());
	}
}
