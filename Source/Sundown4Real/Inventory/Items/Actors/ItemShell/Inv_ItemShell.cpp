// Fill out your copyright notice in the Description page of Project Settings.


#include "Inv_ItemShell.h"

#include "Inventory/Items/Actors/ItemActor/Inv_ItemActor.h"
#include "Inventory/Items/Component/Inv_ItemComponent.h"
#include "Inventory/Items/DataAssets/ItemDataAsset/Inv_ItemDataAsset.h"


// Sets default values
AInv_ItemShell::AInv_ItemShell()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
}

// Called when the game starts or when spawned
void AInv_ItemShell::BeginPlay()
{
	Super::BeginPlay();
	
	DelaySpawnItem();
}

// Called every frame
void AInv_ItemShell::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

UInv_ItemDataAsset* AInv_ItemShell::PickRandomItem()
{
	TArray<UInv_ItemDataAsset*> WeightedItemList;

	for (auto Item : Items)
	{
		if (Item.Value <= 0) continue;
		for (int i = 0; i <= Item.Value; ++i)
		{
			WeightedItemList.Add(Item.Key);
		}
	}
	
	int32 ChosenItemIndex = FMath::RandRange(0, WeightedItemList.Num()-1);
	UInv_ItemDataAsset* ItemDataAsset = WeightedItemList[ChosenItemIndex];
	return ItemDataAsset;
}

void AInv_ItemShell::ItemRemoved()
{
	DelaySpawnItem();
}

void AInv_ItemShell::SpawnItem()
{
	UInv_ItemDataAsset* ItemDataAsset = PickRandomItem();
	AInv_ItemActor* SpawnedItem = ItemDataAsset->GetItemManifest().SpawnPickupActor(this, GetActorLocation(), GetActorRotation(), false);
	
	UInv_ItemComponent* ItemComponent = SpawnedItem->FindComponentByClass<UInv_ItemComponent>();
	if (!IsValid(ItemComponent)) return;
	
	ItemComponent->ItemPickedUp.AddDynamic(this, &ThisClass::ItemRemoved);
}

void AInv_ItemShell::DelaySpawnItem()
{
	float TimerDelay = FMath::RandRange(MinSpawnDelay, MaxSpawnDelay);
	
	FTimerHandle DelaySpawnHandle;
	GetWorldTimerManager().SetTimer(
		DelaySpawnHandle, this, &AInv_ItemShell::SpawnItem, TimerDelay, false);
}

