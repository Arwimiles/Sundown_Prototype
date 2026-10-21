// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Building/Interfaces/SliceInterface/SliceInterface.h"
#include "GameFramework/Actor.h"
#include "SkyportParent.generated.h"

class ASkyGameMode;
class AElevator;
class USpringArmComponent;
class UCameraComponent;
class ABaseSkyportSlice;
class USliceDataAsset;

UCLASS()
class SUNDOWN4REAL_API ASkyportParent : public AActor, public ISliceInterface
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	ASkyportParent();
	
	virtual void Tick(float DeltaSeconds) override;
	
	void CreateInitialSlices(USliceDataAsset* SliceDataAsset, FVector ShipLocation);
	
	ABaseSkyportSlice* SwapSlice(int Index, USliceDataAsset* SliceDataAsset, float Rotation);
	ABaseSkyportSlice* InsertSlice(int Index, USliceDataAsset* SliceDataAsset, float Rotation);
	void RemoveSliceSimple(ABaseSkyportSlice* SliceToRemove);
	void RemoveSlice(ABaseSkyportSlice* SliceToRemove);
	void RotateSlice(ABaseSkyportSlice* Slice, float Rotation);
	
	void SnapSlice(ABaseSkyportSlice* Slice);
	void RefreshSlicePositions(int IndexOfSliceToStartAt);
	void RecalculateStats();
	
	void SetCameraLocation();
	void RotateCamera(FVector2D Rotation);
	void RotateCameraEnded();
	
	TArray<TObjectPtr<ABaseSkyportSlice>> GetSlices() { return Slices; }
	float GetSliceFloor(int Index);

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

private:
	
	TTuple<float, float> GetSkyportHeight();
	
	ABaseSkyportSlice* SpawnSlice(USliceDataAsset* SliceDataAsset);
	
	TWeakObjectPtr<ASkyGameMode> SkyGameMode;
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
	UPROPERTY(EditAnywhere, Category = "Building")
	USliceDataAsset* DefaultBaseDataAsset;
	UPROPERTY(EditAnywhere, Category = "Building")
	TSubclassOf<AElevator> ElevatorClass;
	
	UPROPERTY(EditAnywhere, Category = "Building")
	float MaxEnergyToEnergyGenMultiplyValue;
	
	UPROPERTY(EditDefaultsOnly, Category = "Building")
	float VerticalPositionMultiplier;
	UPROPERTY(EditDefaultsOnly, Category = "Building")
	float HeightMultiplier;
	
	float CurrentEnergy;
	float CurrentIntegrity;
	
	float MaxIntegrity;
	float MaxEnergy;
	float EnergyGeneration;
	float Visibility;

	
	bool bAlreadyRotating { false };
	FRotator RotationBeforeRotating;
};
