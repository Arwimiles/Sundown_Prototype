// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Class.h"
#include "ScanningStruct.generated.h"

class UInv_ItemDataAsset;
class UDatabankDataAsset;

USTRUCT(BlueprintType)
struct FScanningStruct
{
	GENERATED_BODY()
	
public:
	
	void SetIsScannable(const bool IsScannable) { bScannable = IsScannable; }
	
	FString GetScanPrompt() const { return ScanPrompt; }
	UAnimMontage* GetSelfMontage() const { return SelfMontage; }
	UDatabankDataAsset* GetDatabankDataAsset() const { return DatabankDataAsset; }
	
private:
	
	// Determines whether this thing is currently scannable
	UPROPERTY()
	bool bScannable = true;
	
	// The animation montage this thing should play upon being scanning
	UPROPERTY(EditDefaultsOnly, Category = "Scanning")
	UAnimMontage* SelfMontage = nullptr;

	// The databank entry scanning this thing will unlock
	UPROPERTY(EditDefaultsOnly, Category = "Scanning")
	UDatabankDataAsset* DatabankDataAsset = nullptr;
	
	// The message that goes before this things name when you are looking at it to scan
	UPROPERTY(EditDefaultsOnly, Category = "Scanning")
	FString ScanPrompt;
};

USTRUCT(BlueprintType)
struct FCreatureScanningStruct : public FScanningStruct
{
	GENERATED_BODY()
	
public:
	
	UAnimMontage* GetPlayerMontage() const { return PlayerMontage; }
	UInv_ItemDataAsset* GetItemDataAsset() const { return ItemDataAsset; }
	
private:
	
	// The animation montage the player should play when this is scanned
	UPROPERTY(EditDefaultsOnly, Category = "Scanning")
	UAnimMontage* PlayerMontage = nullptr;
	
	// The item to give the player upon scanning this thing
	UPROPERTY(EditDefaultsOnly, Category = "Scanning")
	UInv_ItemDataAsset* ItemDataAsset = nullptr;
	
};
