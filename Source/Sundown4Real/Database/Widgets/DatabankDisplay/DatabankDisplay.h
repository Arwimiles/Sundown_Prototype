// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "DatabankDisplay.generated.h"

class UDatabankDataAsset;
class UTextBlock;
class UImage;
/**
 * 
 */
UCLASS()
class SUNDOWN4REAL_API UDatabankDisplay : public UUserWidget
{
	GENERATED_BODY()
	
public:
	
	virtual void NativeOnInitialized() override;
	
	void SetDatabankDisplay(const UDatabankDataAsset* DatabankDataAsset) const;
	
private:
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UImage> Image_Display;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> Text_Name;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> Text_Description;
	
};
