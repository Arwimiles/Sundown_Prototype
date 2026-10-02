// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "Inventory/Items/Manifest/Inv_ItemManifest.h"
#include "BuildingDataAsset.generated.h"

class UDatabankDataAsset;
class UInv_ItemDataAsset;

UCLASS()
class SUNDOWN4REAL_API UBuildingDataAsset : public UDataAsset
{
	GENERATED_BODY()
	
public:
	
	virtual FInv_ItemManifest& GetItemManifest() { return ItemManifest; }
	bool GetIsDiscoveredByDefault() const { return bIsDiscoveredByDefault; }

private:
	
	UPROPERTY(EditAnywhere, Category = "Inventory")
	TMap<UInv_ItemDataAsset*, int32> Recipe;
	
	UPROPERTY(EditAnywhere, Category = "Inventory")
	bool bIsDiscoveredByDefault {true};
	
	UPROPERTY(EditAnywhere, Category = "Inventory")
	FInv_ItemManifest ItemManifest;
	
};
