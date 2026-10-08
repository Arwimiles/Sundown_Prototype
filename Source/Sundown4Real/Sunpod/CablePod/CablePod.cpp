// Fill out your copyright notice in the Description page of Project Settings.


#include "CablePod.h"

#include "Kismet/GameplayStatics.h"


// Sets default values
ACablePod::ACablePod()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
}

// Called when the game starts or when spawned
void ACablePod::BeginPlay()
{
	Super::BeginPlay();
	
}

void ACablePod::Interact(UInteractorComponent* InteractInstigator)
{
	UGameplayStatics::OpenLevel(this, FName(SkyName), true);
}