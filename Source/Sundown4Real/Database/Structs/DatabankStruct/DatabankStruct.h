// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "StructUtils/InstancedStruct.h"
#include "UObject/Class.h"
#include "DatabankStruct.generated.h"


class UDatabankDataAsset;

USTRUCT(BlueprintType)
struct FDatabankStruct
{
	GENERATED_BODY()
	
public:
	
	FText GetName() const { return Name; }
	TArray<TInstancedStruct<FDatabankStruct>> GetExpandableLists() const { return ExpandableLists; }
	TArray<UDatabankDataAsset*> GetExpandableButtons() const { return ExpandableButtons; }

private:
	
	UPROPERTY(EditAnywhere, Category = "Databank")
	FText Name;
	
	UPROPERTY(EditAnywhere, Category = "Databank")
    TArray<TInstancedStruct<FDatabankStruct>> ExpandableLists;
	
	UPROPERTY(EditAnywhere, Category = "Databank")
    TArray<UDatabankDataAsset*> ExpandableButtons;
	
};
