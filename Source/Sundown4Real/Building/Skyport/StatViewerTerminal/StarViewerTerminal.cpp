// Fill out your copyright notice in the Description page of Project Settings.


#include "StarViewerTerminal.h"

#include "Components/WidgetComponent.h"
#include "Building/Widgets/StatsViewer/SkyportStatsViewer.h"


// Sets default values
AStarViewerTerminal::AStarViewerTerminal()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	
	USceneComponent* RootSceneComponent = CreateDefaultSubobject<USceneComponent>(TEXT("Root Component"));
	SetRootComponent(RootSceneComponent);
	
	WidgetComponent = CreateDefaultSubobject<UWidgetComponent>(TEXT("Widget Component"));
	WidgetComponent->SetupAttachment(RootSceneComponent);
	WidgetComponent->SetWidgetClass(SkyportStatsViewerClass);

}

// Called when the game starts or when spawned
void AStarViewerTerminal::BeginPlay()
{
	Super::BeginPlay();
}

// Called every frame
void AStarViewerTerminal::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void AStarViewerTerminal::UpdateStats_Implementation(int32 Integrity, int32 Energy, int32 Visibility)
{
	if (WidgetComponent->GetWidgetClass()->ImplementsInterface(USliceInterface::StaticClass()))
	{
		Execute_UpdateStats(WidgetComponent->GetWidget(), Integrity, Energy, Visibility);
	}
}

void AStarViewerTerminal::UpdateStatMaxes_Implementation(int32 MaxEnergy, int32 MaxIntegrity)
{
	if (WidgetComponent->GetWidget()->StaticClass()->ImplementsInterface(USliceInterface::StaticClass()))
	{
		Execute_UpdateStatMaxes(WidgetComponent->GetWidget(), MaxEnergy, MaxIntegrity);
	}
}

