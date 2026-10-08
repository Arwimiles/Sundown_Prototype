// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "SkyInstance.generated.h"

/**
 * 
 */
UCLASS()
class SUNDOWN4REAL_API UGI_SkyInstance : public UGameInstance
{
	GENERATED_BODY()
	
public:
	
	FVector3d ShipLocation;
	
};