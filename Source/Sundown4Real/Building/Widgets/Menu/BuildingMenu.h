// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "BuildingMenu.generated.h"

class UCanvasPanel;
class USlider;
class UConfirmButton;
class UCancelButton;
class USliceMenuSlot;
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
	void AddMenuSliceToMainScrollBox(USliceMenuSlot* SliceSlot);
	void AddMenuSliceToBaseScrollBox(USliceMenuSlot* SliceSlot);
	void ClearSkyportSliceVerticalBox();
	void SetMenuType(ESliceMenuType MenuType);
	
	UCancelButton* GetCancelButton() const { return CancelButton; }
	UConfirmButton* GetConfirmButton() const { return ConfirmButton; }
	UCancelButton* GetExitButton() const { return ExitButton; }
	void SetCancelButtonVisibility(ESlateVisibility SlateVisibility);
	void SetConfirmButtonVisibility(ESlateVisibility SlateVisibility);
	
	UCanvasPanel* GetCanvasPanel() const { return CanvasPanel; }
	
	FBuildingMenuMouseEvent BuildingMenuMouseDown;
	FBuildingMenuMouseEvent BuildingMenuMouseUp;
	
private:
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UCancelButton> CancelButton;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UConfirmButton> ConfirmButton;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UCancelButton> ExitButton;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UScrollBox> ScrollBox_MainSlices;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UScrollBox> ScrollBox_BaseSlices;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UVerticalBox> VerticalBox_SkyportSlices;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UCanvasPanel> CanvasPanel;

};
