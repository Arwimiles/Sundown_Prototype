// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "ConfirmButton.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FConfirmButtonClicked, const FPointerEvent&, MouseEvent);

UCLASS()
class SUNDOWN4REAL_API UConfirmButton : public UUserWidget
{
	GENERATED_BODY()
	
public:
	
	FConfirmButtonClicked ConfirmButtonClicked;
	
private:
	
	virtual FReply NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent) override;
	
};
