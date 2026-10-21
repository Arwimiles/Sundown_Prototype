// Fill out your copyright notice in the Description page of Project Settings.


#include "SkyportParent.h"

#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Building/DataAssets/SliceDataAsset/SliceDataAsset.h"
#include "Building/Skyport/Elevator/Elevator/Elevator.h"
#include "Building/Skyport/Slices/BaseSlice/BaseSkyportSlice.h"
#include "GameModes/SkyGameMode/SkyGameMode.h"


// Sets default values
ASkyportParent::ASkyportParent()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	USceneComponent* RootSceneComponent = CreateDefaultSubobject<USceneComponent>(TEXT("Root Component"));
	SetRootComponent(RootSceneComponent);

	SpringArmComponent = CreateDefaultSubobject<USpringArmComponent>(TEXT("Camera Parent"));
	SpringArmComponent->SetupAttachment(RootComponent);

	SkyportCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("Skyport Camera"));
	SkyportCamera->SetupAttachment(SpringArmComponent);
}

void ASkyportParent::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	
	CurrentEnergy = CurrentEnergy - EnergyGeneration;
	
	if (Slices[0]->GetClass()->ImplementsInterface(USliceInterface::StaticClass()))
	{
		Execute_UpdateStats(Slices[0], CurrentIntegrity, CurrentEnergy, Visibility);
	}
}

float ASkyportParent::GetSliceFloor(int Index)
{
	if (!Slices.IsValidIndex(Index)) return 0;
	
	return Slices[Index]->GetFloorSocketLocation().Z;
}

// Called when the game starts or when spawned
void ASkyportParent::BeginPlay()
{
	Super::BeginPlay();
	
	SetActorRotation(FRotator(0,0,0));
	SkyGameMode = Cast<ASkyGameMode>(GetWorld()->GetAuthGameMode());

}

TTuple<float, float> ASkyportParent::GetSkyportHeight()
{
	// returns the height as the key and the world position of the middle of the skyport as the value
	
	float TopOfSkyport = Slices[0]->GetTopSocketLocation().Z;
	float BottomOfSkyport = Slices.Last()->GetBottomSocketLocation().Z;
	
	float MiddleOfSkyportPosition = (TopOfSkyport + BottomOfSkyport) / 2;
	
	return MakeTuple(TopOfSkyport - BottomOfSkyport, MiddleOfSkyportPosition);
}

void ASkyportParent::CreateInitialSlices(USliceDataAsset* DockingDataAsset, FVector ShipLocation)
{
	ABaseSkyportSlice* DockingSlice = SpawnSlice(DockingDataAsset);
	DockingSlice->ConfirmPlacement();
	DockingSlice->SetActorLocation(GetActorLocation());
	Slices.Add(DockingSlice);
	
	// Align the skyport to the ship before doing anything else
	float AlignedZ = ShipLocation.Z + (ShipLocation.Z - DockingSlice->GetDockSocketLocation().Z);
	SetActorLocation(FVector(ShipLocation.X, ShipLocation.Y, AlignedZ));
	
	ABaseSkyportSlice* BaseSlice = SpawnSlice(DefaultBaseDataAsset);
	BaseSlice->ConfirmPlacement();
	Slices.Add(BaseSlice);
	
	SnapSlice(BaseSlice);
	
	AElevator* Elevator = GetWorld()->SpawnActor<AElevator>(ElevatorClass, GetActorTransform());
	Elevator->AttachToActor(this, FAttachmentTransformRules(EAttachmentRule::KeepRelative, false));
	Elevator->SetActorLocation(DockingSlice->GetFloorSocketLocation());
	Elevator->SetSkyportReference(this);
	
	RecalculateStats();
	SetCameraLocation();
}

ABaseSkyportSlice* ASkyportParent::SwapSlice(int Index, USliceDataAsset* SliceDataAsset, float Rotation)
{
	ABaseSkyportSlice* NewSlice = SpawnSlice(SliceDataAsset);
	NewSlice->SetActorRotation(FRotator(0,Rotation,0));
	Slices[Index]->Destroy();
	Slices[Index] = NewSlice;
	
	RefreshSlicePositions(Index);
	
	return NewSlice;
}

ABaseSkyportSlice* ASkyportParent::InsertSlice(int Index, USliceDataAsset* SliceDataAsset, float Rotation)
{
	ABaseSkyportSlice* NewSlice = SpawnSlice(SliceDataAsset);
	NewSlice->SetActorRotation(FRotator(0,Rotation,0));
	Slices.Insert(NewSlice, Index + 1);
	
	RefreshSlicePositions(Index + 1);
	
	return NewSlice;
}

void ASkyportParent::RemoveSliceSimple(ABaseSkyportSlice* SliceToRemove)
{
	SliceToRemove->Destroy();
	Slices.Remove(SliceToRemove);
}

void ASkyportParent::RemoveSlice(ABaseSkyportSlice* SliceToRemove)
{
	int IndexOfThisSlice = Slices.Find(SliceToRemove);
	
	RemoveSliceSimple(SliceToRemove);
	RefreshSlicePositions(IndexOfThisSlice);
}

