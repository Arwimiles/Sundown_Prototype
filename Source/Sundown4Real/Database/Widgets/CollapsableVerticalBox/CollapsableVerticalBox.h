// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "Components/VerticalBox.h"
#include "CollapsableVerticalBox.generated.h"

class UDatabankButton;
class UDatabankDataAsset;

UCLASS()
class SUNDOWN4REAL_API UCollapsableVerticalBox : public UUserWidget
{
	GENERATED_BODY()
	
public:
	
	virtual void NativeOnInitialized() override;
	
	UFUNCTION()
	void CollapseVerticalBox();
	
protected:
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UVerticalBox> VerticalBox_Collapsable;

private:
	
	UPROPERTY(EditAnywhere, Category = "Inventory")
	FText Name;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UVerticalBox> VerticalBox_Overall;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UDatabankButton> Button_Collapse;
};
