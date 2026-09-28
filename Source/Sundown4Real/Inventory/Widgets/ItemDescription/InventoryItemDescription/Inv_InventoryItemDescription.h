// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/VerticalBox.h"
#include "Inventory/Widgets/ItemDescription/ItemDescription/Inv_ItemDescription.h"
#include "Inv_InventoryItemDescription.generated.h"

class UCanvasPanel;
class UVerticalBox;
class UInv_DescriptionInput;

enum class EInv_InputType : uint8;
/**
 * 
 */
UCLASS()
class SUNDOWN4REAL_API UInv_InventoryItemDescription : public UInv_ItemDescription
{
	GENERATED_BODY()
	
public:
	
	void AddInputWidget(EInv_InputType InputType);
	void ClearInputWidgets();
	
private:
	
	UPROPERTY(EditAnywhere, Category = "Inventory")
	TSubclassOf<UInv_DescriptionInput> DescriptionInputClass;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UVerticalBox> Inputs_VerticalBox;
	
};
