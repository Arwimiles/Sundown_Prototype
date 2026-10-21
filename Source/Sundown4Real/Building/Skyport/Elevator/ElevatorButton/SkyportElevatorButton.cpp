// Fill out your copyright notice in the Description page of Project Settings.


#include "SkyportElevatorButton.h"

#include "Building/Skyport/Elevator/Elevator/Elevator.h"


// Sets default values
ASkyportElevatorButton::ASkyportElevatorButton()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;
}

// Called when the game starts or when spawned
void ASkyportElevatorButton::BeginPlay()
{
	Super::BeginPlay();
	
	AElevator* Elevator = Cast<AElevator>(GetAttachParentActor());
	if (!IsValid(Elevator)) return;
	ElevatorParent = Elevator;
}

void ASkyportElevatorButton::Interact(UInteractorComponent* InteractInstigator)
{
	if (!ElevatorParent.IsValid()) return;
	
	switch (ElevatorButtonType) {
	case EELevatorButtonType::Up:
		ElevatorParent->ElevatorUp();
		break;
	case EELevatorButtonType::Down:
		ElevatorParent->ElevatorDown();
		break;
	}
}
