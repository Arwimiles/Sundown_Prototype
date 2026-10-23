// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "Blueprint/UserWidget.h"
#include "ToolBuilderMenu.generated.h"

class UInteriorModuleDataAsset;
class UExteriorStructureDataAsset;
class UButton;
class UBuildingMenuSlot;
class UWidgetSwitcher;
class UWrapBox;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FSpawnInteriorModule, UInteriorModuleDataAsset*, DataAsset);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FSpawnExteriorStructure, UExteriorStructureDataAsset*, DataAsset);

UCLASS()
class SUNDOWN4REAL_API UToolBuilderMenu : public UUserWidget
{
	GENERATED_BODY()
	
public:
	
	virtual void NativeOnInitialized() override;
	void InitializeBuildingAssets();
	void InitalizeExteriorAssets();
	
	UFUNCTION()
    void ShowDecorations();
    
    UFUNCTION()
    void ShowInteriorUtility();
    
    UFUNCTION()
    void ShowExteriors();
	
	UFUNCTION()
	void InteriorModuleClicked(int32 Index, const FPointerEvent& MouseEvent);
	
	UFUNCTION()
	void ExteriorStructureClicked(int32 Index, const FPointerEvent& MouseEvent);
	
	FSpawnInteriorModule MenuSpawnInteriorModule;
	FSpawnExteriorStructure MenuSpawnExteriorStructure;
	
private:
	
	void DisableButton(UButton* Button);
	void SetActiveList(UWrapBox* List, UButton* Button);
	
	UPROPERTY()
	TArray<UInteriorModuleDataAsset*> InteriorDataAssets;
	
	UPROPERTY()
	TArray<UExteriorStructureDataAsset*> ExteriorDataAssets;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UWrapBox> WrapBox_InteriorUtility;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UWrapBox> WrapBox_Decoration;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UWrapBox> WrapBox_Exterior;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> Button_InteriorUtility;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> Button_Decoration;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> Button_Exterior;
	
	UPROPERTY(EditAnywhere, Category = "Building")
	TSubclassOf<UBuildingMenuSlot> BuildingMenuSlotClass;
	
	UPROPERTY(EditAnywhere, Category = "Building")
	FGameplayTag InteriorUtilityType;
	
	UPROPERTY(EditAnywhere, Category = "Building")
	FGameplayTag DecorationType;
	
	UPROPERTY(EditAnywhere, Category = "Building")
	FGameplayTag ExteriorType;
};
