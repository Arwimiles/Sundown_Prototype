// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Building/DataAssets/BuildingDataAsset/BuildingDataAsset.h"
#include "SliceDataAsset.generated.h"

UCLASS()
class SUNDOWN4REAL_API USliceDataAsset : public UBuildingDataAsset
{
	GENERATED_BODY()
	
public:
	
	float GetIntegrityModifier() const { return IntegrityModifier; }
	float GetEnergyModifier() const { return EnergyModifier; }
	float GetVisibilityModifier() const { return VisibilityModifier; }
	
private:
	
	UPROPERTY(EditAnywhere, Category = "Building")
	int32 IntegrityModifier { 0 } ;
	
	UPROPERTY(EditAnywhere, Category = "Building")
	int32 EnergyModifier { 0 } ;

	UPROPERTY(EditAnywhere, Category = "Building")
	int32 VisibilityModifier { 0 } ;

};
