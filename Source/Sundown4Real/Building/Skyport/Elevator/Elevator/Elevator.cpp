// Fill out your copyright notice in the Description page of Project Settings.


#include "Elevator.h"

#include "Building/Skyport/SkyportParent/SkyportParent.h"


// Sets default values
AElevator::AElevator()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
}

// Called when the game starts or when spawned
void AElevator::BeginPlay()
{
	Super::BeginPlay();
}

void AElevator::SetZLocation(float ZLocation)
{
	SetActorLocation(FVector(GetActorLocation().X, GetActorLocation().Y, ZLocation));
}

// Called every frame
void AElevator::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	
	if (bElevatorMoving)
	{
		float NewZLocation = FMath::Lerp(GetActorLocation().Z, TargetLocation, ElevatorSpeed);
		SetZLocation(NewZLocation);
		
		if (NewZLocation == TargetLocation)
		{
			bElevatorMoving = false;
		}
	}
}

void AElevator::SetSkyportReference(ASkyportParent* SkyportParent)
{
	Skyport = SkyportParent;
	TeleportToSlice(0);
}

void AElevator::TeleportToSlice(int Index)
{
	
	float NewZLocation = Skyport->GetSliceFloor(Index);
	if (NewZLocation == 0) return;
	SetZLocation(NewZLocation);
	
	TargetSlice = Index;
	bElevatorMoving = false;
}

void AElevator::ElevatorDown()
{
	float NewTargetLocation = 0;
	
	for (int i = 1; i < Skyport->GetSlices().Num() - TargetSlice; i++)
	{
		NewTargetLocation = Skyport->GetSliceFloor(TargetSlice + i);
        if (NewTargetLocation != 0) break;
	}
	if (NewTargetLocation == 0) return;
	
	TargetLocation = NewTargetLocation;
	TargetSlice++;
	bElevatorMoving = true;
}

void AElevator::ElevatorUp()
{
	float NewTargetLocation = 0;

	for (int i = TargetSlice - 1; i >= 0; i--)
	{
		NewTargetLocation = Skyport->GetSliceFloor(i);
		if (NewTargetLocation != 0) break;
	}
	if (NewTargetLocation == 0) return;
	
	TargetLocation = NewTargetLocation;
	TargetSlice--;
	bElevatorMoving = true;
}

