// Fill out your copyright notice in the Description page of Project Settings.


#include "Inv_ToolComponent.h"

#include "GameFramework/Character.h"
#include "Inventory/InventoryManagement/Components/PlayerInventoryComponent/Inv_PlayerInventoryComponent.h"
#include "Inventory/InventoryManagement/Utils/Inv_InventoryStatics.h"
#include "Inventory/Items/InventoryItem/Inv_InventoryItem.h"
#include "Inventory/Items/Fragments/ItemFragment/Inv_ItemFragment.h"
#include "Inventory/Tools/ToolActor/Inv_ToolActor.h"


// Called when the game starts
void UInv_ToolComponent::BeginPlay()
{
	Super::BeginPlay();

	InitPlayerController();
}

void UInv_ToolComponent::ToolEquipped(UInv_InventoryItem* EquippedItem)
{
	if (!IsValid(EquippedItem)) return;
	if (!OwningPlayerController->HasAuthority()) return;
	
	FInv_ItemManifest& ItemManifest = EquippedItem->GetItemManifestMutable();
	FInv_ToolFragment* ToolFragment = ItemManifest.GetFragmentOfTypeMutable<FInv_ToolFragment>();
	if (!ToolFragment) return;
	
	if (!OwningSkeletalMesh.IsValid()) return;
	AInv_ToolActor* SpawnedEquipActor = SpawnEquippedActor(ToolFragment, ItemManifest, OwningSkeletalMesh.Get());
	SpawnedEquipActor->SetOwningPlayerController(OwningPlayerController);
	
	EquippedActor = SpawnedEquipActor;
}

void UInv_ToolComponent::ToolUnequipped(UInv_InventoryItem* UnequippedItem)
{
	if (!IsValid(UnequippedItem)) return;
	if (!OwningPlayerController->HasAuthority()) return;
	
	FInv_ItemManifest& ItemManifest = UnequippedItem->GetItemManifestMutable();
	FInv_ToolFragment* ToolFragment = ItemManifest.GetFragmentOfTypeMutable<FInv_ToolFragment>();
	if (!ToolFragment) return;
	
	RemoveEquippedActor();
}

void UInv_ToolComponent::InitPlayerController()
{
	if (OwningPlayerController = Cast<APlayerController>(GetOwner()); OwningPlayerController.IsValid())
	{
		ACharacter* OwnerCharacter = Cast<ACharacter>(OwningPlayerController->GetPawn());
		if (IsValid(OwnerCharacter))
		{
			OnPossessedPawnChange(nullptr, OwnerCharacter);
		}
		else
		{
			OwningPlayerController->OnPossessedPawnChanged.AddDynamic(this, &ThisClass::OnPossessedPawnChange);
		}
	}
}

void UInv_ToolComponent::InitInventoryComponent()
{
	InventoryComponent = UInv_InventoryStatics::GetPlayerInventoryComponent(OwningPlayerController.Get());
	if (!InventoryComponent.IsValid()) return;
	
	if (!InventoryComponent->OnToolEquipped.IsAlreadyBound(this, &ThisClass::ToolEquipped))
	{
		InventoryComponent->OnToolEquipped.AddDynamic(this, &ThisClass::ToolEquipped);
	}
	
	if (!InventoryComponent->OnToolUnequipped.IsAlreadyBound(this, &ThisClass::ToolUnequipped))
	{
		InventoryComponent->OnToolUnequipped.AddDynamic(this, &ThisClass::ToolUnequipped);
	}
}

AInv_ToolActor* UInv_ToolComponent::SpawnEquippedActor(FInv_ToolFragment* ToolFragment, const FInv_ItemManifest& Manifest, USkeletalMeshComponent* AttachMesh)
{
	AInv_ToolActor* SpawnedEquipActor = ToolFragment->SpawnAttachedActor(AttachMesh);
	SpawnedEquipActor->SetOwner(GetOwner());
	SpawnedEquipActor->SetToolFragment(ToolFragment);
	ToolFragment->SetToolActor(SpawnedEquipActor);
	return SpawnedEquipActor;
}

void UInv_ToolComponent::RemoveEquippedActor()
{
	EquippedActor->Destroy();
	EquippedActor = nullptr;
}

void UInv_ToolComponent::OnPossessedPawnChange(APawn* OldPawn, APawn* NewPawn)
{
	ACharacter* OwnerCharacter = Cast<ACharacter>(OwningPlayerController->GetPawn());
	if (IsValid(OwnerCharacter))
	{
		OwningSkeletalMesh = OwnerCharacter->GetMesh();
	}
	InitInventoryComponent();
}

void UInv_ToolComponent::PrimaryUseTool()
{
	if (!IsValid(EquippedActor)) return;
	EquippedActor->PrimaryUseTool();
}

void UInv_ToolComponent::SecondaryUseTool()
{
	if (!IsValid(EquippedActor)) return;
	EquippedActor->SecondaryUseTool();
}

void UInv_ToolComponent::AxisUseTool(float InputValue)
{
	if (!IsValid(EquippedActor)) return;
	EquippedActor->AxisUseTool(InputValue);
}
