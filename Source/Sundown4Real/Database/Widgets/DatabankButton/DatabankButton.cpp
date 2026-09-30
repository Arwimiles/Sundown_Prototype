// Fill out your copyright notice in the Description page of Project Settings.


#include "DatabankButton.h"

#include "Components/TextBlock.h"

void UDatabankButton::SetButtonName(FText Name)
{
	Button_Name->SetText(Name);
}
