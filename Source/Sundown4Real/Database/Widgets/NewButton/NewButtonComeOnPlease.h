// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "NewButtonComeOnPlease.generated.h"

class USpacer;
class UImage;
class UButton;
class UTextBlock;

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FCollapseButtonClicked);

UCLASS()
class SUNDOWN4REAL_API UNewButtonComeOnPlease : public UUserWidget
{
	GENERATED_BODY()
	
public:
	
	virtual FReply NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent) override;
	virtual void NativeOnMouseEnter(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent) override;
	virtual void NativeOnMouseLeave(const FPointerEvent& InMouseEvent) override;
	
	void SetButtonName(const FText& Name);
	void SetSpacer(int32 HierarchyLevel);
	void OnCollapsed();
	void OnExpanded();
	
	FCollapseButtonClicked OnCollapseButtonClicked;
	
private:
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> Text_ButtonName;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UImage> Image_Arrow;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UImage> Image_Background;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<USpacer> Spacer_Hierarchy;
	
	UPROPERTY(EditDefaultsOnly, Category = "Databank")
	TObjectPtr<UTexture2D> ArrowDown {nullptr};
	
	UPROPERTY(EditDefaultsOnly, Category = "Databank")
	TObjectPtr<UTexture2D> ArrowRight {nullptr};
	
	UPROPERTY(EditDefaultsOnly, Category = "Databank")
	float SpacerLength;
	
	UPROPERTY(EditDefaultsOnly, Category = "Databank")
	TObjectPtr<UTexture2D> Background_Unhovered;

	UPROPERTY(EditDefaultsOnly, Category = "Databank")
	TObjectPtr<UTexture2D> Background_Hovered;
	
};
