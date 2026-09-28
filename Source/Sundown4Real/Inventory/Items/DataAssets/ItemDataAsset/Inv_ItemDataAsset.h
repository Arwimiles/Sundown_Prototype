// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include <map>

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "Engine/DataAsset.h"
#include "Inventory/Items/Manifest/Inv_ItemManifest.h"
#include "Runtime/Core/Internal/IO/IoContainerMeta.h"
#include "StructUtils/InstancedStruct.h"
#include "Inv_ItemDataAsset.generated.h"

class UInv_InventoryItem;
struct FInv_ItemFragment;
/**
 * 
 */
UCLASS(Blueprintable, BlueprintType)
class SUNDOWN4REAL_API UInv_ItemDataAsset : public UPrimaryDataAsset
{
	GENERATED_BODY()
	
public:
	
	virtual FInv_ItemManifest& GetItemManifest() { return ItemManifest; }

private:
	
	UPROPERTY(EditAnywhere, Category = "Inventory")
	FInv_ItemManifest ItemManifest;
	
};
