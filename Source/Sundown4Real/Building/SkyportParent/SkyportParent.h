// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "SkyportParent.generated.h"

class USpringArmComponent;
class UCameraComponent;
class ABaseSkyportSlice;
class USliceDataAsset;

UCLASS()
class SUNDOWN4REAL_API ASkyportParent : public AActor
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	ASkyportParent();
	
	void AddBasePlatform(USliceDataAsset* SliceDataAsset);
	void CreateDockingPlatform(USliceDataAsset* SliceDataAsset);
	
	ABaseSkyportSlice* SwapSlice(int Index, USliceDataAsset* SliceDataAsset, float Rotation);
	ABaseSkyportSlice* InsertSlice(int Index, USliceDataAsset* SliceDataAsset, float Rotation);
	void RemoveSliceSimple(ABaseSkyportSlice* SliceToRemove);
	void RemoveSlice(ABaseSkyportSlice* SliceToRemove);
	void RotateSlice(int Index, float Rotation);
	
	void SnapSlice(ABaseSkyportSlice* Slice);
	void RefreshSlicePositions(int IndexOfSliceToStartAt);
	
	void SetCameraLocation();
	void RotateCamera(FVector2D Rotation);
	void RotateCameraEnded();
	
	TArray<TObjectPtr<ABaseSkyportSlice>> GetSlices() { return Slices; }

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

private:
	
	TArray<TObjectPtr<ABaseSkyportSlice>> Slices;
	
	UPROPERTY(EditAnywhere)
	TObjectPtr<UCameraComponent> SkyportCamera = nullptr;
	
	UPROPERTY(EditAnywhere)
	TObjectPtr<USpringArmComponent> SpringArmComponent = nullptr;
	
	UPROPERTY(EditAnywhere, Category = "Building")
	float CameraDistanceMultiplier;
	UPROPERTY(EditAnywhere, Category = "Building")
	float CameraDistanceOffset;
	UPROPERTY(EditAnywhere, Category = "Building")
	float CameraOrbitSpeed { 1 };
	
	bool bAlreadyRotating { false };
	FRotator RotationBeforeRotating;
};
