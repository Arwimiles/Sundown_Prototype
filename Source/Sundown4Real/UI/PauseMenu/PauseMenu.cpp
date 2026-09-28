// Fill out your copyright notice in the Description page of Project Settings.


#include "PauseMenu.h"

#include "Kismet/GameplayStatics.h"
#include "Player/PlayerController/SunsuitController.h"

void UPauseMenu::NativeConstruct()
{
	Super::NativeConstruct();
	
	UGameplayStatics::SetGamePaused(this, true);
} 

void UPauseMenu::OnResumeButtonClicked()
{
	UGameplayStatics::SetGamePaused(this, false);
	RemoveFromParent();
	
	ASunsuitController* PlayerController = Cast<ASunsuitController>(GetOwningPlayer());
	if (IsValid(PlayerController)) PlayerController->DeactivateUI();
}

void UPauseMenu::OnOptionsButtonClicked()
{
	
}
