// Fill out your copyright notice in the Description page of Project Settings.


#include "Inv_ItemComponent.h"

#include "Interaction/Component/Inv_InteractorComponent.h"
#include "Inventory/InventoryManagement/Components/InventoryComponent/Inv_InventoryComponent.h"
#include "Inventory/Items/Fragments/FragmentTags/Inv_FragmentTags.h"
#include "Inventory/Items/Fragments/ItemFragment/Inv_ItemFragment.h"
#include "Net/UnrealNetwork.h"


// Sets default values for this component's properties
UInv_ItemComponent::UInv_ItemComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = false;
	
	
	PickupPrompt =  FString("E - Pick Up");
	

	
	SetIsReplicatedByDefault(true);
	
}

void UInv_ItemComponent::GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	
	DOREPLIFETIME(ThisClass, ItemManifest);
}

void UInv_ItemComponent::InitItemManifest(FInv_ItemManifest CopyOfManifest)
{
	ItemManifest = CopyOfManifest;
	
	CreatePickupMessage();

}

void UInv_ItemComponent::PickedUp()
{
	OnPickedUp();
	GetOwner()->Destroy();
}

void UInv_ItemComponent::Interact(UInv_InteractorComponent* InteractInstigator)
{
	UInv_InventoryComponent* InvComp = InteractInstigator->GetOwner()->FindComponentByClass<UInv_InventoryComponent>();
	if (!IsValid(InvComp)) return;
	
	InvComp->TryAddItem(this);
}

void UInv_ItemComponent::OnPickedUp()
{
	ItemPickedUp.Broadcast();
}

void UInv_ItemComponent::Generate_Unique_Manifest()
{
	if (!IsValid(ItemDataAsset)) return;
	InitItemManifest(ItemDataAsset->GetItemManifest());
}

void UInv_ItemComponent::SetManifestFromDataAsset()
{
	if (!IsValid(ItemDataAsset)) return;
	ItemManifest = ItemDataAsset.Get()->GetItemManifest();
}

void UInv_ItemComponent::CreatePickupMessage()
{
	const FInv_TextFragment* TextFragment = ItemManifest.GetFragmentOfTypeWithTag<FInv_TextFragment>(FragmentTags::ItemNameFragment);
	if (TextFragment)
	{
		const FString ItemName = TextFragment->GetText().ToString();
		PickupMessage = PickupPrompt + ItemName;
	}
	else
	{
		PickupMessage = PickupPrompt;
	}

}

void UInv_ItemComponent::BeginPlay()
{
	Super::BeginPlay();

	if (ItemManifest.GetFragmentsMutable().IsEmpty()) SetManifestFromDataAsset();

	CreatePickupMessage();
	
}
