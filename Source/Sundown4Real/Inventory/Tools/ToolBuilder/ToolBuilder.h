// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Building/Interfaces/BuildingInterface/BuildingInterface.h"
#include "Inventory/Tools/ToolActor/Inv_ToolActor.h"
#include "ToolBuilder.generated.h"

class UToolBuilderMenu;
class UExteriorStructureDataAsset;
class UInteriorModuleDataAsset;

enum class EPendingBuildingType : uint8
{
	Floor,
	Wall,
	Exterior,
};

UCLASS()
class SUNDOWN4REAL_API AToolBuilder : public AInv_ToolActor, public IBuildingInterface
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	AToolBuilder();
	
	// Called every frame
	virtual void Tick(float DeltaTime) override;
	
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
	
	UFUNCTION(BlueprintCallable, Category = "Building")
	void SpawnNewInteriorModule(UInteriorModuleDataAsset* InteriorModuleDataAsset);
	
	UFUNCTION(BlueprintCallable, Category = "Building")
	void SpawnNewExteriorStructure(UExteriorStructureDataAsset* ExteriorStructureDataAsset);
	
protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

private:
	
	virtual void PrimaryUseTool() override;
    virtual void SecondaryUseTool() override;
    virtual void AxisUseTool(float InputValue) override;
    
    FHitResult RaycastSkyport() const;
    void DetermineIfBuildingIsPlaceable();
    void SetBuildingLocation();
	
	void ToggleMenu();
	void OpenMenu();
	void CloseMenu();
	UToolBuilderMenu* GetBuilderMenu();
	
	bool bBuilderMenuOpen;
	bool bCanPlaceBuilding;
	bool bBuildingOnCorrectSurface;
	int BuildingRotation;
	EPendingBuildingType PendingBuildingType;

	UPROPERTY()
	TObjectPtr<AActor> PendingBuilding;
	
	UPROPERTY(EditAnywhere, Category = "Building")
	float MaxInteractionRange;
	
	UPROPERTY(EditAnywhere, Category = "Building")
	float HoverLocationDistance;
	
	UPROPERTY(EditAnywhere, Category = "Building")
	float RotationIncrements;
	
	UPROPERTY(EditAnywhere, Category = "Building")
	double NormalTolerance { .003 };
	
	UPROPERTY(EditAnywhere, Category = "Building")
	UInteriorModuleDataAsset* DebugDataAsset;
	
	UPROPERTY(EditAnywhere, Category = "Building")
	TSubclassOf<UToolBuilderMenu> ToolBuilderMenuClass;
	
	UPROPERTY()
	TObjectPtr<UToolBuilderMenu> ToolBuilderMenu;
	
};
