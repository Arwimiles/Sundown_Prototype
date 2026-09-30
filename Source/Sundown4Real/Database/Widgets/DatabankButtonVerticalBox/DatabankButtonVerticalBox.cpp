// Fill out your copyright notice in the Description page of Project Settings.


#include "DatabankButtonVerticalBox.h"

#include "AssetRegistry/AssetRegistryModule.h"
#include "Blueprint/WidgetTree.h"
#include "Database/Data Asset/DatabankDataAsset.h"
#include "Database/Widgets/DatabankButton/DatabankButton.h"

void UDatabankButtonVerticalBox::NativeOnInitialized()
{
	Super::NativeOnInitialized();
	
	PopulateDropDown();
}

void UDatabankButtonVerticalBox::PopulateDropDown()
{
	TArray<FAssetData> DatabankAssets;
	
	FARFilter Filter;
	Filter.ClassPaths.Add(UDatabankDataAsset::StaticClass()->GetClassPathName());
	
	FAssetRegistryModule::GetRegistry().GetAssets(Filter, DatabankAssets);
	
	for (auto DatabankData : DatabankAssets)
	{
		UDatabankDataAsset* DataBankDataAsset = Cast<UDatabankDataAsset>(DatabankData.GetAsset());
		if (!IsValid(DataBankDataAsset)) return;
		
		if (DataBankDataAsset->GetDatabankTag().MatchesTag(DatabankType) && DataBankDataAsset->GetIsDiscovered() == true)
		{
			UDatabankButton *DatabankButton = this->WidgetTree->ConstructWidget<UDatabankButton>(DatabankButtonClass, FName("DatabankButton"));
			check(DatabankButton);
			
			DatabankButton->SetButtonName(DataBankDataAsset->GetEntryName());
			VerticalBox_Collapsable->AddChild(DatabankButton);
		}
	}
}
