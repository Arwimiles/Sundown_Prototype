// Fill out your copyright notice in the Description page of Project Settings.


#include "ShipPawn.h"

#include "Building/SkyportParent/SkyportParent.h"
#include "GameFramework/Character.h"
#include "Interaction/Component/InteractorComponent.h"
#include "Player/PlayerController/SunsuitController.h"
#include "Saving/SkyInstance.h"


// Sets default values
AShipPawn::AShipPawn()
{
	// Set this pawn to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	
	SliceMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Ship Mesh"));
}

// Called when the game starts or when spawned
void AShipPawn::BeginPlay()
{
	Super::BeginPlay();
	
	SkyInstance = Cast<UGI_SkyInstance>(GetGameInstance());
	
}

// Called every frame
void AShipPawn::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	
	Rotation = FMath::Lerp(Rotation, 0, Rotation_DeccelerationRate);
	FRotator Rotator(0, Rotation, 0);
	AddActorLocalRotation(Rotator);
	
	Movement = FMath::Lerp(Movement, 0, Movement_DeccelerationRate);
	FVector Position = GetActorRotation().Vector().ForwardVector * Movement;
	AddActorLocalOffset(Position);
	
	Impulse = FMath::Lerp(Impulse, FVector(0,0,0), Movement_DeccelerationRate);
	AddActorLocalOffset(Impulse);
	
	if (!IsValid(SkyInstance)) return;
	SkyInstance->ShipLocation = GetActorLocation();
}

// Called to bind functionality to input
void AShipPawn::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
}

void AShipPawn::Interact(UInteractorComponent* InteractInstigator)
{
	PlayerController = Cast<ASunsuitController>(InteractInstigator->GetPlayerController());
	if (!PlayerController.IsValid()) return;
	
	PlayerController->PossessShip(this);
}

void AShipPawn::TurnShip(float ActionValue)
{
	if (ActionValue >= 0)
	{
		float UnClampedRotation = Rotation + Rotation_AccelerationRate;
		Rotation = FMath::Clamp(UnClampedRotation, Rotation_MaxSpeed * -1, Rotation_MaxSpeed);
	}
	else
	{
		float UnClampedRotation = Rotation - Rotation_AccelerationRate;
		Rotation = FMath::Clamp(UnClampedRotation, Rotation_MaxSpeed * -1, Rotation_MaxSpeed);
	}
}

void AShipPawn::MoveShip(float ActionValue)
{
	if (ActionValue >= 0)
	{
		float UnClampedMovement = Movement + Movement_AccelerationRate;
		Movement = FMath::Clamp(UnClampedMovement, Movement_MaxSpeed * -1, Movement_MaxSpeed);
	}
	else
	{
		float UnClampedMovement = Movement - Movement_AccelerationRate;
		Movement = FMath::Clamp(UnClampedMovement, Movement_MaxSpeed * -1, Movement_MaxSpeed);
	}
}

void AShipPawn::ExitShip()
{
	if (!PlayerController.IsValid()) return;
	PlayerController->PossessPlayer();
}

void AShipPawn::AddImpulse(FVector ImpulseToAdd)
{
	Impulse = Impulse + ImpulseToAdd;
	
}

void AShipPawn::CreateSkyport(USliceDataAsset* DockingDataAsset)
{
	FVector SkyportLocation = GetActorLocation();
	FRotator SkyportRotation = FRotator(0, GetActorRotation().Yaw, 0);
	FVector SkyportScale = FVector(SkyportSize);
	
	FTransform Transform = FTransform(SkyportRotation, SkyportLocation, SkyportScale);
	
	ASkyportParent* Skyport = GetWorld()->SpawnActor<ASkyportParent>(SkyportClass, Transform);
	
	// Grab the sunpod's center socket so the skyport can align itself to it
	FVector ShipCenterLocation = SliceMesh->GetSocketTransform(SkyportSpawnSocketName).GetLocation();
	
	Skyport->CreateInitialSlices(DockingDataAsset, ShipCenterLocation);
}
