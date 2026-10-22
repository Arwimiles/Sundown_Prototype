// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "BuildingMenu.generated.h"

class USliceItemDescription;
class UCanvasPanel;
class USlider;
class USkyportBuilderButton;
class UBuildingMenuSlot;
class UVerticalBox;
class UScrollBox;

enum ESliceMenuType
{
	Main,
	Base,
	Closed,
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FBuildingMenuMouseEvent);

UCLASS()
class SUNDOWN4REAL_API UBuildingMenu : public UUserWidget
{
	GENERATED_BODY()
	
public:
	
	virtual void NativeOnInitialized() override;
	virtual FReply NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent) override;
	virtual FReply NativeOnMouseButtonUp(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent) override;
	
	void AddWidgetToSkyportSliceVerticalBox(UUserWidget* Widget);
	void AddMenuSliceToMainScrollBox(UBuildingMenuSlot* SliceSlot);
	void AddMenuSliceToBaseScrollBox(UBuildingMenuSlot* SliceSlot);
	void ClearSkyportSliceVerticalBox();
	void SetMenuType(ESliceMenuType MenuType);
	
	UCanvasPanel* GetCanvasPanel() const { return CanvasPanel; }
	USkyportBuilderButton* GetCancelButton() const { return CancelButton; }
	USkyportBuilderButton* GetConfirmButton() const { return ConfirmButton; }
	USkyportBuilderButton* GetExitButton() const { return ExitButton; }
	USkyportBuilderButton* GetDeconstructButton() const { return DeconstructButton; }
	
	void SetCancelButtonVisibility(ESlateVisibility SlateVisibility);
	void SetConfirmButtonVisibility(ESlateVisibility SlateVisibility);
	void SetDeconstructButtonVisibility(ESlateVisibility SlateVisibility);
	
	FBuildingMenuMouseEvent BuildingMenuMouseDown;
	FBuildingMenuMouseEvent BuildingMenuMouseUp;
	
private:
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<USkyportBuilderButton> CancelButton;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<USkyportBuilderButton> ConfirmButton;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<USkyportBuilderButton> DeconstructButton;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<USkyportBuilderButton> ExitButton;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UScrollBox> ScrollBox_MainSlices;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UScrollBox> ScrollBox_BaseSlices;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UVerticalBox> VerticalBox_SkyportSlices;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UCanvasPanel> CanvasPanel;

};
