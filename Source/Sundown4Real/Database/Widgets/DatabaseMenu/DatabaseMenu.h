// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "DatabaseMenu.generated.h"


class UDiscoverabilityComponent;
class UDatabankDataAsset;
class UDatabankDisplay;
class UDatabankEntryButton;
class UScrollBox;
class UCollapsableVerticalBox;
struct FDatabankStruct;

UCLASS()
class SUNDOWN4REAL_API UDatabaseMenu : public UUserWidget
{
	GENERATED_BODY()
	
public:
	
	virtual void NativeOnInitialized() override;
	void UnselectButtons();
	void RefreshDatabankMenu();
	UDatabankDisplay* GetDatabankDisplay() { return DatabankDisplay; }
	UDiscoverabilityComponent* GetDiscoverabilityComponent() const;
	
private:
	
	void PopulateList(UCollapsableVerticalBox* ParentVerticalBox, const FDatabankStruct& DatabankStruct);
	
	TWeakObjectPtr<UDiscoverabilityComponent> DiscoverabilityComponentReference;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UScrollBox> ScrollBox_Parent;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UDatabankDisplay> DatabankDisplay;
	
	UPROPERTY()
	TArray<TObjectPtr<UCollapsableVerticalBox>> ChildVerticalBoxes;
	
	UPROPERTY(EditAnywhere, Category = "Databank")
	TArray<TInstancedStruct<FDatabankStruct>> ExpandableLists;	
	
	UPROPERTY(EditAnywhere, Category = "Databank")
	TSubclassOf<UCollapsableVerticalBox> CollapsableVerticalBoxClass;
	
	UPROPERTY(EditAnywhere, Category = "Databank")
	TSubclassOf<UDatabankEntryButton> DatabankButtonClass;
};
