// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Interaction/InteractionInterface/InteractionInterface.h"
#include "Inv_CraftingComponent.generated.h"


UCLASS(ClassGroup=(Custom), Blueprintable, meta=(BlueprintSpawnableComponent))
class SUNDOWN4REAL_API UInv_CraftingComponent : public UActorComponent, public IInteractionInterface
{
	GENERATED_BODY()

public:
	// Sets default values for this component's properties
	UInv_CraftingComponent();
	
	UPROPERTY(EditAnywhere, Category = "Crafting")
	FString PickupMessage;

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;
	
private:
	virtual FString PickUpMessage() override { return PickupMessage; }
	virtual void Interact(UInv_InteractorComponent* InteractInstigator) override;
	
};