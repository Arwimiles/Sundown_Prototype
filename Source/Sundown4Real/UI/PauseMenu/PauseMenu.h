// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "PauseMenu.generated.h"


class UPauseButton;

UCLASS()
class SUNDOWN4REAL_API UPauseMenu : public UUserWidget
{
	GENERATED_BODY()
	
public:
	
	virtual void NativeConstruct() override;
	
	UFUNCTION(BlueprintCallable)
	void OnResumeButtonClicked();
	
	UFUNCTION(BlueprintCallable)
	void OnOptionsButtonClicked();

private:
	
};
