// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Inv_ItemDisplay.generated.h"

class UTextBlock;
class UImage;

UCLASS()
class SUNDOWN4REAL_API UInv_ItemDisplay : public UUserWidget
{
	GENERATED_BODY()
	
public:
	
	void SetImageIcon(UTexture2D* Image) const;
	void SetItemName(const FText& ItemName) const;
	
protected:
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UImage> Image_Icon;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> Text_ItemName;
};
