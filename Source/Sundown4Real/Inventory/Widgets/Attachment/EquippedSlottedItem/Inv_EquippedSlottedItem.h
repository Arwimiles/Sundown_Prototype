// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "Inventory/Widgets/Inventory/SlottedItems/Inv_SlottedItem.h"

#include "Inv_EquippedSlottedItem.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FEquippedSlottedItemMouseUp, class UInv_EquippedSlottedItem*, SlottedItem, const FPointerEvent&, InMouseEvent);

UCLASS()
class SUNDOWN4REAL_API UInv_EquippedSlottedItem : public UInv_SlottedItem
{
	GENERATED_BODY()
public:
	
	virtual FReply NativeOnMouseButtonUp(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent) override;
	
	void SetAttachmentTypeTag( const FGameplayTag& Tag) { AttachmentTypeTag = Tag; }
	FGameplayTag GetAttachmentTypeTag() const { return AttachmentTypeTag; }
	
	FEquippedSlottedItemMouseUp OnEquippedSlottedItemMouseUp;
	
private:
	
	UPROPERTY()
	FGameplayTag AttachmentTypeTag;
};
