// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "StructUtils/InstancedStruct.h"
#include "UObject/Class.h"
#include "CraftingMenuStruct.generated.h"


class UInv_CraftedItemDataAsset;

USTRUCT(BlueprintType)
struct FCraftingStruct
{
	GENERATED_BODY()
	
public:
	
	FText GetName() const { return Name; }
	TArray<TInstancedStruct<FCraftingStruct>> GetExpandableLists() const { return ExpandableLists; }
	TArray<UInv_CraftedItemDataAsset*> GetExpandableButtons() const { return ExpandableButtons; }

private:
	
	UPROPERTY(EditAnywhere, Category = "Databank")
	FText Name;
	
	UPROPERTY(EditAnywhere, Category = "Databank")
	TArray<TInstancedStruct<FCraftingStruct>> ExpandableLists;
	
	UPROPERTY(EditAnywhere, Category = "Databank")
	TArray<UInv_CraftedItemDataAsset*> ExpandableButtons;
	
};
