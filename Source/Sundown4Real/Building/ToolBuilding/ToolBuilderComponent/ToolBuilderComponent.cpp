// Fill out your copyright notice in the Description page of Project Settings.


#include "ToolBuilderComponent.h"

#include "Blueprint/UserWidget.h"
#include "Building/DataAssets/InteriorModuleDataAsset/InteriorModuleDataAsset.h"
#include "Building/Widgets/ToolBuilderMenu/ToolBuilderMenu.h"
#include "Player/PlayerController/SunsuitController.h"

namespace LineTraceDefs
{
	const TCHAR* DefaultTraceLineName = TEXT("Skyport");
	// Set trace channel to the interaction trace channel
	const ECollisionChannel DefaultInteractionCollisionChannel = ECollisionChannel::ECC_GameTraceChannel3;
}

// Sets default values for this component's properties
UToolBuilderComponent::UToolBuilderComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}


// Called when the game starts
void UToolBuilderComponent::BeginPlay()
{
	Super::BeginPlay();
	
	ConstructToolBuilderMenu();
}

// Called every frame
void UToolBuilderComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	if (IsValid(PendingBuilding))
	{
		SetBuildingLocation();
		DetermineIfBuildingIsPlaceable();
	}
}

void UToolBuilderComponent::ConstructToolBuilderMenu()
{
	OwningController = Cast<ASunsuitController>(GetOwner());
	if(!OwningController.IsValid()) return;
	if (!OwningController->IsLocalController()) return;
	
	ToolBuilderMenu = CreateWidget<UToolBuilderMenu>(OwningController.Get(), ToolBuilderMenuClass);
	ToolBuilderMenu->MenuSpawnInteriorModule.AddDynamic(this, &ThisClass::SpawnNewInteriorModule);
	ToolBuilderMenu->MenuSpawnExteriorStructure.AddDynamic(this, &ThisClass::SpawnNewExteriorStructure);
	
	ToolBuilderMenu->AddToViewport();
	CloseToolBuildingMenu();
}

void UToolBuilderComponent::SpawnNewInteriorModule(UInteriorModuleDataAsset* InteriorModuleDataAsset)
{
	CloseToolBuildingMenu();
	
	FTransform Transform(FRotator(0,0,0), FVector(0,0,0), FVector(1,1,1));
	
	PendingBuilding = GetWorld()->SpawnActor<AActor>(InteriorModuleDataAsset->GetItemManifest().GetActorClass(), Transform);
	
	switch (InteriorModuleDataAsset->GetModuleType())
	{
	case EInteriorModuleType::Floor:
		PendingBuildingType = EPendingBuildingType::Floor;
		break;
	case EInteriorModuleType::Wall:
		PendingBuildingType = EPendingBuildingType::Wall;
		break;
	}
	
	BuildingRotation = 0;
}

void UToolBuilderComponent::SpawnNewExteriorStructure(UExteriorStructureDataAsset* ExteriorStructureDataAsset)
{
	CloseToolBuildingMenu();

	PendingBuildingType = EPendingBuildingType::Exterior;
	
	BuildingRotation = 0;
}



FHitResult UToolBuilderComponent::RaycastSkyport() const
{
	FVector camLoc;
	FRotator camRot;
	OwningController->GetPlayerViewPoint(camLoc, camRot);
	const FVector TraceStart = camLoc;
	const FVector Direction = camRot.Vector();
	const FVector TraceEnd = TraceStart + (Direction * MaxInteractionRange);

	FCollisionQueryParams TraceParams(LineTraceDefs::DefaultTraceLineName, true, (OwningController.Get()));
	TraceParams.bDebugQuery = true;
	TraceParams.bReturnPhysicalMaterial = false;
	TraceParams.bTraceComplex = true;
	
	FHitResult OutHit(ForceInit);
	
	GetWorld()->LineTraceSingleByChannel
	(
		OutHit,
		TraceStart, 
		TraceEnd,
		LineTraceDefs::DefaultInteractionCollisionChannel, 
		TraceParams
	);
	
	return OutHit;
}

void UToolBuilderComponent::DetermineIfBuildingIsPlaceable()
{
	if (PendingBuilding->GetClass()->ImplementsInterface(UBuildingInterface::StaticClass()))
	{
		bool bBuildingIsNotColliding = Execute_CanPlaceBuilding(PendingBuilding);
		
		if (bBuildingIsNotColliding && bBuildingOnCorrectSurface)
		{
			Execute_SetPlaceable(PendingBuilding);
			bCanPlaceBuilding = true;
		}
		else
		{
			Execute_SetNotPlaceable(PendingBuilding);
			bCanPlaceBuilding = false;
		}
	}
	else
	{
		Execute_SetNotPlaceable(PendingBuilding);
		bCanPlaceBuilding = false;
	}
}

