// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "CollapsableVerticalBox.generated.h"

class UNewButtonComeOnPlease;
class UVerticalBox;

UCLASS()
class SUNDOWN4REAL_API UCollapsableVerticalBox : public UUserWidget
{
	GENERATED_BODY()
	

public:
	
	virtual void NativeOnInitialized() override;
	
	void SetCollapseButtonName(FText Name);
	void AddChildVerticalBox(UCollapsableVerticalBox* VerticalBox);
	void AddDatabankEntryButton(UNewButtonComeOnPlease* Button);
	
	UFUNCTION()
	void ToggleCollapse();
	
	void ExpandVerticalBox();
	void CollapseVerticalBox();

private:
	
	bool bIsCollapsed;
	
	UPROPERTY()
	TArray<TObjectPtr<UCollapsableVerticalBox>> ChildVerticalBoxes;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UVerticalBox> VerticalBox_Collapsable;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UVerticalBox> VerticalBox_Overall;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UNewButtonComeOnPlease> Button_Collapse;
};