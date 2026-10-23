// Fill out your copyright notice in the Description page of Project Settings.


#include "ToolBuilder.h"

#include "Building/ToolBuilding/ToolBuilderComponent/ToolBuilderComponent.h"
#include "Inventory/InventoryManagement/Utils/Inv_InventoryStatics.h"

// Sets default values
AToolBuilder::AToolBuilder()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;
}

void AToolBuilder::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	if (EndPlayReason == EEndPlayReason::Type::Destroyed)
	{
		UInv_InventoryStatics::GetToolBuilderComponent(OwningPlayerController.Get())->BuilderToolUnqeuiped();
	}
	
	Super::EndPlay(EndPlayReason);
}

// Called when the game starts or when spawned
void AToolBuilder::BeginPlay()
{
	Super::BeginPlay();
}

void AToolBuilder::PrimaryUseTool()
{
	UInv_InventoryStatics::GetToolBuilderComponent(OwningPlayerController.Get())->PrimaryUse();
}

void AToolBuilder::SecondaryUseTool()
{
	UInv_InventoryStatics::GetToolBuilderComponent(OwningPlayerController.Get())->SecondaryUse();
}

void AToolBuilder::AxisUseTool(float InputValue)
{
	UInv_InventoryStatics::GetToolBuilderComponent(OwningPlayerController.Get())->AxisUse(InputValue);
}
