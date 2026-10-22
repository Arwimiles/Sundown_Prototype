// Fill out your copyright notice in the Description page of Project Settings.


#include "BuildingBase.h"


// Sets default values
ABuildingBase::ABuildingBase()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;
}

// Called when the game starts or when spawned
void ABuildingBase::BeginPlay()
{
	Super::BeginPlay();
	
	GetComponents<UStaticMeshComponent>(AllStaticMeshes);
	
	for (int i = 0; i < AllStaticMeshes.Num(); i++)
	{
		AllStaticMeshMaterials.Add(AllStaticMeshes[i]->GetMaterial(0));
	}
}

bool ABuildingBase::CanPlaceBuilding_Implementation()
{
	for (const auto& StaticMesh : AllStaticMeshes)
	{
		FHitResult HitResult;

		FVector MeshCenter = StaticMesh->GetComponentLocation();
		FVector SweepExtent = StaticMesh->GetBounds().BoxExtent;
		
		FRotator ActorRotation = StaticMesh->GetComponentRotation();
		
		FQuat QuatRotation = FQuat(ActorRotation);
		
		FCollisionQueryParams QueryParams;
		QueryParams.AddIgnoredActor(this);
		QueryParams.bTraceComplex = true;
		
		FCollisionShape BoxCollision = FCollisionShape::MakeBox(SweepExtent);
		
		bool bHitSomething = GetWorld()->SweepSingleByChannel
        (
        	HitResult,
        	MeshCenter, 
        	MeshCenter,
        	QuatRotation,
        	TraceProfileName, 
        	BoxCollision,
        	QueryParams
        );
		
		if (bHitSomething == true)
		{
			return false;
		}
	}
	
	return true;
}

void ABuildingBase::PlaceBuilding_Implementation()
{
	for (int i = 0; i < AllStaticMeshes.Num(); i++)
	{
		AllStaticMeshes[i]->SetMaterial(0, AllStaticMeshMaterials[i]);
	}
}

void ABuildingBase::SetPlaceable_Implementation()
{
	for (const auto& StaticMesh : AllStaticMeshes)
	{
		StaticMesh->SetMaterial(0, CanPlaceMaterial);
	}
}

void ABuildingBase::SetNotPlaceable_Implementation()
{
	for (const auto& StaticMesh : AllStaticMeshes)
	{
		StaticMesh->SetMaterial(0, CannotPlaceMaterial);
	}
}
