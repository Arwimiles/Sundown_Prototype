// Fill out your copyright notice in the Description page of Project Settings.


#include "BaseSkyportSlice.h"

#include "Engine/StaticMeshSocket.h"
#include "Building/DataAssets/SliceDataAsset/SliceDataAsset.h"
#include "Inventory/Items/Fragments/FragmentTags/Inv_FragmentTags.h"
#include "Inventory/Items/Fragments/ItemFragment/Inv_ItemFragment.h"


// Sets default values
ABaseSkyportSlice::ABaseSkyportSlice()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;
	
	SliceMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Slice Mesh"));
}

// Called when the game starts or when spawned
void ABaseSkyportSlice::BeginPlay()
{
	Super::BeginPlay();
	
	TArray<UStaticMeshComponent*> AllStaticMeshes;
	GetComponents<UStaticMeshComponent>(AllStaticMeshes);
	
	for (auto& StaticMesh : AllStaticMeshes)
	{
		StaticMeshMaterials.Add(StaticMesh->GetMaterial(0));
		StaticMesh->SetMaterial(0, PendingMaterial);
	}
}

float ABaseSkyportSlice::GetBottomSocketZOffset() const
{
	UStaticMeshSocket const* Socket = SliceMesh->GetSocketByName(BottomSliceSocketName);
	
	return Socket->RelativeLocation.Z;
}

FVector ABaseSkyportSlice::GetTopSocketLocation() const
{
	return SliceMesh->GetSocketLocation(TopSliceSocketName);
}

FVector ABaseSkyportSlice::GetBottomSocketLocation() const
{
	return SliceMesh->GetSocketLocation(BottomSliceSocketName);

}

FVector ABaseSkyportSlice::GetDockSocketLocation() const
{
	return SliceMesh->GetSocketLocation(DockSliceSocketName);
}

FVector ABaseSkyportSlice::GetFloorSocketLocation() const
{
	return SliceMesh->GetSocketLocation(BottomSliceSocketName);
}

float ABaseSkyportSlice::GetTopSocketZOffset() const
{
	UStaticMeshSocket const* Socket = SliceMesh->GetSocketByName(TopSliceSocketName);
	
	return Socket->RelativeLocation.Z;
}

FText ABaseSkyportSlice::GetSliceName() const
{
	const FInv_TextFragment* TextFragment = SliceDataAsset->GetItemManifest().GetFragmentOfTypeWithTag<FInv_TextFragment>(FragmentTags::ItemNameFragment);
	if (TextFragment == nullptr) return FText::GetEmpty();
	return TextFragment->GetText();
}

UTexture2D* ABaseSkyportSlice::GetIcon() const
{
	const FInv_ImageFragment* ImageFragment = SliceDataAsset->GetItemManifest().GetFragmentOfTypeWithTag<FInv_ImageFragment>(FragmentTags::IconFragment);
	if (ImageFragment == nullptr) return nullptr;
	return ImageFragment->GetIcon();
}

USliceDataAsset* ABaseSkyportSlice::GetSliceDataAsset() const
{
	return SliceDataAsset;
}

void ABaseSkyportSlice::ConfirmPlacement()
{
	TArray<UStaticMeshComponent*> AllStaticMeshes;
	GetComponents<UStaticMeshComponent>(AllStaticMeshes);
	
	for (int i = 0; i < AllStaticMeshes.Num(); i++)
	{
		AllStaticMeshes[i]->SetMaterial(0, StaticMeshMaterials[i]);
	}
}