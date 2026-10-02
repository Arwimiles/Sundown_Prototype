// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "CollapsableVerticalBox.generated.h"

class UDatabaseMenu;
class UDatabankDataAsset;
class UDatabankEntryButton;
class UNewButtonComeOnPlease;
class UVerticalBox;

UCLASS()
class SUNDOWN4REAL_API UCollapsableVerticalBox : public UUserWidget
{
	GENERATED_BODY()
	

public:
	
	virtual void NativeOnInitialized() override;
	
	void SetCollapseButtonName(FText Name);
	void SetHierarchyLevel(int32 Level);
	void SetDatabaseMenu(UDatabaseMenu* DatabaseMenu);
	void AddChildVerticalBox(UCollapsableVerticalBox* VerticalBox);
	void AddDatabankEntryButton(UDatabankEntryButton* Button);
	void UnselectButtons();
	
	UFUNCTION()
	void ToggleCollapse();
	
	UFUNCTION()
	void OnDatabaseEntryButtonClicked(UDatabankDataAsset* DataAsset);
	
	void ExpandVerticalBox();
	void CollapseVerticalBox();
	void CollapseVerticalBoxWithChildren();
	
	void RefreshListVisibility();
	bool DoesListContainButtons();

private:
	
	bool bIsCollapsed;
	
	int32 Hierarchy_Level;
	
	TWeakObjectPtr<UDatabaseMenu> DatabaseMenuReference;
	
	UPROPERTY()
	TArray<TObjectPtr<UCollapsableVerticalBox>> ChildVerticalBoxes;
	
	UPROPERTY()
	TArray<TObjectPtr<UDatabankEntryButton>> DatabankEntryButtons;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UVerticalBox> VerticalBox_Collapsable;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UVerticalBox> VerticalBox_Overall;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UNewButtonComeOnPlease> Button_Collapse;
};