// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Building/Interfaces/BuildingInterface/BuildingInterface.h"
#include "GameFramework/Actor.h"
#include "BuildingBase.generated.h"

UCLASS()
class SUNDOWN4REAL_API ABuildingBase : public AActor, public IBuildingInterface
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	ABuildingBase();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

private:
	
	UPROPERTY()
	TArray<UStaticMeshComponent*> AllStaticMeshes;
	
	UPROPERTY()
	TArray<UMaterialInterface*> AllStaticMeshMaterials;
	
	UPROPERTY(EditDefaultsOnly, Category = "Building")
	UMaterial* CanPlaceMaterial;
	
	UPROPERTY(EditDefaultsOnly, Category = "Building")
	UMaterial* CannotPlaceMaterial;
	
	UPROPERTY(EditDefaultsOnly, Category = "Building")
	TEnumAsByte<ECollisionChannel> TraceProfileName;
	
	virtual bool CanPlaceBuilding_Implementation() override;
	virtual void PlaceBuilding_Implementation() override;
	virtual void SetPlaceable_Implementation() override;
	virtual void SetNotPlaceable_Implementation() override;
	
};
