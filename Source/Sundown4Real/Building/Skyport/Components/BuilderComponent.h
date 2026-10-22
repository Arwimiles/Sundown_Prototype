// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "Components/ActorComponent.h"
#include "BuilderComponent.generated.h"


class UBuildingMenuSlot;
class UInv_PlayerInventoryComponent;
class USliceItemDescription;
class ABaseSkyportSlice;
class UInsertButton;
class USkyportSliceSlot;
class ABuildingPlayerController;
class UBuildingMenu;
class ASkyportParent;
class USliceDataAsset;

UCLASS(ClassGroup=(Custom), Blueprintable, meta=(BlueprintSpawnableComponent))
class SUNDOWN4REAL_API UBuilderComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	// Sets default values for this component's properties
	UBuilderComponent();
	
	virtual void TickComponent(float DeltaTime, enum ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;
	
	UFUNCTION(BlueprintCallable)
	void RotateSlice(float InputValue);
	
	void BeginBuilding(ASkyportParent* Skyport);
	
	UFUNCTION(BlueprintCallable)
	void EndBuilding();

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

private:
	
	USliceItemDescription* GetSliceDescription();
	void ConstructBuildingMenu();
	void RegisterSliceDataAssets();
	void SkyportSliceSlotClicked(int Index);
	void CreateSliceSlots();
	void RefreshSkyportSliceViewer();
    void SetItemDescriptionSizeAndPosition();
	void NewThingSelected();
	void UnselectEverything();
	void ReverseSwap();
	void CollapseButtons();
	void DebugPrintSliceRecipe(USliceDataAsset* SliceDataAsset);
	
	UFUNCTION()
	void OnCatalogueSliceSlotClicked(int Index, const FPointerEvent& MouseEvent);
	
	UFUNCTION()
	void OnCatalogueSliceSlotHovered(int Index);
	
	UFUNCTION()
	void OnCatalogueSliceSlotUnhovered();


	UFUNCTION()
	void OnSkyportSliceSlotClicked(int Index, const FPointerEvent& MouseEvent);
	
	UFUNCTION()
	void OnBaseSliceSlotClicked(int Index, const FPointerEvent& MouseEvent);
	
	UFUNCTION()
	void OnInsertButtonClicked(int Index, const FPointerEvent& MouseEvent);
	
	UFUNCTION()
	void OnCancelButtonClicked(const FPointerEvent& MouseEvent);

	UFUNCTION()
	void OnConfirmButtonClicked(const FPointerEvent& MouseEvent);
	
	UFUNCTION()
	void OnExitButtonClicked(const FPointerEvent& MouseEvent);
		
	UFUNCTION()
	void OnDeconstructButtonClicked(const FPointerEvent& MouseEvent);
	
	UFUNCTION()
	void OnMouseDragStarted();
	
	UFUNCTION()
	void OnMouseDragEnded();
	
	float SliceRotation;
	
	TWeakObjectPtr<APlayerController> OwningController;
	TWeakObjectPtr<UInv_PlayerInventoryComponent> PlayerInventoryComponent;
	
	UPROPERTY(Transient, VisibleInstanceOnly)
	ASkyportParent* CurrentSkyport;
	
	UPROPERTY(EditAnywhere)
	TSubclassOf<ASkyportParent> SkyportClass;
	
	UPROPERTY(EditAnywhere)
	USliceDataAsset* DockingPlatformAsset;
	
	UPROPERTY(EditAnywhere)
	USliceDataAsset* BasePlatformAsset;
	
	UPROPERTY()
	TObjectPtr<UBuildingMenu> BuildingMenu;
	
	UPROPERTY(EditAnywhere, Category = "Building")
	TSubclassOf<UBuildingMenu> BuildingMenuClass;
	
	UPROPERTY()
	TObjectPtr<USliceItemDescription> SliceItemDescription;
	
	UPROPERTY(EditAnywhere, Category = "Inventory")
	TSubclassOf<USliceItemDescription> SliceItemDescriptionClass;
	
	bool bHoveringOverSlot { false };
	
	UPROPERTY()
	TArray<USliceDataAsset*> SliceDataAssets;	
	
	UPROPERTY(EditAnywhere, Category = "Building")
	TSubclassOf<UBuildingMenuSlot> SliceSlotClass;
	
	UPROPERTY()
	TArray<UInsertButton*> InsertButtons;
	
	UPROPERTY()
	TArray<USkyportSliceSlot*> SkyportSliceSlots;
	
	UPROPERTY(EditAnywhere, Category = "Building", meta = (Categories="GameSlices"))
	FGameplayTag DockingRoofTagType;
	
	UPROPERTY(EditAnywhere, Category = "Building", meta = (Categories="GameSlices"))
	FGameplayTag BaseTagType;
	
	FVector2d MousePositionOnDragStart;
	bool bDragging;
	
	// Skyport Diagram Variables
	
	UPROPERTY()
	USliceDataAsset* SwappingSlice;
	
	UPROPERTY()
	ABaseSkyportSlice* PendingSlice;
	
	bool bAreWeInserting;
	
	int SelectedSkyportSliceIndex;
	
	UPROPERTY(EditAnywhere, Category = "Building")
	FText SliceName;
	
	UPROPERTY(EditAnywhere, Category = "Building")
	FText TopSliceName;
	
	UPROPERTY(EditAnywhere, Category = "Building")
	FText BottomSliceName;
	
	UPROPERTY(EditAnywhere, Category = "Building")
	TSubclassOf<USkyportSliceSlot> SkyportSliceSlotClass;
	
	UPROPERTY(EditAnywhere, Category = "Building")
	TSubclassOf<UInsertButton> InsertButtonClass;
	
};
