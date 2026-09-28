// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Class.h"
#include "Inv_GridSlotStruct.generated.h"

enum class EInv_GridSlotState : uint8;
class UInv_GridSlotWidget;
class UInv_InventoryItem;
class UInv_ItemPopUp;

UCLASS()
class SUNDOWN4REAL_API UInv_GridSlotStruct : public UObject
{
	GENERATED_BODY()
	
public:
	
	void SetTilePosition(const FIntPoint SlotTilePosition) { TilePosition = SlotTilePosition; }
	FIntPoint GetTilePosition() const { return TilePosition; }
	TWeakObjectPtr<UInv_InventoryItem> GetInventoryItem() const { return InventoryItem; }
	void SetInventoryItem(UInv_InventoryItem* Item);
	int32 GetIndex() const { return TileIndex; }
	void SetIndex(int32 Index) { TileIndex = Index; }
	int32 GetUpperLeftIndex() const { return UpperLeftIndex; }
	void SetUpperLeftIndex(int32 Index) { UpperLeftIndex = Index; }
	bool IsAvailable() const { return bAvailable; }
	void SetAvailable(bool bIsAvailable) { bAvailable = bIsAvailable; }
	void SetGridSlotWidget(UInv_GridSlotWidget* Widget);

private:
	int32 TileIndex{INDEX_NONE};
	int32 UpperLeftIndex{INDEX_NONE};
	bool bAvailable{true};
	TWeakObjectPtr<UInv_InventoryItem> InventoryItem;
	TWeakObjectPtr<UInv_ItemPopUp> ItemPopUp;
	FIntPoint TilePosition;
	
	UPROPERTY()
	TObjectPtr<UInv_GridSlotWidget> GridSlotWidget;

	UFUNCTION()
	void OnItemPopUpDestruct(UUserWidget* Menu);
};
