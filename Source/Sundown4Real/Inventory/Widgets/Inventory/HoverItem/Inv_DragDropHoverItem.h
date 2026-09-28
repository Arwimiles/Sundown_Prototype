// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/DragDropOperation.h"
#include "Inv_DragDropHoverItem.generated.h"

class UInv_SlottedItem;
/**
 * 
 */
UCLASS()
class SUNDOWN4REAL_API UInv_DragDropHoverItem : public UDragDropOperation
{
	GENERATED_BODY()
	
public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UInv_SlottedItem* WidgetReference;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FVector2D DragOffset;
};
