// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "Interaction/InteractionInterface/InteractionInterface.h"
#include "ShipPawn.generated.h"

class ASkyGameMode;
class ASkyportParent;
class USliceDataAsset;
class UGI_SkyInstance;
class ASunsuitController;

UCLASS()
class SUNDOWN4REAL_API AShipPawn : public APawn, public IInteractionInterface
{
	GENERATED_BODY()

public:
	// Sets default values for this pawn's properties
	AShipPawn();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
	
	UFUNCTION(BlueprintCallable)
	void TurnShip(float ActionValue);
	
	UFUNCTION(BlueprintCallable)
	void MoveShipForward(float ActionValue);
	
	UFUNCTION(BlueprintCallable)
	void MoveShipVertical(float ActionValue);
	
	UFUNCTION(BlueprintCallable)
	void ExitShip();
	
	UFUNCTION(BlueprintCallable)
	void UnDockShip();
	
	UFUNCTION(BlueprintCallable)
	void AddImpulse(FVector ImpulseToAdd);
	
	UFUNCTION()
	void CreateSkyport(USliceDataAsset* DockingDataAsset);
	
	void DockShip(FVector DockingLocation);

private:
	
	void StopShip();
	void OnShipDocked();
	void CalculateMovement();
	void CalculateIfInBounds();
	void CalculateEnergy();
	virtual void Interact(UInteractorComponent* InteractInstigator) override;
	virtual FString PickUpMessage() override { return PickupMessage; }
	
	UPROPERTY()
	UGI_SkyInstance* SkyInstance;
	
	UPROPERTY(EditAnywhere, Category = "Inventory")
	FString PickupMessage;
	
	UPROPERTY(EditAnywhere, Category = "Ship")
	TObjectPtr<UStaticMeshComponent> SliceMesh = nullptr;
	
	TWeakObjectPtr<ASunsuitController> PlayerController;
	TWeakObjectPtr<ACharacter> PlayerPawn;
	TWeakObjectPtr<ASkyGameMode> SkyGameMode;
	
	float Rotation;
	UPROPERTY(EditAnywhere, Category = "Rotation")
	float Rotation_AccelerationRate;
	UPROPERTY(EditAnywhere, Category = "Rotation")
	float Rotation_MaxSpeed;
	UPROPERTY(EditAnywhere, Category = "Rotation")
	float Rotation_DeccelerationRate;
	
	float ForwardMovement;
	float VerticalMovement;
	UPROPERTY(EditAnywhere, Category = "Movement")
	float Movement_AccelerationRate;
	UPROPERTY(EditAnywhere, Category = "Movement")
	float Movement_DeccelerationRate;
	UPROPERTY(EditAnywhere, Category = "Movement")
	float Movement_MaxSpeed;
	
	UPROPERTY(EditAnywhere, Category = "Movement")
	float UndockingImpulse;
	bool bShipDocked{ false };
	FVector Impulse;
	
	bool bOutsideOfBounds;
	
	UPROPERTY(EditAnywhere, Category = "Ship")
	float MaxEnergy;
	UPROPERTY(EditAnywhere, Category = "Ship")
	float EnergyDrainRate;
	UPROPERTY(EditAnywhere, Category = "Ship")
	float EnergyRecoupRate;
	
	float CurrentEnergy;
	
	UPROPERTY(EditAnywhere, Category = "Building")
	TSubclassOf<ASkyportParent> SkyportClass;
	
	UPROPERTY(EditAnywhere, Category = "Building")
	float SkyportSize;
	
};