// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "Interaction/InteractionInterface/InteractionInterface.h"
#include "StructUtils/InstancedStruct.h"
#include "ParentCreaturePawn.generated.h"

struct FCreatureScanningStruct;
class UDatabankDataAsset;

UCLASS()
class SUNDOWN4REAL_API AParentCreaturePawn : public APawn, public IInteractionInterface
{
	GENERATED_BODY()

public:
	// Sets default values for this pawn's properties
	AParentCreaturePawn();

	// Called every frame
	virtual void Tick(float DeltaTime) override;
	
	virtual FString PickUpMessage() override { return ScanMessage; }
	virtual void Interact(UInteractorComponent* InteractInstigator) override;

protected:
	
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	
	UPROPERTY(EditAnywhere, Category = "Creature")
	TInstancedStruct<FCreatureScanningStruct> ScanningInfo;
	
private:
	
	FString ScanMessage;
	
};
