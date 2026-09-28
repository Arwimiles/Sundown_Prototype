// Fill out your copyright notice in the Description page of Project Settings.


#include "PlayerBarsWidget.h"

#include "Player/StatsComponent/StatsComponent.h"

float UPlayerBarsWidget::GetHungerPercent()
{
	if (!IsValid(StatComponent)) return 0;
	const float CurrentHunger = StatComponent->GetHunger();
	const float MaxHunger = StatComponent->GetMaxHunger();
	return GetPercent(CurrentHunger, DisplayHunger, MaxHunger);
}

float UPlayerBarsWidget::GetThirstPercent()
{
	if (!IsValid(StatComponent)) return 0;
	const float CurrentThirst = StatComponent->GetThirst();
	const float MaxThirst = StatComponent->GetMaxThirst();
	return GetPercent(CurrentThirst, DisplayHunger, MaxThirst);
}

float UPlayerBarsWidget::GetEnergyPercent()
{
	if (!IsValid(StatComponent)) return 0;
	const float CurrentEnergy = StatComponent->GetEnergy();
	const float MaxEnergy = StatComponent->GetMaxEnergy();
	return GetPercent(CurrentEnergy, DisplayHunger, MaxEnergy);
}

float UPlayerBarsWidget::GetHealthPercent()
{
	if (!IsValid(StatComponent)) return 0;
	const float CurrentHealth = StatComponent->GetHealth();
	const float MaxHealth = StatComponent->GetMaxHealth();
	return GetPercent(CurrentHealth, DisplayHunger, MaxHealth);
}

void UPlayerBarsWidget::NativeConstruct()
{
	Super::NativeConstruct();
	
	StatComponent = GetOwningPlayer()->FindComponentByClass<UStatsComponent>();
}

float UPlayerBarsWidget::GetPercent(float CurrentAmount, float& DisplayAmount, float MaxAmount)
{
	DisplayAmount = FMath::Lerp(CurrentAmount, DisplayAmount, BarSmoothRate);
	return DisplayAmount / MaxAmount;
}
