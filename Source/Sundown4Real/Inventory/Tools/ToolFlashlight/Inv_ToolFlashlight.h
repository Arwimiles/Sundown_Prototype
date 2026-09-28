// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Inventory/Tools/ToolActor/Inv_ToolActor.h"
#include "Inv_ToolFlashlight.generated.h"

class USpotLightComponent;

UCLASS()
class SUNDOWN4REAL_API AInv_ToolFlashlight : public AInv_ToolActor
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	AInv_ToolFlashlight();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;
	
private:
	
	virtual void PrimaryUseTool() override;
	virtual void SecondaryUseTool() override;
	
	void ToggleFlashlight();
	void TurnOnFlashlight();
	void TurnOffFlashlight();
	void ToggleUV();
	void TurnOnUV();
	
	float GetLightIntensity() const;
	float GetLightRange() const;
	
	UPROPERTY(EditDefaultsOnly, Category = "Inventory")
	float FlashlightIntensity;
	UPROPERTY(EditDefaultsOnly, Category = "Inventory")
	float FlashlightRange;
	UPROPERTY(EditDefaultsOnly, Category = "Inventory")
	float FlashlightDrainRate;
	UPROPERTY(EditDefaultsOnly, Category = "Inventory")
	float AttenuationRadiusMultiplyValue;
	UPROPERTY(EditDefaultsOnly, Category = "Inventory")
	FLinearColor FlashlightColor;
	UPROPERTY(EditDefaultsOnly, Category = "Inventory")
	FLinearColor UVColor;
	UPROPERTY(EditDefaultsOnly, Category = "Inventory")
	float UVLightMultiplyValue;
	
	UPROPERTY(EditDefaultsOnly, Category = "Inventory")
	float Intensity1;
	UPROPERTY(EditDefaultsOnly, Category = "Inventory")
	float Intensity2;
	UPROPERTY(EditDefaultsOnly, Category = "Inventory")
	float Intensity3;
	
	UPROPERTY(EditDefaultsOnly, Category = "Inventory")
	float Range1;
	UPROPERTY(EditDefaultsOnly, Category = "Inventory")
	float Range2;
	UPROPERTY(EditDefaultsOnly, Category = "Inventory")
	float Range3;
	
	UPROPERTY(EditDefaultsOnly, Category = "GameplayTags")
	FGameplayTag IntensityTag;
	UPROPERTY(EditDefaultsOnly, Category = "GameplayTags")
	FGameplayTag IntensityTag1;
	UPROPERTY(EditDefaultsOnly, Category = "GameplayTags")
	FGameplayTag IntensityTag2;
	UPROPERTY(EditDefaultsOnly, Category = "GameplayTags")
	FGameplayTag IntensityTag3;
	
	UPROPERTY(EditDefaultsOnly, Category = "GameplayTags")
	FGameplayTag RangeTag;
	UPROPERTY(EditDefaultsOnly, Category = "GameplayTags")
	FGameplayTag RangeTag1;
	UPROPERTY(EditDefaultsOnly, Category = "GameplayTags")
	FGameplayTag RangeTag2;
	UPROPERTY(EditDefaultsOnly, Category = "GameplayTags")
	FGameplayTag RangeTag3;
	
	UPROPERTY(EditDefaultsOnly, Category = "GameplayTags")
	FGameplayTag UVTag;
	
	bool bFlashlightOn { false };
	bool bUVOn { false };
	
	UPROPERTY(EditAnywhere)
	TObjectPtr<USpotLightComponent> Spotlight = nullptr;
};
