// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Inv_DescriptionInput.generated.h"

class UTextBlock;
class UImage;

enum class EInv_InputType : uint8
{
	Drop,
	Consume,
	Transfer,
	AssignQuickslot,
	Unequip,
	Equip,
};

UCLASS()
class SUNDOWN4REAL_API UInv_DescriptionInput : public UUserWidget
{
	GENERATED_BODY()
	
public:
	
	void SetInputDisplay(EInv_InputType InputType);
	
private:
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> Input_Text;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UImage> Input_Icon;
	
	UPROPERTY(EditDefaultsOnly, Category = "Inventory")
	TObjectPtr<UTexture2D> LeftClickIcon{nullptr};
	
	UPROPERTY(EditDefaultsOnly, Category = "Inventory")
	TObjectPtr<UTexture2D> RightClickIcon{nullptr};
	
	UPROPERTY(EditDefaultsOnly, Category = "Inventory")
	TObjectPtr<UTexture2D> HotbarQuickslotIcon{nullptr};
	
	UPROPERTY(EditDefaultsOnly, Category = "Inventory")
	FText DropText;
	
	UPROPERTY(EditDefaultsOnly, Category = "Inventory")
	FText ConsumeText;
	
	UPROPERTY(EditDefaultsOnly, Category = "Inventory")
	FText TransferText;
	
	UPROPERTY(EditDefaultsOnly, Category = "Inventory")
	FText HotbarQuickslotText;
	
	UPROPERTY(EditDefaultsOnly, Category = "Inventory")
	FText UnequipText;
	
	UPROPERTY(EditDefaultsOnly, Category = "Inventory")
	FText EquipText;
	
};
