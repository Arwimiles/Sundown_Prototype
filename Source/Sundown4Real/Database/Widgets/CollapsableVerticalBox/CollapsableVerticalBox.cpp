// Fill out your copyright notice in the Description page of Project Settings.


#include "CollapsableVerticalBox.h"

#include "Database/Widgets/DatabankButton/DatabankButton.h"

void UCollapsableVerticalBox::NativeOnInitialized()
{
	Super::NativeOnInitialized();
	
	Button_Collapse->OnClicked.AddDynamic(this, &ThisClass::CollapseVerticalBox);
	Button_Collapse->SetButtonName(Name);
}

void UCollapsableVerticalBox::CollapseVerticalBox()
{
	VerticalBox_Collapsable->SetVisibility(ESlateVisibility::Collapsed);
}