void UToolBuilderComponent::SetBuildingLocation()
{
	FVector camLoc;
	FRotator camRot;
	OwningController->GetPlayerViewPoint(camLoc, camRot);
	const FVector TraceStart = camLoc;
	const FVector Direction = camRot.Vector();
	const FVector TraceEnd = TraceStart + (Direction * HoverLocationDistance);
	
	FHitResult OutHit = RaycastSkyport();
	
	// Make sure we actually hit something
	if (OutHit.Location != FVector(0,0,0))
	{
		PendingBuilding->SetActorLocation(OutHit.Location);
		
		if (OutHit.ImpactNormal.Z < (0 + NormalTolerance))
		{
			if (PendingBuildingType == EPendingBuildingType::Wall)
			{
				bBuildingOnCorrectSurface = true;
				PendingBuilding->SetActorRotation(OutHit.ImpactNormal.Rotation());
			}
			else if (PendingBuildingType == EPendingBuildingType::Floor)
			{
				bBuildingOnCorrectSurface = false;
				PendingBuilding->SetActorRotation(FRotator(0, camRot.Yaw + BuildingRotation, 0));
			}
		}
		else if (OutHit.ImpactNormal.Z > (1 - NormalTolerance))
		{
			if (PendingBuildingType == EPendingBuildingType::Wall)
			{
				bBuildingOnCorrectSurface = false;
				PendingBuilding->SetActorRotation(FRotator(0, camRot.Yaw + BuildingRotation, 0));
			}
			else if (PendingBuildingType == EPendingBuildingType::Floor)
			{
				bBuildingOnCorrectSurface = true;
				PendingBuilding->SetActorRotation(FRotator(0, camRot.Yaw + BuildingRotation, 0));
			}
		}
		else
		{
			bBuildingOnCorrectSurface = false;
			PendingBuilding->SetActorRotation(FRotator(0, camRot.Yaw + BuildingRotation, 0));
		}
	}
	else
	{
		// Put the building in front of the player
		
		PendingBuilding->SetActorLocationAndRotation(TraceEnd, FRotator(0, camRot.Yaw + BuildingRotation, 0));
		bBuildingOnCorrectSurface = false;
	}
}



void UToolBuilderComponent::ToggleToolBuildingMenu()
{
	if (bBuilderMenuOpen)
	{
		CloseToolBuildingMenu();
	}
	else
	{
		OpenToolBuildingMenu();
	}
}

void UToolBuilderComponent::CloseToolBuildingMenu()
{
	OwningController->DeactivateUI();
	
	ToolBuilderMenu->SetVisibility(ESlateVisibility::Collapsed);
	bBuilderMenuOpen = false;
}

void UToolBuilderComponent::OpenToolBuildingMenu()
{
	OwningController->ActivateUI();
	
	ToolBuilderMenu->SetVisibility(ESlateVisibility::Visible);
	bBuilderMenuOpen = true;
}

void UToolBuilderComponent::PrimaryUse()
{
	if (IsValid(PendingBuilding))
	{
		if (bCanPlaceBuilding == true)
		{
			Execute_PlaceBuilding(PendingBuilding);
	        
			PendingBuilding = nullptr;
		}
	}
}

void UToolBuilderComponent::CancelPendingBuilding()
{
	PendingBuilding->Destroy();
	PendingBuilding = nullptr;
}

void UToolBuilderComponent::SecondaryUse()
{
	// If we have a pending slice, cancel that
	
	if (IsValid(PendingBuilding))
	{
		CancelPendingBuilding();
	}
	// Else, toggle the building menu
	else
	{
		ToggleToolBuildingMenu();
	}
}

void UToolBuilderComponent::AxisUse(float InputValue)
{
	int NewRotation = BuildingRotation - (RotationIncrements * InputValue);
	
	NewRotation = FMath::WrapExclusive(NewRotation, 0, 360);
	
	BuildingRotation = NewRotation;
}

void UToolBuilderComponent::BuilderToolUnqeuiped()
{
	CloseToolBuildingMenu();
	
	if (IsValid(PendingBuilding))
	{
		CancelPendingBuilding();
	}
}
