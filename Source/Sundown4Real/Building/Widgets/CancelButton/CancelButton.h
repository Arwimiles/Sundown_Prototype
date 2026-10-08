// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "CancelButton.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FCancelButonClicked, const FPointerEvent&, MouseEvent);

UCLASS()
class SUNDOWN4REAL_API UCancelButton : public UUserWidget
{
	GENERATED_BODY()
	
public:
	
	FCancelButonClicked CancelButonClicked;
	
private:
	
	virtual FReply NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent) override;
	
};
