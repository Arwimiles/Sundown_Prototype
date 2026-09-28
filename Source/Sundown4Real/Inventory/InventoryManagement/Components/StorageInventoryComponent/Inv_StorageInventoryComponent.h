// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Interaction/InteractionInterface/InteractionInterface.h"
#include "Inventory/InventoryManagement/Components/InventoryComponent/Inv_InventoryComponent.h"
#include "Inv_StorageInventoryComponent.generated.h"


class UInv_PlayerInventoryComponent;

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class SUNDOWN4REAL_API UInv_StorageInventoryComponent : public UInv_InventoryComponent, public IInteractionInterface
{
	GENERATED_BODY()

public:
	// Sets default values for this component's properties
	UInv_StorageInventoryComponent();

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType,
							   FActorComponentTickFunction* ThisTickFunction) override;
	
private:
	void AddStarterItems();
	
	virtual void OpenInventoryMenu() override;
	virtual void CloseInventoryMenu() override;
	
	virtual void Interact(UInv_InteractorComponent* InteractInstigator) override;
	
	TWeakObjectPtr<APlayerController> PlayerController;
	
	UPROPERTY(EditAnywhere, Category = "Inventory")
	TArray<UInv_ItemDataAsset*> StarterItems;
	
	UPROPERTY(EditAnywhere, Category = "Inventory")
	FString PickupMessage;
	
	virtual FString PickUpMessage() override { return PickupMessage; }
};
