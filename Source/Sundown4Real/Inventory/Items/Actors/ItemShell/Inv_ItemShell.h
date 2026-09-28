// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Inv_ItemShell.generated.h"

class AInv_ItemActor;
class UInv_ItemDataAsset;

UCLASS()
class SUNDOWN4REAL_API AInv_ItemShell : public AActor
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	AInv_ItemShell();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;
	UInv_ItemDataAsset* PickRandomItem();
	
	UFUNCTION()
	void ItemRemoved();

private:
	
	void SpawnItem();
	void DelaySpawnItem();
	
	UPROPERTY(EditDefaultsOnly)
	float MinSpawnDelay;

	UPROPERTY(EditDefaultsOnly)
	float MaxSpawnDelay;
	
	UPROPERTY(EditAnywhere)
	TMap<UInv_ItemDataAsset*, int8> Items;
	
};
