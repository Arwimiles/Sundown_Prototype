// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Building/DataAssets/BuildingDataAsset/BuildingDataAsset.h"
#include "InteriorModuleDataAsset.generated.h"

UENUM(BlueprintType)
enum class EInteriorModuleType : uint8
{
	Floor,
	Wall,
};

UCLASS()
class SUNDOWN4REAL_API UInteriorModuleDataAsset : public UBuildingDataAsset
{
	GENERATED_BODY()
	
public:
	
	EInteriorModuleType GetModuleType() const { return ModuleType; };
	
private:
	
	UPROPERTY(EditAnywhere, Category = "Building")
	EInteriorModuleType ModuleType;
	
	
};
