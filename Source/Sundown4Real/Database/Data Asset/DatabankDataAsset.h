// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "DatabankDataAsset.generated.h"


class UImage;

UCLASS()
class SUNDOWN4REAL_API UDatabankDataAsset : public UDataAsset
{
	GENERATED_BODY()
	
public:
	
	bool GetIsDiscoveredByDefault() const { return bIsDiscoveredByDefault; }
	FText GetEntryName() const { return Name; }
	FText GetDescription() const { return Description; }
	UTexture2D* GetImage() const { return Image; }
	
private:
	
	UPROPERTY(EditAnywhere, Category = "Inventory")
	bool bIsDiscoveredByDefault;
	
	UPROPERTY(EditAnywhere, Category = "Inventory")
	FText Name;
	
	UPROPERTY(EditAnywhere, Category = "Inventory")
	FText Description;
	
	UPROPERTY(EditAnywhere, Category = "Inventory")
	TObjectPtr<UTexture2D> Image{nullptr};
	
};
