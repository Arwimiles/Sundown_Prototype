// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "BuildingMenuSlot.generated.h"

class UTextBlock;
class UImage;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FBuildingSlotClicked, int32, Index, const FPointerEvent&, MouseEvent);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FBuildingSlotHovered, int32, Index);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FBuildingSlotUnhovered);

UCLASS()
class SUNDOWN4REAL_API UBuildingMenuSlot : public UUserWidget
{
	GENERATED_BODY()
	
public:

	virtual FReply NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent) override;
	virtual void NativeOnMouseEnter(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent) override;
	virtual void NativeOnMouseLeave(const FPointerEvent& InMouseEvent) override;

	void SetSliceImage(UTexture2D* Image);
	void SetSliceName(FText Text);
	void SetIndex(int IndexToSet);
	
	FBuildingSlotClicked SliceSlotClicked;
	FBuildingSlotHovered SliceSlotHovered;
	FBuildingSlotUnhovered SliceSlotUnhovered;
	
private:
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UImage> Image_Icon;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> Text_Name;
	
	int Index;
};
