// Fill out your copyright notice in the Description page of Project Settings.


#include "SliceItemDescription.h"

#include "Components/TextBlock.h"

void USliceItemDescription::SetSliceDescriptionStats(int32 Integrity, int32 Energy, int32 VisibilityStat)
{
	if (Integrity == 0)
	{
		Text_Integrity->SetVisibility(ESlateVisibility::Collapsed);
	}
	else
	{
		Text_Integrity->SetVisibility(ESlateVisibility::Visible);
		Text_Integrity->SetText(FText::FromString(FString("Integrity: ").Append(FString::FromInt(Integrity))));
	}
	if (VisibilityStat == 0)
	{
		Text_Visibility->SetVisibility(ESlateVisibility::Collapsed);
	}
	else
	{
		Text_Visibility->SetVisibility(ESlateVisibility::Visible);
		Text_Visibility->SetText(FText::FromString(FString("Visibility: ").Append(FString::FromInt(VisibilityStat))));
	}
	if (Energy == 0)
	{
		Text_Energy->SetVisibility(ESlateVisibility::Collapsed);
	}
	else
	{
		Text_Energy->SetVisibility(ESlateVisibility::Visible);
		Text_Energy->SetText(FText::FromString(FString("Energy: ").Append(FString::FromInt(Energy))));
	}
}