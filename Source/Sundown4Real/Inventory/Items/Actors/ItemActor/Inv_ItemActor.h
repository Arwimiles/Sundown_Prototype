// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Inv_ItemActor.generated.h"

UCLASS()
class SUNDOWN4REAL_API AInv_ItemActor : public AActor
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	AInv_ItemActor();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	
public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;
	
	/**
	* Called when this item has been dropped from the players inventory
	*/
	UFUNCTION(BlueprintImplementableEvent, Category = "Inventory")
	void DropItem();
};
