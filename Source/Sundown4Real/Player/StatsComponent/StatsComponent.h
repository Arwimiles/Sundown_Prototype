// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "StatsComponent.generated.h"


UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent), Blueprintable)
class SUNDOWN4REAL_API UStatsComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	// Sets default values for this component's properties
	UStatsComponent();
	
	void DrainHunger();
	void DrainThirst();
	void DrainEnergy();
	void AddHunger(float AmountToAdd);
	void AddThirst(float AmountToAdd);
	void AddHealth(float AmountToAdd);
	void AddEnergy(float AmountToAdd);
	
	float GetHunger() const { return Hunger; }
	float GetThirst() const { return Thirst; }
	float GetHealth() const { return Health; }
	float GetEnergy() const { return Energy; }
	float GetMaxHunger() const { return HungerMax; }
	float GetMaxThirst() const { return ThirstMax; }
	float GetMaxHealth() const { return HealthMax; }
	float GetMaxEnergy() const { return EnergyMax; }
	
	virtual void TickComponent(float DeltaTime, enum ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

private:
	
	float Hunger { 100 };
	float Thirst { 100 };
	float Energy { 100 };
	float Health { 100 };
	
	UPROPERTY(EditAnywhere)
	float HungerDrainRate = 0;
	
	UPROPERTY(EditAnywhere)
	float HungerMax = 0;
	
	UPROPERTY(EditAnywhere)
	float ThirstDrainRate = 0;
	
	UPROPERTY(EditAnywhere)
	float ThirstMax = 0;
	
	UPROPERTY(EditAnywhere)
	float EnergyDrainRate = 0;
	
	UPROPERTY(EditAnywhere)
	float EnergyMax = 0;
	
	UPROPERTY(EditAnywhere)
	float HealthMax = 0;
};
