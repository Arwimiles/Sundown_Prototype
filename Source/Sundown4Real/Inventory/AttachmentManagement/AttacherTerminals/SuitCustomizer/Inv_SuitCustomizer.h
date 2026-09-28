// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Interaction/InteractionInterface/InteractionInterface.h"
#include "Inv_SuitCustomizer.generated.h"

UCLASS()
class SUNDOWN4REAL_API AInv_SuitCustomizer : public AActor, public IInteractionInterface
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	AInv_SuitCustomizer();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

private:
	
	virtual void Interact(UInv_InteractorComponent* InteractInstigator) override;
	virtual FString PickUpMessage() override { return PickupMessage; }
	
	UPROPERTY(EditAnywhere, Category = "Inventory")
	FString PickupMessage;
};
