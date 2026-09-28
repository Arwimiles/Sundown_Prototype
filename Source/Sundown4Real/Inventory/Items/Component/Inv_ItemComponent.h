// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Interaction/InteractionInterface/InteractionInterface.h"
#include "Inventory/Items/Manifest/Inv_ItemManifest.h"
#include "Inv_ItemComponent.generated.h"


DECLARE_DYNAMIC_MULTICAST_DELEGATE(FItemPickedUp);

class UInv_ItemDataAsset;

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent), Blueprintable)
class SUNDOWN4REAL_API UInv_ItemComponent : public UActorComponent, public IInteractionInterface
{
	GENERATED_BODY()

public:
	// Sets default values for this component's properties
	UInv_ItemComponent();
	virtual void GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const override;
	
	void InitItemManifest(FInv_ItemManifest CopyOfManifest);
	FInv_ItemManifest GetItemManifest() const { return ItemManifest; }
	FInv_ItemManifest& GetItemManifestMutable() { return ItemManifest; }
	
	UInv_ItemDataAsset* GetItemDataAsset() const { return ItemDataAsset.Get(); }
	
	void PickedUp();
	
	UPROPERTY(EditDefaultsOnly, Category = "Inventory")
	FString PickupPrompt;
	
	FString PickupMessage;
	
	virtual void BeginPlay() override;
	
	FItemPickedUp ItemPickedUp;
	

protected:
	
	UFUNCTION()
	void OnPickedUp();
	
	UFUNCTION(CallInEditor, Category = "Inventory")
	void Generate_Unique_Manifest();
	
	void SetManifestFromDataAsset();
	void CreatePickupMessage();

private:
	
	UPROPERTY(Replicated, EditInstanceOnly, Category = "Inventory")
	FInv_ItemManifest ItemManifest;
	
	virtual void Interact(UInv_InteractorComponent* InteractInstigator) override;

	virtual FString PickUpMessage() override {return PickupMessage;}
	
	UPROPERTY(EditDefaultsOnly, Category = "Inventory")
	TObjectPtr<UInv_ItemDataAsset> ItemDataAsset;
};
