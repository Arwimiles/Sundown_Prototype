// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Inv_Hotbar.generated.h"

class UInv_HotbarSlot;
class UHorizontalBox;
/**
 * 
 */
UCLASS()
class SUNDOWN4REAL_API UInv_Hotbar : public UUserWidget
{
	GENERATED_BODY()
	
public:
	
	void AddHotbarSlot(UInv_HotbarSlot* HotbarSlot);
	
private:
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UHorizontalBox> HorizontalBox_Hotbar;
};
