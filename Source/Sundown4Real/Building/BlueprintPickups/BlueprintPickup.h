// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Interaction/InteractionInterface/InteractionInterface.h"
#include "BlueprintPickup.generated.h"

class UBuildingDataAsset;

UCLASS()
class SUNDOWN4REAL_API ABlueprintPickup : public AActor, public IInteractionInterface
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	ABlueprintPickup();
	
	virtual void BeginPlay() override;
	
	virtual void Interact(UInteractorComponent* InteractInstigator) override;
	virtual FString PickUpMessage() override { return PickupMessage; }

private:
	
	FString PickupMessage;
	
	UPROPERTY(EditDefaultsOnly, Category = "Inventory")
	FString PickupPrompt;
	
	UPROPERTY(EditAnywhere, Category = "Inventory")
	UBuildingDataAsset* BuildingDataAsset;

};
