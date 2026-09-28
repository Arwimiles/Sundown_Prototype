// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Blueprint/WidgetLayoutLibrary.h"
#include "Inv_InventoryGrid.generated.h"

class UCanvasPanel;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FInventoryGridEvent, const UDragDropOperation*, InOperation);

UCLASS()
class SUNDOWN4REAL_API UInv_InventoryGrid : public UUserWidget
{
	GENERATED_BODY()
public:
	
	virtual bool NativeOnDrop(const FGeometry& InGeometry, const FDragDropEvent& InDragDropEvent, UDragDropOperation* InOperation) override;
	UCanvasPanel* GetCanvasPanel() { return CanvasPanel; }
	
	FInventoryGridEvent OnInventoryGridDragRelease;
	
private:
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UCanvasPanel> CanvasPanel;
	
};