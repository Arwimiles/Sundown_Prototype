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
	
	UFUNCTION(BlueprintCallable, BlueprintPure)
	TMap<UInv_ItemDataAsset*, int32> GetRecipe() const { return Recipe; }
	
	virtual FInv_ItemManifest& GetItemManifest() { return ItemManifest; }
	bool GetIsDiscoveredByDefault() const { return bIsDiscoveredByDefault; }

private:
	
	UPROPERTY(EditAnywhere, Category = "Building")
	TMap<UInv_ItemDataAsset*, int32> Recipe;
	
	UPROPERTY(EditAnywhere, Category = "Building")
	bool bIsDiscoveredByDefault {true};
	
	UPROPERTY(EditAnywhere, Category = "Building")
	FInv_ItemManifest ItemManifest;
	
	
};
