// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Interaction/InteractionInterface/InteractionInterface.h"
#include "SkyportElevatorButton.generated.h"

class AElevator;

UENUM(BlueprintType)
enum class EELevatorButtonType : uint8
{
	Up,
	Down
};

UCLASS()
class SUNDOWN4REAL_API ASkyportElevatorButton : public AActor, public IInteractionInterface
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	ASkyportElevatorButton();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	
private:
	
	virtual void Interact(UInteractorComponent* InteractInstigator) override;
	virtual FString PickUpMessage() override { return PickupMessage; }
	
	TWeakObjectPtr<AElevator> ElevatorParent;
	
	UPROPERTY(EditAnywhere, Category = "Building")
	EELevatorButtonType ElevatorButtonType;
	
	UPROPERTY(EditAnywhere, Category = "Building")
	FString PickupMessage;
	
};
