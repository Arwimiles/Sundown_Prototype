// Fill out your copyright notice in the Description page of Project Settings.


#include "ShipPawn.h"

#include "Building/SkyportParent/SkyportParent.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameModes/SkyGameMode/SkyGameMode.h"
#include "Interaction/Component/InteractorComponent.h"
#include "Player/PlayerController/SunsuitController.h"
#include "Saving/SkyInstance.h"


// Sets default values
AShipPawn::AShipPawn()
{
	// Set this pawn to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	
	USceneComponent* RootSceneComponent = CreateDefaultSubobject<USceneComponent>(TEXT("Root Component"));
	SetRootComponent(RootSceneComponent);
	
	SliceMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Ship Mesh"));
	SliceMesh->SetupAttachment(RootComponent);
}

// Called when the game starts or when spawned
void AShipPawn::BeginPlay()
{
	Super::BeginPlay();
	
	SkyInstance = Cast<UGI_SkyInstance>(GetGameInstance());
	SkyGameMode = Cast<ASkyGameMode>(GetWorld()->GetAuthGameMode());
	
}

// Called every frame
void AShipPawn::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	
	CalculateMovement();
	CalculateEnergy();
}

void AShipPawn::CalculateMovement()
{
	// If we are not moving, don't calculate anything
	if (Rotation == 0 && VerticalMovement == 0 && ForwardMovement == 0 && Impulse == FVector(0,0,0)) return;
	
	Rotation = FMath::Lerp(Rotation, 0, Rotation_DeccelerationRate);
	FRotator Rotator(0, Rotation, 0);
	AddActorLocalRotation(Rotator);
	
	ForwardMovement = FMath::Lerp(ForwardMovement, 0, Movement_DeccelerationRate);
	VerticalMovement = FMath::Lerp(VerticalMovement, 0, Movement_DeccelerationRate);
	FVector Position = (GetActorRotation().Vector().ForwardVector * ForwardMovement) + (FVector(0,0,VerticalMovement));
	AddActorLocalOffset(Position);
	
	Impulse = FMath::Lerp(Impulse, FVector(0,0,0), Movement_DeccelerationRate);
	AddActorLocalOffset(Impulse);
	
	CalculateIfInBounds();
	
	if (!IsValid(SkyInstance)) return;
	SkyInstance->ShipLocation = GetActorLocation();
}

void AShipPawn::CalculateIfInBounds()
{
	if (!SkyGameMode.IsValid()) return;
	
	if (GetActorLocation().Z > SkyGameMode->GetSkyCeiling() || GetActorLocation().Z < SkyGameMode->GetSkyFloor())
	{
		bOutsideOfBounds = true;
	}
	else
	{
		bOutsideOfBounds = false;
	}
}

void AShipPawn::CalculateEnergy()
{
	
	if (bOutsideOfBounds == true)
	{
		CurrentEnergy = FMath::Clamp(CurrentEnergy - EnergyDrainRate, 0, MaxEnergy);
	}
	else
	{
		CurrentEnergy = FMath::Clamp(CurrentEnergy + EnergyRecoupRate, 0, MaxEnergy);
	}
	
	GEngine->AddOnScreenDebugMessage(-1, .1f, FColor::Green, FString::SanitizeFloat(CurrentEnergy));	
	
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
	
	PlayerPawn = PlayerController->GetCharacter();
	PlayerPawn->SetActorHiddenInGame(true);
	PlayerPawn->SetActorEnableCollision(false);
	PlayerPawn->AttachToComponent(SliceMesh, FAttachmentTransformRules(EAttachmentRule::KeepWorld, true));
	PlayerPawn->GetCharacterMovement()->DisableMovement();
	PlayerController->PossessShip(this);
}

void AShipPawn::ExitShip()
{
	if (!PlayerController.IsValid()) return;
	PlayerController->PossessPlayer(PlayerPawn.Get());
	PlayerPawn->SetActorEnableCollision(true);
	PlayerPawn->SetActorHiddenInGame(false);
	PlayerController = nullptr;
	PlayerPawn = nullptr;
}

void AShipPawn::TurnShip(float ActionValue)
{
	if (bShipDocked == true) return;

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

void AShipPawn::MoveShipForward(float ActionValue)
{
	if (bShipDocked == true) return;
	
	if (ActionValue >= 0)
	{
		float UnClampedMovement = ForwardMovement + Movement_AccelerationRate;
		ForwardMovement = FMath::Clamp(UnClampedMovement, Movement_MaxSpeed * -1, Movement_MaxSpeed);
	}
	else
	{
		float UnClampedMovement = ForwardMovement - Movement_AccelerationRate;
		ForwardMovement = FMath::Clamp(UnClampedMovement, Movement_MaxSpeed * -1, Movement_MaxSpeed);
	}
}

void AShipPawn::MoveShipVertical(float ActionValue)
{
	if (bShipDocked == true) return;

	if (ActionValue >= 0)
	{
		float UnClampedMovement = VerticalMovement + Movement_AccelerationRate;
		VerticalMovement = FMath::Clamp(UnClampedMovement, Movement_MaxSpeed * -1, Movement_MaxSpeed);
	}
	else
	{
		float UnClampedMovement = VerticalMovement - Movement_AccelerationRate;
		VerticalMovement = FMath::Clamp(UnClampedMovement, Movement_MaxSpeed * -1, Movement_MaxSpeed);
	}
}

void AShipPawn::AddImpulse(FVector ImpulseToAdd)
{
	Impulse = Impulse + ImpulseToAdd;
	
}

void AShipPawn::CreateSkyport(USliceDataAsset* DockingDataAsset)
{
	OnShipDocked();
	
	FVector SkyportLocation = GetActorLocation();
	FRotator SkyportRotation = FRotator(0, GetActorRotation().Yaw, 0);
	FVector SkyportScale = FVector(SkyportSize);
	
	FTransform Transform = FTransform(SkyportRotation, SkyportLocation, SkyportScale);
	
	ASkyportParent* Skyport = GetWorld()->SpawnActor<ASkyportParent>(SkyportClass, Transform);
	
	Skyport->CreateInitialSlices(DockingDataAsset, GetActorLocation());
}

void AShipPawn::DockShip(FVector DockingLocation)
{
	if (bShipDocked == true) return;
	
	StopShip();
	SetActorLocation(DockingLocation);
	
	bShipDocked = true;
}

void AShipPawn::OnShipDocked()
{
	StopShip();
	bShipDocked = true;
}



void AShipPawn::UnDockShip()
{
	if (bShipDocked == false) return;
	
	bShipDocked = false;
	AddImpulse(FVector(0,0,UndockingImpulse));
}

void AShipPawn::StopShip()
{
	ForwardMovement = 0;
	VerticalMovement = 0;
	Rotation = 0;
	Impulse = FVector(0,0,0);
}