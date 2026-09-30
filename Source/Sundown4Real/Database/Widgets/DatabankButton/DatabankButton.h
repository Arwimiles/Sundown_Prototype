// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/Button.h"
#include "DatabankButton.generated.h"

class UTextBlock;

UCLASS()
class SUNDOWN4REAL_API UDatabankButton : public UButton
{
	GENERATED_BODY()
	
public:
	
	void SetButtonName(FText Name);
	
private:
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> Button_Name;
};
