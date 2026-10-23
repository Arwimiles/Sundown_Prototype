// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Building/Interfaces/BuildingInterface/BuildingInterface.h"
#include "Components/ActorComponent.h"
#include "ToolBuilderComponent.generated.h"

class UInteriorModuleDataAsset;
class UExteriorStructureDataAsset;
class ASunsuitController;
class UToolBuilderMenu;

enum class EPendingBuildingType : uint8
{
	Floor,
	Wall,
	Exterior,
};

UCLASS(ClassGroup=(Custom), Blueprintable, meta=(BlueprintSpawnableComponent))
class SUNDOWN4REAL_API UToolBuilderComponent : public UActorComponent, public IBuildingInterface
{
	GENERATED_BODY()

public:
	// Sets default values for this component's properties
	UToolBuilderComponent();
	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;
	
	UFUNCTION()
	void SpawnNewInteriorModule(UInteriorModuleDataAsset* InteriorModuleDataAsset);
	
	UFUNCTION()
	void SpawnNewExteriorStructure(UExteriorStructureDataAsset* ExteriorStructureDataAsset);
	
	void PrimaryUse();
	void CancelPendingBuilding();
	void SecondaryUse();
	void AxisUse(float InputValue);
	void BuilderToolUnqeuiped();
	
protected:
	// Called when the game starts
	virtual void BeginPlay() override;

private:
	
	FHitResult RaycastSkyport() const;
	void DetermineIfBuildingIsPlaceable();
	void SetBuildingLocation();
	void ConstructToolBuilderMenu();
	void ToggleToolBuildingMenu();
	void CloseToolBuildingMenu();
	void OpenToolBuildingMenu();

	bool bBuilderMenuOpen;
	bool bCanPlaceBuilding;
	bool bBuildingOnCorrectSurface;
	int BuildingRotation;
	EPendingBuildingType PendingBuildingType;

	TWeakObjectPtr<ASunsuitController> OwningController;

	UPROPERTY()
	TObjectPtr<AActor> PendingBuilding;
	
	UPROPERTY(EditAnywhere, Category = "Building")
	TSubclassOf<UToolBuilderMenu> ToolBuilderMenuClass;
	
	UPROPERTY()
	TObjectPtr<UToolBuilderMenu> ToolBuilderMenu;
	
	UPROPERTY(EditAnywhere, Category = "Building")
	float MaxInteractionRange;
	
	UPROPERTY(EditAnywhere, Category = "Building")
	float HoverLocationDistance;
	
	UPROPERTY(EditAnywhere, Category = "Building")
	float RotationIncrements;
	
	UPROPERTY(EditAnywhere, Category = "Building")
	double NormalTolerance { .003 };

};