void ASkyportParent::RotateSlice(ABaseSkyportSlice* Slice, float Rotation)
{
	Slice->SetActorRotation(FRotator(0,Rotation,0));
}

void ASkyportParent::SnapSlice(ABaseSkyportSlice* Slice)
{
	int IndexOfThisSlice = Slices.Find(Slice);
	
	const ABaseSkyportSlice* SliceOnTop = Slices[IndexOfThisSlice - 1];
	FVector SliceBottom = SliceOnTop->GetBottomSocketLocation();
	
	Slice->SetActorLocation(FVector3d(SliceBottom.X, SliceBottom.Y, SliceBottom.Z));
	
	FVector SliceTop = Slice->GetTopSocketLocation();
	Slice->SetActorLocation(FVector3d(SliceBottom.X, SliceBottom.Y, SliceBottom.Z - (SliceTop.Z - Slice->GetActorLocation().Z)));
	
}

void ASkyportParent::RefreshSlicePositions(int IndexOfSliceToStartAt)
{
	for (int i = IndexOfSliceToStartAt; i < Slices.Num(); i++)
	{
		SnapSlice(Slices[i]);
	}
	
	RecalculateStats();
	SetCameraLocation();
}

void ASkyportParent::SetCameraLocation()
{
	TTuple<float, float> SkyportHeight = GetSkyportHeight();

	SpringArmComponent->SetWorldLocation(FVector3d(SpringArmComponent->GetComponentLocation().X, SpringArmComponent->GetComponentLocation().Y, (SkyportHeight.Value)));
	
	SpringArmComponent->TargetArmLength = (((SkyportHeight.Key) * CameraDistanceMultiplier) + CameraDistanceOffset) * GetActorScale().X;
}

void ASkyportParent::RotateCamera(FVector2D Rotation)
{
	if (bAlreadyRotating == false)
	{
		RotationBeforeRotating = SpringArmComponent->GetRelativeRotation();
	}
	
	float NewYaw = RotationBeforeRotating.Yaw - Rotation.X * CameraOrbitSpeed;
	float NewPitch = FMath::Clamp(RotationBeforeRotating.Pitch + Rotation.Y * CameraOrbitSpeed, -90, 90);
	
	SpringArmComponent->SetRelativeRotation(FRotator(NewPitch, NewYaw,0));
	
	bAlreadyRotating = true;
}

void ASkyportParent::RotateCameraEnded()
{
	bAlreadyRotating = false;
}

ABaseSkyportSlice* ASkyportParent::SpawnSlice(USliceDataAsset* SliceDataAsset)
{
	ABaseSkyportSlice* NewSlice = GetWorld()->SpawnActor<ABaseSkyportSlice>(SliceDataAsset->GetItemManifest().GetActorClass(), GetActorTransform());
	NewSlice->AttachToActor(this, FAttachmentTransformRules(EAttachmentRule::KeepRelative, false));
	return NewSlice;
}

void ASkyportParent::RecalculateStats()
{
	if (!SkyGameMode.IsValid()) return;
	
	float NewMaxIntegrity = 0;
	float NewMaxEnergy = 0;
	float NewEnergyGeneration = 0;
	float NewVisibility = 0;
	
	for (auto& Slice : Slices)
	{
		NewMaxIntegrity = NewMaxIntegrity + Slice->GetSliceDataAsset()->GetIntegrityModifier();
		NewMaxEnergy = NewMaxEnergy + Slice->GetSliceDataAsset()->GetEnergyModifier();
		NewEnergyGeneration = NewEnergyGeneration + (Slice->GetSliceDataAsset()->GetEnergyModifier() * MaxEnergyToEnergyGenMultiplyValue);
		NewVisibility = NewVisibility + Slice->GetSliceDataAsset()->GetVisibilityModifier();
	}
	
	float VerticalPositionMultiply = FMath::GetMappedRangeValueClamped(FVector2D(SkyGameMode->GetSkyFloor(), SkyGameMode->GetSkyCeiling()), FVector2D(1, VerticalPositionMultiplier), GetActorLocation().Z);
	float HeightPositionMultiply =  FMath::GetMappedRangeValueClamped(FVector2D(0, SkyGameMode->GetSkyCeiling() + SkyGameMode->GetSkyFloor()), FVector2D(1, HeightMultiplier), GetSkyportHeight().Key);
	
	NewVisibility = NewVisibility * VerticalPositionMultiply * HeightPositionMultiply;
	NewEnergyGeneration = NewEnergyGeneration * VerticalPositionMultiply;
	
	// TODO: EnergyGeneration will later have to calculate the energy drain from external structures and calculate if slices are placed underneath spacers
	
	MaxIntegrity = NewMaxIntegrity;
	MaxEnergy = NewMaxEnergy;
	EnergyGeneration = NewEnergyGeneration;
	Visibility = NewVisibility;
	
	if (Slices[0]->GetClass()->ImplementsInterface(USliceInterface::StaticClass()))
	{
		Execute_UpdateStatMaxes(Slices[0], MaxEnergy, MaxIntegrity);
	}
}
