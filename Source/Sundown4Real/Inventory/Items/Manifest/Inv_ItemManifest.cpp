
#include "Inv_ItemManifest.h"

#include "Engine/World.h"
#include "Inventory/Items/InventoryItem/Inv_InventoryItem.h"
#include "Inventory/Items/Actors/ItemActor/Inv_ItemActor.h"
#include "Inventory/Items/Component/Inv_ItemComponent.h"
#include "Inventory/Items/Fragments/ItemFragment/Inv_ItemFragment.h"
#include "UObject/UObjectGlobals.h"
#include "Inventory/Widgets/Composite/CompositeBase/Inv_CompositeBase.h"

UInv_InventoryItem* FInv_ItemManifest::Manifest(UObject* NewOuter)
{
	UInv_InventoryItem* Item = NewObject<UInv_InventoryItem>(NewOuter, UInv_InventoryItem::StaticClass());
	Item->SetItemManifest(*this);
	for (auto& Fragment : Item->GetItemManifestMutable().GetFragmentsMutable())
	{
		// If the fragment is NONE, skip it instead of crashing
		if (!Fragment.IsValid()) continue;
		
		Fragment.GetMutable().Manifest();
	}
	ClearFragments();
	
	return Item;
}

void FInv_ItemManifest::AssimilateInventoryFragments(UInv_CompositeBase* Composite) const
{
	const auto& InventoryItemFragments = GetAllFragmentsOfType<FInv_InventoryItemFragment>();
	for (const auto* Fragment : InventoryItemFragments)
	{
		Composite->ApplyFunction([Fragment](UInv_CompositeBase* Widget)
		{
			Fragment->Assimilate(Widget);
		}); 
	}
}

AInv_ItemActor* FInv_ItemManifest::SpawnPickupActor(const UObject* WorldContextObject, const FVector& SpawnLocation, const FRotator& SpawnRotation, const bool bShouldItemDrop)
{
	if (!IsValid(PickupActorClass) || !IsValid(WorldContextObject)) return nullptr;
	
	AInv_ItemActor* SpawnedActor = WorldContextObject->GetWorld()->SpawnActor<AInv_ItemActor>(PickupActorClass, SpawnLocation, SpawnRotation);
	if (!IsValid(SpawnedActor)) return nullptr;
	
	// Set the item manifest, item type, etc
	UInv_ItemComponent* ItemComp = SpawnedActor->FindComponentByClass<UInv_ItemComponent>();
	check(ItemComp);
	
	ItemComp->InitItemManifest(*this);
	
	if (bShouldItemDrop) SpawnedActor->DropItem();
	
	return SpawnedActor;
}

void FInv_ItemManifest::ClearFragments()
{
	for (auto& Fragment : Fragments)
	{
		Fragment.Reset();
	}
	Fragments.Empty();
}
