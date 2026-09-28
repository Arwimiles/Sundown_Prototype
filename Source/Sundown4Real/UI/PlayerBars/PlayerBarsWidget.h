// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "PlayerBarsWidget.generated.h"


class UStatsComponent;
class ASunsuitCharacter;

UCLASS()
class SUNDOWN4REAL_API UPlayerBarsWidget : public UUserWidget
{
	GENERATED_BODY()
	
public:
	
	UFUNCTION(BlueprintGetter)
	float GetHungerPercent();
	UFUNCTION(BlueprintGetter)
	float GetThirstPercent();
	UFUNCTION(BlueprintGetter)
	float GetEnergyPercent();
	UFUNCTION(BlueprintGetter)
	float GetHealthPercent();
	
	void SetStatsComponent(UStatsComponent* Component) { StatComponent = Component; }
	
private:
	
	virtual auto NativeConstruct() -> void override;
	
	float GetPercent(float CurrentAmount, float& DisplayAmount, float MaxAmount);

	UPROPERTY()
	UStatsComponent* StatComponent;
	
	UPROPERTY(EditAnywhere);
	float BarSmoothRate;
	
	float DisplayHunger;
	float DisplayThirst;
	float DisplayEnergy;
	float DisplayHealth;
};
