// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "BaseSkyportSlice.generated.h"

class USliceDataAsset;

UCLASS()
class SUNDOWN4REAL_API ABaseSkyportSlice : public AActor
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	ABaseSkyportSlice();
	
	FVector GetBottomSocketLocation() const;
	FVector GetTopSocketLocation() const;
	FVector GetDockSocketLocation() const;
	FVector GetFloorSocketLocation() const;
	
	float GetBottomSocketZOffset() const;
	float GetTopSocketZOffset() const;
	
	FText GetSliceName() const;
	UTexture2D* GetIcon() const;
	USliceDataAsset* GetSliceDataAsset() const;
	
	void ConfirmPlacement();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	
	UPROPERTY(EditAnywhere)
	TObjectPtr<UStaticMeshComponent> SliceMesh = nullptr;

private:
	
	UPROPERTY();
	TArray<UMaterialInterface*> StaticMeshMaterials;
	
	UPROPERTY(EditDefaultsOnly, Category = "Building")
	UMaterial* PendingMaterial;
	
	UPROPERTY(EditDefaultsOnly, Category = "Building")
	USliceDataAsset* SliceDataAsset;
	
	UPROPERTY(EditDefaultsOnly, Category = "Building")
	FName TopSliceSocketName;
	
	UPROPERTY(EditDefaultsOnly, Category = "Building")
	FName DockSliceSocketName;
	
	UPROPERTY(EditDefaultsOnly, Category = "Building")
	FName FloorSliceSocketName;
	
	UPROPERTY(EditDefaultsOnly, Category = "Building")
	FName BottomSliceSocketName;
	
};