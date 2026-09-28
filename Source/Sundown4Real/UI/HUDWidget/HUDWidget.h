// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Components/Image.h"
#include "HUDWidget.generated.h"

class UCanvasPanel;
class UInfoMessage;
class UImage;
/**
 * 
 */
UCLASS()
class SUNDOWN4REAL_API UHUDWidget : public UUserWidget
{
	GENERATED_BODY()
public:
	virtual void NativeOnInitialized() override;
	
	
	UFUNCTION(BlueprintImplementableEvent, Category = "Inventory")
	void ShowPickupMessage(const FString& Message);
	
	UFUNCTION(BlueprintImplementableEvent, Category = "Inventory")
	void HidePickupMessage();

	void ShowCrosshair();
	
	void HideCrosshair();
	
private:
	
	UPROPERTY(Meta = (BindWidget))
	TObjectPtr<UInfoMessage> InfoMessage;
	
	UPROPERTY(Meta = (BindWidget))
	TObjectPtr<UImage> Crosshair;
	
	UFUNCTION()
	void OnNoRoom();
};
