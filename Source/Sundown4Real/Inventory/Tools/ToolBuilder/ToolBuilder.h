// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Building/Interfaces/BuildingInterface/BuildingInterface.h"
#include "Inventory/Tools/ToolActor/Inv_ToolActor.h"
#include "ToolBuilder.generated.h"

class UToolBuilderMenu;
class UExteriorStructureDataAsset;
class UInteriorModuleDataAsset;


UCLASS()
class SUNDOWN4REAL_API AToolBuilder : public AInv_ToolActor, public IBuildingInterface
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	AToolBuilder();
	
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
	
protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

private:
	
	virtual void PrimaryUseTool() override;
    virtual void SecondaryUseTool() override;
    virtual void AxisUseTool(float InputValue) override;
	
};
