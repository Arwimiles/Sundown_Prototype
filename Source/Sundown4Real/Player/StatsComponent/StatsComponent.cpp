// Fill out your copyright notice in the Description page of Project Settings.


#include "StatsComponent.h"


// Sets default values for this component's properties
UStatsComponent::UStatsComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

}

void UStatsComponent::TickComponent(float DeltaTime, enum ELevelTick TickType,
										FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	
	DrainEnergy();
	DrainHunger();
	DrainThirst();
}

void UStatsComponent::AddHunger(float AmountToAdd)
{
	float NewAmount = Hunger + AmountToAdd;
	Hunger = FMath::Clamp(NewAmount, 0, HungerMax);
}

void UStatsComponent::AddThirst(float AmountToAdd)
{
	float NewAmount = Thirst + AmountToAdd;
	Thirst = FMath::Clamp(NewAmount, 0, ThirstMax);
}

void UStatsComponent::AddHealth(float AmountToAdd)
{
	float NewAmount = Health + AmountToAdd;
	Health = FMath::Clamp(NewAmount, 0, HealthMax);
}

void UStatsComponent::AddEnergy(float AmountToAdd)
{
	float NewAmount = Energy + AmountToAdd;
	Energy = FMath::Clamp(NewAmount, 0, EnergyMax);
}

void UStatsComponent::DrainHunger()
{
	float NewAmount = Hunger - HungerDrainRate;
	Hunger = FMath::Clamp(NewAmount, 0, HungerMax);

}

void UStatsComponent::DrainThirst()
{
	float NewAmount = Thirst - ThirstDrainRate;
	Thirst = FMath::Clamp(NewAmount, 0, ThirstMax);
}

void UStatsComponent::DrainEnergy()
{
	float NewAmount = Energy - EnergyDrainRate;
	Energy = FMath::Clamp(NewAmount, 0, EnergyMax);
}
