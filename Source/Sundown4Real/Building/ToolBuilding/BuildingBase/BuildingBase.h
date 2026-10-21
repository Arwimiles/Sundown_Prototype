// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Building/Interfaces/SliceInterface/SliceInterface.h"
#include "GameFramework/Actor.h"
#include "BuildingBase.generated.h"

UCLASS()
class SUNDOWN4REAL_API ABuildingBase : public AActor, public ISliceInterface
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	ABuildingBase();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

};
