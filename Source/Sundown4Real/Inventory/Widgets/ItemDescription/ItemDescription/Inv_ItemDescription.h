// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Inventory/Widgets/Composite/Composite/Inv_Composite.h"
#include "Inv_ItemDescription.generated.h"

class UCanvasPanel;
class USizeBox;
/**
 * 
 */
UCLASS()
class SUNDOWN4REAL_API UInv_ItemDescription : public UInv_Composite
{
	GENERATED_BODY()
	
public:
	
	FVector2D GetBoxSize() const;
	virtual void SetVisibility(ESlateVisibility InVisibility) override;
private:
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<USizeBox> SizeBox;
};
