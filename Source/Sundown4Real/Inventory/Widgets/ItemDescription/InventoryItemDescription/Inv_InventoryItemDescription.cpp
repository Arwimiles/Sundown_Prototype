// Fill out your copyright notice in the Description page of Project Settings.


#include "Inv_InventoryItemDescription.h"

#include "Inventory/Widgets/ItemDescription/DescriptionInput/Inv_DescriptionInput.h"

void UInv_InventoryItemDescription::AddInputWidget(EInv_InputType InputType)
{
	UInv_DescriptionInput* DescriptionInput = CreateWidget<UInv_DescriptionInput>(GetOwningPlayer(), DescriptionInputClass);
	DescriptionInput->SetInputDisplay(InputType);
	Inputs_VerticalBox.Get()->AddChild(DescriptionInput);
}

void UInv_InventoryItemDescription::ClearInputWidgets()
{
	Inputs_VerticalBox->ClearChildren();
}
