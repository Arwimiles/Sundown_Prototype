// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "InsertButton.generated.h"

class UImage;
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FInsertButtonClicked, int32, Index, const FPointerEvent&, MouseEvent);

UCLASS()
class SUNDOWN4REAL_API UInsertButton : public UUserWidget
{
	GENERATED_BODY()
	
public:
	
	void SetIndexOfAbove(int Index) { IndexOfAbove = Index; }
	void SelectButton();
	void UnselectButton();
	
	FInsertButtonClicked InsertButtonClicked;
	
private:
	
	virtual FReply NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent) override;
	
	int IndexOfAbove;
	
	UPROPERTY(EditAnywhere, Category = "Building")
	TObjectPtr<UTexture2D> InsertButton_Selected;
	
	UPROPERTY(EditAnywhere, Category = "Building")
	TObjectPtr<UTexture2D> InsertButton_UnSelected;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UImage> Image_InsertButton;
	
};
