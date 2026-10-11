// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "SliceMenuSlot.generated.h"

class UTextBlock;
class UImage;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FSliceSlotClicked, int32, Index, const FPointerEvent&, MouseEvent);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FSliceSlotHovered, int32, Index);

UCLASS()
class SUNDOWN4REAL_API USliceMenuSlot : public UUserWidget
{
	GENERATED_BODY()
	
public:

	virtual FReply NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent) override;

	void SetSliceImage(UTexture2D* Image);
	void SetSliceName(FText Text);
	void SetIndex(int IndexToSet);
	
	FSliceSlotClicked SliceSlotClicked;
	FSliceSlotHovered SliceSlotHovered;

private:
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UImage> Image_Icon;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> Text_Name;
	
	int Index;
};
