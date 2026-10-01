// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Inv_CraftingSlot.generated.h"

class UInv_CraftedItemDataAsset;
class UImage;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FCraftingSlotClicked, int32, ListIndex, const FPointerEvent&, MouseEvent);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FCraftingSlotHovered, int32, ListIndex);

UCLASS()
class SUNDOWN4REAL_API UInv_CraftingSlot : public UUserWidget
{
	GENERATED_BODY()
	
public:
	
	virtual FReply NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent) override;
	virtual void NativeOnMouseEnter(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent) override;
	virtual void NativeOnMouseLeave(const FPointerEvent& InMouseEvent) override;
	
	void SetImageIcon(UTexture2D* Image) const;
	void SetListIndex(int32 Index);
	
	FCraftingSlotClicked OnCraftingItemClicked;
	FCraftingSlotHovered OnCraftingItemHovered;


private:
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UImage> Image_Icon;
	
	int32 ListIndex;
	
};