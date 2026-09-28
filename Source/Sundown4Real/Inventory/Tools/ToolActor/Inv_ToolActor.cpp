// Fill out your copyright notice in the Description page of Project Settings.


#include "Inv_ToolActor.h"

#include "Inventory/Items/InventoryItem/Inv_InventoryItem.h"
#include "Inventory/Items/Fragments/ItemFragment/Inv_ItemFragment.h"

// Sets default values
AInv_ToolActor::AInv_ToolActor()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	bReplicates = true;
}

// Called every frame
void AInv_ToolActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void AInv_ToolActor::SetToolFragment(FInv_ToolFragment* Fragment)
{
	ToolFragment = Fragment;
}

bool AInv_ToolActor::HasAttachment(FGameplayTag AttachmentTag) const
{
	if (ToolFragment == nullptr) return false;
	
	TArray<UInv_InventoryItem*> Attachments = ToolFragment->GetAttachments();
	for (const auto& Attachment : Attachments)
	{
		if (!IsValid(Attachment)) continue;
		if (Attachment->GetItemManifest().GetItemType().MatchesTag(AttachmentTag)) return true;
	}
	return false;
}

void AInv_ToolActor::SetToolEnergy(float Energy) const
{
	if (ToolFragment == nullptr) return;
	ToolFragment->SetEnergy(Energy);
}

float AInv_ToolActor::GetToolEnergy() const
{
	if (ToolFragment == nullptr) return 0;
	return ToolFragment->GetEnergy();
}

