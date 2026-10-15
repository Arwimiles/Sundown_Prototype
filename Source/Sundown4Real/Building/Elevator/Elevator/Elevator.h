// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Elevator.generated.h"

class ASkyportParent;

UCLASS()
class SUNDOWN4REAL_API AElevator : public AActor
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	AElevator();
	
	// Called every frame
	virtual void Tick(float DeltaTime) override;
	
	void SetSkyportReference(ASkyportParent* SkyportParent);
	void TeleportToSlice(int Index);
	
	void ElevatorDown();
	void ElevatorUp();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

private:
	
	void SetZLocation(float ZLocation);
	
	TWeakObjectPtr<ASkyportParent> Skyport;
	
	bool bElevatorMoving;
	float TargetLocation;
	int TargetSlice;
	
	UPROPERTY(EditDefaultsOnly, Category = "Building")
	float ElevatorSpeed;
};
