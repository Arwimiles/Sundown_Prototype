// Fill out your copyright notice in the Description page of Project Settings.


#include "DockSlice.h"

#include "Components/CapsuleComponent.h"
#include "Sunpod/ShipPawn/ShipPawn.h"


// Sets default values
ADockSlice::ADockSlice()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	
	DockingOverlap = CreateDefaultSubobject<UCapsuleComponent>(TEXT("Docking Overlap"));
	DockingOverlap->SetupAttachment(SliceMesh);

}

// Called when the game starts or when spawned
void ADockSlice::BeginPlay()
{
	Super::BeginPlay();
	
	DockingOverlap->OnComponentBeginOverlap.AddDynamic(this, &ThisClass::OnDockingOverlapBegin);
}

void ADockSlice::OnDockingOverlapBegin(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult & SweepResult)
{
	AShipPawn* Ship = Cast<AShipPawn>(OtherActor);
	if (!IsValid(Ship)) return;
	
	Ship->DockShip(GetDockSocketLocation());
}