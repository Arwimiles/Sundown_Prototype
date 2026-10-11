// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Interaction/InteractionInterface/InteractionInterface.h"
#include "SkyportCreatorTerminal.generated.h"

class USkyportCreatorMenu;

UCLASS()
class SUNDOWN4REAL_API ASkyportConstructTerminal : public AActor, public IInteractionInterface
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	ASkyportConstructTerminal();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

private:
	
	virtual void Interact(UInteractorComponent* InteractInstigator) override;
	virtual FString PickUpMessage() override { return PickupMessage; }
	
	UPROPERTY(EditAnywhere, Category = "Building")
	FString PickupMessage;
	
	UPROPERTY(EditAnywhere, Category = "Building")
	TSubclassOf<USkyportCreatorMenu> SkyportCreatorMenuClass;	
};
