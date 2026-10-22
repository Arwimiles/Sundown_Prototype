// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "Blueprint/UserWidget.h"
#include "SkyportCreatorMenu.generated.h"

class UCanvasPanel;
class USliceItemDescription;
struct FRecipeEntryResultStruct;
class AShipPawn;
class UInv_InventoryItem;
class UInv_PlayerInventoryComponent;
class UWrapBox;
class UBuildingMenuSlot;
class USliceDataAsset;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FCreateSkyport, USliceDataAsset*, DockingDataAsset);

UCLASS()
class SUNDOWN4REAL_API USkyportCreatorMenu : public UUserWidget
{
	GENERATED_BODY()
	
public:
	
	void InitializeDockingList();
	void SetShipReference(AShipPawn* Ship);
	
	virtual void NativeOnInitialized() override;
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;
	
	FCreateSkyport CreateSkyport;
	
private:
	
	bool bHoveringOverSlot { false };
	
	TWeakObjectPtr<UInv_PlayerInventoryComponent> InventoryComponent;
	TWeakObjectPtr<AShipPawn> ShipPawn;
	
	TTuple<bool,TArray<FRecipeEntryResultStruct>> QueryRecipeResult;

	UFUNCTION()
	void DockingSlotClicked(int Index, const FPointerEvent& MouseEvent);
	
	UFUNCTION()
	void DockingSlotHovered(int Index);
	
	UFUNCTION()
	void DockingSlotUnhovered();
	
	UPROPERTY()
	TArray<USliceDataAsset*> DockingDataAssets;
	
	UPROPERTY()
	TArray<TObjectPtr<UBuildingMenuSlot>> DockingSlots;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UWrapBox> WrapBox_Docking;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UCanvasPanel> CanvasPanel;
	
	UPROPERTY(EditAnywhere, Category = "Building")
	FGameplayTag DockingRoofType;
	
	UPROPERTY(EditAnywhere, Category = "Building")
	TSubclassOf<UBuildingMenuSlot> SliceMenuSlotClass;
	
	UPROPERTY()
	TObjectPtr<USliceItemDescription> SliceItemDescription;
	
	UPROPERTY(EditAnywhere, Category = "Inventory")
	TSubclassOf<USliceItemDescription> SliceItemDescriptionClass;
	
};
