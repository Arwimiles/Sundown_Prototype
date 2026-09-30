// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "Engine/DataAsset.h"
#include "DatabankDataAsset.generated.h"


class UImage;

UCLASS()
class SUNDOWN4REAL_API UDatabankDataAsset : public UDataAsset
{
	GENERATED_BODY()
	
public:
	
	bool GetIsDiscovered() const { return bIsDiscovered; }
	FText GetEntryName() const { return Name; }
	FText GetDescription() const { return Description; }
	UTexture2D* GetImage() const { return Image; }
	FGameplayTag GetDatabankTag() const { return DatabankTag; }
	
private:
	
	UPROPERTY(EditAnywhere, Category = "Inventory")
	bool bIsDiscovered;
	
	UPROPERTY(EditAnywhere, Category = "Inventory")
	FText Name;
	
	UPROPERTY(EditAnywhere, Category = "Inventory")
	FText Description;
	
	UPROPERTY(EditAnywhere, Category = "Inventory")
	TObjectPtr<UTexture2D> Image{nullptr};
	
	UPROPERTY(EditAnywhere, Category = "Inventory", meta = (Categories="Databank"))
	FGameplayTag DatabankTag;
	
};
