// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "SkyportBuilderButton.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FSkyportButtonClicked, const FPointerEvent&, MouseEvent);

UCLASS()
class SUNDOWN4REAL_API USkyportBuilderButton : public UUserWidget
{
	GENERATED_BODY()
	
public:
	
	FSkyportButtonClicked SkyportButtonClicked;
	
private:
	
	virtual FReply NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent) override;

};
