// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Building/Interfaces/SliceInterface/SliceInterface.h"
#include "SkyportStatsViewer.generated.h"


class UTextBlock;

UCLASS()
class SUNDOWN4REAL_API USkyportStatsViewer : public UUserWidget, public ISliceInterface
{
	GENERATED_BODY()
	
public:
	
	virtual void UpdateStatMaxes_Implementation(float MaxEnergy, float MaxIntegrity) override;
	virtual void UpdateStats_Implementation(float Integrity, float Energy, float VisibilityStat) override;

	void UpdateStats();
	
private:
	
	float ViewerIntegrity;
	float ViewerEnergy;
	float ViewerVisibility;
	float ViewerMaxIntegrity;
	float ViewerMaxEnergy;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> Text_Energy;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> Text_Integrity;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> Text_Visibility;

};
