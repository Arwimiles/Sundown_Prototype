// Fill out your copyright notice in the Description page of Project Settings.


#include "ToolBuilder.h"

#include "Blueprint/UserWidget.h"
#include "Building/DataAssets/InteriorModuleDataAsset/InteriorModuleDataAsset.h"
#include "Building/Widgets/ToolBuilderMenu/ToolBuilderMenu.h"

namespace LineTraceDefs
{
	const TCHAR* DefaultTraceLineName = TEXT("Skyport");
	// Set trace channel to the interaction trace channel
	const ECollisionChannel DefaultInteractionCollisionChannel = ECollisionChannel::ECC_GameTraceChannel3;
}

// Sets default values
AToolBuilder::AToolBuilder()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
}

// Called when the game starts or when spawned
void AToolBuilder::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void AToolBuilder::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	
	if (IsValid(PendingBuilding))
    {
    	SetBuildingLocation();
		DetermineIfBuildingIsPlaceable();
    }
}

void AToolBuilder::EndPlay(const EEndPlayReason::Type EndPlayReason)
{	
	if (EndPlayReason == EEndPlayReason::Destroyed)
	{
		ToolBuilderMenu->RemoveFromParent();
	}
	
	Super::EndPlay(EndPlayReason);
}

void AToolBuilder::DetermineIfBuildingIsPlaceable()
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

void AToolBuilder::PrimaryUseTool()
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

void AToolBuilder::SecondaryUseTool()
{
	// If we have a pending slice, cancel that
	
	if (IsValid(PendingBuilding))
	{
		PendingBuilding->Destroy();
		PendingBuilding = nullptr;
	}
	else
	{
		ToggleMenu();
	}
	
	// Else, toggle the building menu
}

void AToolBuilder::AxisUseTool(float InputValue)
{
	int NewRotation = BuildingRotation - (RotationIncrements * InputValue);
	
	NewRotation = FMath::WrapExclusive(NewRotation, 0, 360);
	
	BuildingRotation = NewRotation;
}

void AToolBuilder::SpawnNewInteriorModule(UInteriorModuleDataAsset* InteriorModuleDataAsset)
{
	PendingBuilding = GetWorld()->SpawnActor<AActor>(InteriorModuleDataAsset->GetItemManifest().GetActorClass(), GetActorTransform());
	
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

void AToolBuilder::SpawnNewExteriorStructure(UExteriorStructureDataAsset* ExteriorStructureDataAsset)
{
	PendingBuildingType = EPendingBuildingType::Exterior;
	
	BuildingRotation = 0;
}

void AToolBuilder::SetBuildingLocation()
{
	FVector camLoc;
	FRotator camRot;
	OwningPlayerController->GetPlayerViewPoint(camLoc, camRot);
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

FHitResult AToolBuilder::RaycastSkyport() const
{
	if (OwningPlayerController.IsValid())
	{
		FVector camLoc;
		FRotator camRot;
		OwningPlayerController->GetPlayerViewPoint(camLoc, camRot);
		const FVector TraceStart = camLoc;
		const FVector Direction = camRot.Vector();
		const FVector TraceEnd = TraceStart + (Direction * MaxInteractionRange);

		FCollisionQueryParams TraceParams(LineTraceDefs::DefaultTraceLineName, true, (OwningPlayerController.Get()));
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
	
	return FHitResult();
}

void AToolBuilder::ToggleMenu()
{
	if (bBuilderMenuOpen == true)
	{
		CloseMenu();
	}
	else
	{
		OpenMenu();
	}
}

void AToolBuilder::OpenMenu()
{
	GetBuilderMenu()->ShowInteriorUtility();
	GetBuilderMenu()->SetVisibility(ESlateVisibility::Visible);
	
	bBuilderMenuOpen = true;
}

void AToolBuilder::CloseMenu()
{
	GetBuilderMenu()->SetVisibility(ESlateVisibility::Collapsed);
	
	bBuilderMenuOpen = false;
}

UToolBuilderMenu* AToolBuilder::GetBuilderMenu()
{
	if (IsValid(ToolBuilderMenu)) return ToolBuilderMenu;
	
	UToolBuilderMenu* Menu = CreateWidget<UToolBuilderMenu>(OwningPlayerController.Get(), ToolBuilderMenuClass);
	Menu->AddToViewport();
	
	ToolBuilderMenu = Menu;
	
	return ToolBuilderMenu;
}
