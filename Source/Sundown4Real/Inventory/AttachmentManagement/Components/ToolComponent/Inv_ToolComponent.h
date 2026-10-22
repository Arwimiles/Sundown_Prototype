// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Inv_ToolComponent.generated.h"

class UInv_InventoryItem;
struct FInv_ToolFragment;
struct FInv_ItemManifest;
struct FGameplayTag;
class UInv_PlayerInventoryComponent;
class AInv_ToolActor;

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent), Blueprintable)
class SUNDOWN4REAL_API UInv_ToolComponent : public UActorComponent
{
	GENERATED_BODY()
	
public:
	
	void PrimaryUseTool();
	void SecondaryUseTool();
	void AxisUseTool(float InputValue);

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

private:
	
	TWeakObjectPtr<USkeletalMeshComponent> OwningSkeletalMesh;
	TWeakObjectPtr<UInv_PlayerInventoryComponent> InventoryComponent;
	TWeakObjectPtr<APlayerController> OwningPlayerController;
	
	UFUNCTION()
	void ToolEquipped(UInv_InventoryItem* EquippedItem);
	
	UFUNCTION()
	void ToolUnequipped(UInv_InventoryItem* UnequippedItem);
	
	void InitPlayerController();
	void InitInventoryComponent();
	AInv_ToolActor* SpawnEquippedActor(FInv_ToolFragment* ToolFragment, const FInv_ItemManifest& Manifest, USkeletalMeshComponent* AttachMesh);
	
	UPROPERTY()
	TObjectPtr<AInv_ToolActor> EquippedActor;
	
	void RemoveEquippedActor();
	
	UFUNCTION()
	void OnPossessedPawnChange(APawn* OldPawn, APawn* NewPawn);
};
