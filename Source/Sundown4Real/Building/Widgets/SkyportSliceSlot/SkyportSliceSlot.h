// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "SkyportSliceSlot.generated.h"

class UImage;
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FSkyportSliceSlotClicked, int32, Index, const FPointerEvent&, MouseEvent);

class UTextBlock;

UCLASS()
class SUNDOWN4REAL_API USkyportSliceSlot : public UUserWidget
{
	GENERATED_BODY()
	
public:

	void SetSliceLevel(FText Level);
	void SetSliceName(FText SliceName);
	void SetSliceIndex(int NewIndex) { Index = NewIndex; }
	void SelectSlot();
	void UnselectSlot();
	
	FSkyportSliceSlotClicked SkyportSliceSlotClicked;

private:
	
	virtual FReply NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent) override;
	
	int Index;
	
	UPROPERTY(EditAnywhere, Category = "Building")
	TObjectPtr<UTexture2D> Background_Selected;
	
	UPROPERTY(EditAnywhere, Category = "Building")
	TObjectPtr<UTexture2D> Background_UnSelected;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UImage> Image_Background;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> Text_SliceLevel;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> Text_SliceName;
	
};
