// Fill out your copyright notice in the Description page of Project Settings.


#include "DeployButton.h"

#include "Kismet/GameplayStatics.h"


// Sets default values
ADeployButton::ADeployButton()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;
}

// Called when the game starts or when spawned
void ADeployButton::BeginPlay()
{
	Super::BeginPlay();
	
}

void ADeployButton::Interact(UInteractorComponent* InteractInstigator)
{
	UGameplayStatics::OpenLevel(this, FName(SurfaceName), true);
}