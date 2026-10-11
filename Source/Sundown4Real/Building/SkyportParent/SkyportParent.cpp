// Fill out your copyright notice in the Description page of Project Settings.


#include "SkyportParent.h"

#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Building/DataAssets/SliceDataAsset/SliceDataAsset.h"
#include "Building/Slices/BaseSlice/BaseSkyportSlice.h"


// Sets default values
ASkyportParent::ASkyportParent()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;

	USceneComponent* RootSceneComponent = CreateDefaultSubobject<USceneComponent>(TEXT("Root Component"));
	SetRootComponent(RootSceneComponent);

	SpringArmComponent = CreateDefaultSubobject<USpringArmComponent>(TEXT("Camera Parent"));
	SpringArmComponent->SetupAttachment(RootComponent);

	SkyportCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("Skyport Camera"));
	SkyportCamera->SetupAttachment(SpringArmComponent);
}

// Called when the game starts or when spawned
void ASkyportParent::BeginPlay()
{
	Super::BeginPlay();
	
	SetActorRotation(FRotator(0,0,0));
}

void ASkyportParent::CreateInitialSlices(USliceDataAsset* DockingDataAsset, FVector ShipLocation)
{
	ABaseSkyportSlice* DockingSlice = SpawnSlice(DockingDataAsset);
	DockingSlice->ConfirmPlacement();
	Slices.Add(DockingSlice);
	
	// Align the skyport to the ship before doing anything else
	float AlignedZ = ShipLocation.Z - DockingSlice->GetDockSocketLocation().GetLocation().Z;
	SetActorLocation(FVector(ShipLocation.X, ShipLocation.Y, AlignedZ));
	
	ABaseSkyportSlice* BaseSlice = SpawnSlice(DefaultBaseDataAsset);
	BaseSlice->ConfirmPlacement();
	Slices.Add(BaseSlice);
	
	SnapSlice(BaseSlice);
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

void ASkyportParent::RotateSlice(int Index, float Rotation)
{
	Slices[Index]->SetActorRotation(FRotator(0,Rotation,0));
}

void ASkyportParent::SnapSlice(ABaseSkyportSlice* Slice)
{
	int IndexOfThisSlice = Slices.Find(Slice);
	
	const ABaseSkyportSlice* SliceOnTop = Slices[IndexOfThisSlice - 1];
	const FTransform SliceBottom = SliceOnTop->GetBottomSocketLocation();
	float ZOffset = Slice->GetTopSocketZOffset();
	
	Slice->SetActorRelativeLocation(FVector3d(SliceBottom.GetLocation().X, SliceBottom.GetLocation().Y, SliceBottom.GetLocation().Z - ZOffset));
}

void ASkyportParent::RefreshSlicePositions(int IndexOfSliceToStartAt)
{
	for (int i = IndexOfSliceToStartAt; i < Slices.Num(); i++)
	{
		SnapSlice(Slices[i]);
	}
	
	SetCameraLocation();
}

void ASkyportParent::SetCameraLocation()
{
	float TopOfSkyport = Slices[0]->GetTopSocketLocation().GetLocation().Z;
	float BottomOfSkyport = Slices.Last()->GetBottomSocketLocation().GetLocation().Z;
	float MiddleOfSkyport = (TopOfSkyport + BottomOfSkyport) / 2;
	
	SpringArmComponent->SetWorldLocation(FVector3d(SpringArmComponent->GetComponentLocation().X, SpringArmComponent->GetComponentLocation().Y, (MiddleOfSkyport)));
	
	SpringArmComponent->TargetArmLength = ((TopOfSkyport - BottomOfSkyport) * CameraDistanceMultiplier) + CameraDistanceOffset;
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
	ABaseSkyportSlice* NewSlice = GetWorld()->SpawnActor<ABaseSkyportSlice>(SliceDataAsset->GetItemManifest().GetActorClass());
	NewSlice->AttachToActor(this, FAttachmentTransformRules(EAttachmentRule::KeepRelative, false));
	return NewSlice;
}