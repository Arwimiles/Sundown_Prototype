// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Database/Widgets/CollapsableVerticalBox/CollapsableVerticalBox.h"
#include "DatabankButtonVerticalBox.generated.h"

class UDatabankButton;

UCLASS()
class SUNDOWN4REAL_API UDatabankButtonVerticalBox : public UCollapsableVerticalBox
{
	GENERATED_BODY()
	
public:
	
	virtual void NativeOnInitialized() override;
	
private:
	
	// TODO: void PopulateDropDown(TArray<UDatabankDataAsset*> DataBankAssets);
	void PopulateDropDown();

	UPROPERTY(EditAnywhere, Category = "Inventory", meta = (Categories="Databank"))
	FGameplayTag DatabankType;
	
	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<UDatabankButton> DatabankButtonClass;
};
