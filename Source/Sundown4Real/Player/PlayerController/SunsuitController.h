// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "SunsuitController.generated.h"

class UInv_InventoryItemDescription;
class UHUDWidget;
class UPauseMenu;
class UPlayerBarsWidget;
class UInv_ToolComponent;
class UInv_PlayerInventoryComponent;
class UInputMappingContext;
class UInputAction;

UCLASS()
class SUNDOWN4REAL_API ASunsuitController : public APlayerController
{
	GENERATED_BODY()
public:
	
	ASunsuitController();
	virtual void Tick(float DeltaSeconds) override;
	
	UFUNCTION(BlueprintCallable, Category = "Inventory")
	void ToggleInventory();
	
	UFUNCTION(BlueprintCallable, Category = "Inventory")
	void PauseGame();
	
	UFUNCTION(BlueprintCallable, Category = "Crafting")
	void OpenCrafting();
	
	UFUNCTION(BlueprintCallable, Category = "Hotbar")
	void HotbarSlotSelect(int32 HotbarIndex);
	
	UFUNCTION(BlueprintCallable, Category = "Tools")
	void PrimaryUseTool();
	
	UFUNCTION(BlueprintCallable, Category = "Tools")
	void SecondaryUseTool();
	
	UFUNCTION(BlueprintCallable, Category = "Tools")
	void AxisUseTool(float InputValue);
	
	UHUDWidget* GetHUDWidget() {return HUDWidget; }
	
	void ActivateUI();
	void DeactivateUI();
	
	void PossessPlayer(APawn* Player);
	void PossessShip(APawn* Ship);

protected:
	
	virtual void BeginPlay() override;
	virtual void SetupInputComponent() override;

private:
	
	void SetReceivingPlayerInput(bool bReceivingPlayerInput);
	void SetReceivingShipInput(bool bReceivingShipInput);
	void CreateHUDWidget();
	
	UUserWidget* GetVisibleCursorWidget();
	
	TWeakObjectPtr<UInv_PlayerInventoryComponent> InventoryComponent;
	
	TWeakObjectPtr<UInv_ToolComponent> ToolComponent;
	
	UPROPERTY(EditDefaultsOnly, Category = "Inventory")
	TArray<TObjectPtr<UInputMappingContext>> DefaultIMCs;
	
	UPROPERTY(EditDefaultsOnly, Category = "Inventory")
	TArray<TObjectPtr<UInputMappingContext>> ShipIMCs;
	
	UPROPERTY(EditDefaultsOnly, Category = "Inventory")
	TObjectPtr<UInputAction> PrimaryInteractAction;
	
	UPROPERTY(EditDefaultsOnly, Category = "Inventory")
	TObjectPtr<UInputAction> ToggleInventoryAction;
	
	UPROPERTY(EditDefaultsOnly, Category = "Inventory")
	TSubclassOf<UHUDWidget> HUDWidgetClass;
	
	UPROPERTY()
	TObjectPtr<UHUDWidget> HUDWidget;
	
	UPROPERTY(EditDefaultsOnly, Category = "Inventory")
	TSubclassOf<UPlayerBarsWidget> PlayerBarsWidgetClass;
	
	UPROPERTY()
	TObjectPtr<UPlayerBarsWidget> PlayerBarsWidget;
	
	UPROPERTY(EditDefaultsOnly, Category = "Inventory")
	TSubclassOf<UPauseMenu> PauseMenuWidgetClass;
	
	UPROPERTY()
	TObjectPtr<UPauseMenu> PauseMenuWidget;
	
	UPROPERTY(EditAnywhere, Category = "Inventory")
	TSubclassOf<UUserWidget> VisibleCursorWidgetClass;
	
	UPROPERTY()
	TObjectPtr<UUserWidget> VisibleCursorWidget;
	
	UPROPERTY(EditDefaultsOnly, Category = "Inventory")
	double TraceLength;
	
	UPROPERTY(EditDefaultsOnly, Category = "Inventory")
	TEnumAsByte<ECollisionChannel> ItemTraceChannel;
	
	TWeakObjectPtr<AActor> ThisActor;
	TWeakObjectPtr<AActor> LastActor;
	
	bool bPaused { false };
};
