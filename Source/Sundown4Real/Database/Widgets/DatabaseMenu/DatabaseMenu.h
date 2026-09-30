// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "DatabaseMenu.generated.h"


class UNewButtonComeOnPlease;
class UCollapsableVerticalBox;
struct FDatabankStruct;

UCLASS()
class SUNDOWN4REAL_API UDatabaseMenu : public UUserWidget
{
	GENERATED_BODY()
	
public:
	
	virtual void NativeOnInitialized() override;
	
private:
	
	void PopulateList(UCollapsableVerticalBox* ParentVerticalBox, const FDatabankStruct& DatabankStruct);
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UCollapsableVerticalBox> VerticalBox_Parent;
	
	UPROPERTY(EditAnywhere, Category = "Databank")
	TArray<TInstancedStruct<FDatabankStruct>> ExpandableLists;	
	
	UPROPERTY(EditAnywhere, Category = "Databank")
	TSubclassOf<UCollapsableVerticalBox> CollapsableVerticalBoxClass;
	
	UPROPERTY(EditAnywhere, Category = "Databank")
	TSubclassOf<UNewButtonComeOnPlease> DatabankButtonClass;
};
