// Fill out your copyright notice in the Description page of Project Settings.


#include "DatabankDisplay.h"

#include "Components/Image.h"
#include "Components/TextBlock.h"
#include "Database/Data Asset/DatabankDataAsset.h"

void UDatabankDisplay::NativeOnInitialized()
{
	Super::NativeOnInitialized();
	
	Image_Display->SetVisibility(ESlateVisibility::Collapsed);
	Text_Name->SetText(FText::GetEmpty());
	Text_Description->SetText(FText::GetEmpty());
	
}

void UDatabankDisplay::SetDatabankDisplay(const UDatabankDataAsset* DatabankDataAsset) const
{
	Text_Name->SetText(DatabankDataAsset->GetEntryName());
	Text_Description->SetText(DatabankDataAsset->GetDescription());
	
	if (DatabankDataAsset->GetImage())
	{
		Image_Display->SetBrushFromTexture(DatabankDataAsset->GetImage());
		Image_Display->SetVisibility(ESlateVisibility::Visible);
	}
	else
	{
		Image_Display->SetVisibility(ESlateVisibility::Collapsed);
	}
}
