// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "SkyGameMode.generated.h"

UCLASS()
class SUNDOWN4REAL_API ASkyGameMode : public AGameModeBase
{
	GENERATED_BODY()
	
public:
	
	float GetSkyCeiling() const { return SkyCeiling; }
	float GetSkyFloor() const { return SkyFloor; }
	
private:
	
	UPROPERTY(EditAnywhere, Category = "Sky")
	float SkyCeiling;
	
	UPROPERTY(EditAnywhere, Category = "Sky")
	float SkyFloor;
	
};
