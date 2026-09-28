// Fill out your copyright notice in the Description page of Project Settings.


#include "Inv_CraftingComponent.h"

#include "Interaction/Component/Inv_InteractorComponent.h"
#include "Player/PlayerController/SunsuitController.h"


// Sets default values for this component's properties
UInv_CraftingComponent::UInv_CraftingComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}


// Called when the game starts
void UInv_CraftingComponent::BeginPlay()
{
	Super::BeginPlay();

	// ...
	
}


// Called every frame
void UInv_CraftingComponent::TickComponent(float DeltaTime, ELevelTick TickType,
										   FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}

void UInv_CraftingComponent::Interact(UInv_InteractorComponent* InteractInstigator)
{
	ASunsuitController* PlayerController = CastChecked<ASunsuitController>(InteractInstigator->GetPlayerController());
	if (IsValid(PlayerController))
	{
		PlayerController->OpenCrafting();
	}
}