// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "DiscoverabilityComponent.generated.h"


class UDatabankDataAsset;
class UBuildingDataAsset;

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent), Blueprintable)
class SUNDOWN4REAL_API UDiscoverabilityComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	// Sets default values for this component's properties
	UDiscoverabilityComponent();
	
	void DiscoverDatabankEntry(UDatabankDataAsset* DatabankDataAsset);
	void DiscoverBuildingRecipe(UBuildingDataAsset* BuildingDataAsset);
	
	bool IsDatabankEntryDiscovered(const UDatabankDataAsset* DatabankDataAsset);
	bool IsBuildingRecipeDiscovered(const UBuildingDataAsset* BuildingDataAsset);
	
protected:
	// Called when the game starts
	virtual void BeginPlay() override;

private:
	
	void PopulateDatabankCatalogue();
	void PopulateBuildingCatalogue();
	
	UPROPERTY()
	TMap<UDatabankDataAsset*, bool> DatabankCatalogue;
	
	UPROPERTY()
	TMap<UBuildingDataAsset*, bool> BuildingCatalogue;
	
};
