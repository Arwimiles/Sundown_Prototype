// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Building/DataAssets/BuildingDataAsset/BuildingDataAsset.h"
#include "ExteriorStructureDataAsset.generated.h"

/**
 * 
 */
UCLASS()
class SUNDOWN4REAL_API UExteriorStructureDataAsset : public UBuildingDataAsset
{
	GENERATED_BODY()
	
public:
	
private:
	
	UPROPERTY(EditAnywhere, Category = "Building")
	float IntegrityModifier { 0 } ;
	
	UPROPERTY(EditAnywhere, Category = "Building")
	float EnergyModifier { 0 } ;

	UPROPERTY(EditAnywhere, Category = "Building")
	float VisibilityModifier { 0 } ;
	
};
