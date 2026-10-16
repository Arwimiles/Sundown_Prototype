// Fill out your copyright notice in the Description page of Project Settings.


#include "SkyportStatsViewer.h"

#include "Components/TextBlock.h"

void USkyportStatsViewer::UpdateStats_Implementation(const float Integrity, const float Energy, const float VisibilityStat)
{
	ViewerIntegrity = Integrity;
	ViewerEnergy = Energy;
	ViewerVisibility = VisibilityStat;
	
	UpdateStats();
}

void USkyportStatsViewer::UpdateStatMaxes_Implementation(float MaxEnergy, float MaxIntegrity)
{
	ViewerMaxEnergy = MaxEnergy;
	ViewerMaxIntegrity = MaxIntegrity;
	
	UpdateStats();
}

void USkyportStatsViewer::UpdateStats()
{
	FString EnergyStr = FString(TEXT("Energy: "));
	EnergyStr.Append(FString::SanitizeFloat(ViewerEnergy));
	EnergyStr.Append(TEXT("/"));
	EnergyStr.Append(FString::SanitizeFloat(ViewerMaxEnergy));
	FText NewEnergy = FText::FromString(EnergyStr);
	
	FString IntegrityStr = FString(TEXT("Integrity: "));
	IntegrityStr.Append(FString::SanitizeFloat(ViewerIntegrity));
	IntegrityStr.Append(TEXT("/"));
	IntegrityStr.Append(FString::SanitizeFloat(ViewerMaxIntegrity));
	FText NewIntegrity = FText::FromString(IntegrityStr);
	
	FString VisibilityStr = FString(TEXT("Visibility: "));
	VisibilityStr.Append(FString::SanitizeFloat(ViewerVisibility));
	FText NewVisibility = FText::FromString(VisibilityStr);
	
	Text_Energy->SetText(NewEnergy);
	Text_Integrity->SetText(NewIntegrity);
	Text_Visibility->SetText(NewVisibility);
}
