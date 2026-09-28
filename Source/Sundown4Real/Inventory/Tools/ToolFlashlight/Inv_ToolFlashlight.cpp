// Fill out your copyright notice in the Description page of Project Settings.


#include "Inv_ToolFlashlight.h"

#include "Components/SpotLightComponent.h"


// Sets default values
AInv_ToolFlashlight::AInv_ToolFlashlight()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	Spotlight = CreateDefaultSubobject<USpotLightComponent>(TEXT("Flashlight Light"));
}

// Called when the game starts or when spawned
void AInv_ToolFlashlight::BeginPlay()
{
	Super::BeginPlay();
	TurnOffFlashlight();
}

// Called every frame
void AInv_ToolFlashlight::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	
	if (bFlashlightOn)
	{
		if (GetToolEnergy() <= 0)
		{
			TurnOffFlashlight();
			return;
		}
		SetToolEnergy(GetToolEnergy()-FlashlightDrainRate);
	}
}

void AInv_ToolFlashlight::PrimaryUseTool()
{
	ToggleFlashlight();
}

void AInv_ToolFlashlight::SecondaryUseTool()
{
	if (HasAttachment(UVTag))
	{
		ToggleUV();
	}
}

void AInv_ToolFlashlight::ToggleFlashlight()
{
	if (bFlashlightOn)
	{
		TurnOffFlashlight();
	}
	else
	{
		TurnOnFlashlight();
	}
}

void AInv_ToolFlashlight::ToggleUV()
{
	if (bUVOn)
	{
		TurnOffFlashlight();
	}
	else
	{
		TurnOnUV();
	}
}

void AInv_ToolFlashlight::TurnOnUV()
{
	Spotlight->SetLightColor(UVColor);
	float Intensity = GetLightIntensity();
	Spotlight->SetIntensity(Intensity*UVLightMultiplyValue);
	Spotlight->SetAttenuationRadius(Intensity*AttenuationRadiusMultiplyValue);
	Spotlight->SetOuterConeAngle(GetLightRange());

	bUVOn = true;
	bFlashlightOn = false;
}


void AInv_ToolFlashlight::TurnOnFlashlight()
{
	Spotlight->SetLightColor(FlashlightColor);
	float Intensity = GetLightIntensity();
	Spotlight->SetIntensity(Intensity);
	Spotlight->SetAttenuationRadius(Intensity*AttenuationRadiusMultiplyValue);
	Spotlight->SetOuterConeAngle(GetLightRange());
	
	bFlashlightOn = true;
	bUVOn = false;
}

void AInv_ToolFlashlight::TurnOffFlashlight()
{
	Spotlight->SetIntensity(0);
	bFlashlightOn = false;
	bUVOn = false;
}

float AInv_ToolFlashlight::GetLightIntensity() const
{
	if (HasAttachment(IntensityTag))
	{
		if (HasAttachment(IntensityTag1))
		{
			return Intensity1;
		}
		if (HasAttachment(IntensityTag2))
		{
			return Intensity2;
		}
		if (HasAttachment(IntensityTag3))
		{
			return Intensity3;
		}
	}
	
	return FlashlightIntensity;
}

float AInv_ToolFlashlight::GetLightRange() const
{
	if (HasAttachment(RangeTag))
	{
		if (HasAttachment(RangeTag1))
		{
			return Range1;
		}
		if (HasAttachment(RangeTag2))
		{
			return Range2;
		}
		if (HasAttachment(RangeTag3))
		{
			return Range3;
		}
	}
	
	return FlashlightRange;
}
