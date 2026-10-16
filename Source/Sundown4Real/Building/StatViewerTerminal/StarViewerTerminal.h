// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Building/Interfaces/SliceInterface/SliceInterface.h"
#include "GameFramework/Actor.h"
#include "StarViewerTerminal.generated.h"

class UWidgetComponent;
class USkyportStatsViewer;

UCLASS()
class SUNDOWN4REAL_API AStarViewerTerminal : public AActor, public ISliceInterface
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	AStarViewerTerminal();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;
	
private:
	
	virtual void UpdateStats_Implementation(float Integrity, float Energy, float Visibility) override;
	virtual void UpdateStatMaxes_Implementation(float MaxEnergy, float MaxIntegrity) override;
	
	UPROPERTY(EditAnywhere)
	TObjectPtr<UWidgetComponent> WidgetComponent;
	
	UPROPERTY(EditAnywhere, Category = "Building")
	TSubclassOf<USkyportStatsViewer> SkyportStatsViewerClass;
};
