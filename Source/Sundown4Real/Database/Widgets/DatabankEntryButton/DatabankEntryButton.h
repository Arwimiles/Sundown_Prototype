// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "DatabankEntryButton.generated.h"

class UImage;
class UDatabankDataAsset;
class USpacer;
class UTextBlock;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FDatabankEntryButtonClicked, UDatabankDataAsset*, DatabankDataAsset);

UCLASS()
class SUNDOWN4REAL_API UDatabankEntryButton : public UUserWidget
{
	GENERATED_BODY()
	
public:
	
	virtual FReply NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent) override;
	virtual void NativeOnMouseEnter(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent) override;
	virtual void NativeOnMouseLeave(const FPointerEvent& InMouseEvent) override;
	
	UDatabankDataAsset* GetDatabankDataAsset();
	void SetButtonName(const FText& Name);
	void SetSpacer(int32 HierarchyLevel);
	void SetDatabankDataAsset(UDatabankDataAsset* Asset);
	void UnselectButton();
	
	FDatabankEntryButtonClicked OnDatabankEntryButtonClicked;
	
private:
	
	bool bButtonSelected {false};
	
	UPROPERTY()
	TWeakObjectPtr<UDatabankDataAsset> DatabankDataAsset;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> Text_ButtonName;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UImage> Image_Background;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<USpacer> Spacer_Hierarchy;
	
	UPROPERTY(EditDefaultsOnly, Category = "Databank")
	float SpacerLength;
	
	UPROPERTY(EditDefaultsOnly, Category = "Databank")
	TObjectPtr<UTexture2D> Background_Hovered;

	UPROPERTY(EditDefaultsOnly, Category = "Databank")
	TObjectPtr<UTexture2D> Background_Unselected;

	UPROPERTY(EditDefaultsOnly, Category = "Databank")
	TObjectPtr<UTexture2D> Background_Selected;
	
};
