#include "Inv_ItemFragment.h"

#include "Components/SkeletalMeshComponent.h"
#include "Engine/Engine.h"
#include "Player/StatsComponent/StatsComponent.h"
#include "Inventory/Tools/ToolActor/Inv_ToolActor.h"
#include "Inventory/Widgets/Composite/CompositeBase/Inv_CompositeBase.h"
#include "Inventory/Widgets/Composite/LeafImage/Inv_Leaf_Image.h"
#include "Inventory/Widgets/Composite/LeafLabeledValue/Inv_Leaf_LabeledValue.h"
#include "Inventory/Widgets/Composite/LeafText/Inv_Leaf_Text.h"

void FInv_InventoryItemFragment::Assimilate(UInv_CompositeBase* Composite) const
{
	if (!MatchesWidgetTag(Composite)) return;
	Composite->Expand();
}

bool FInv_InventoryItemFragment::MatchesWidgetTag(const UInv_CompositeBase* Composite) const
{
	return Composite->GetFragmentTag().MatchesTagExact(GetFragmentTag());
}

void FInv_ImageFragment::Assimilate(UInv_CompositeBase* Composite) const
{
	FInv_InventoryItemFragment::Assimilate(Composite);
	if (!MatchesWidgetTag(Composite)) return;
	
	UInv_Leaf_Image* Image = Cast<UInv_Leaf_Image>(Composite);
	if (!IsValid(Image)) return;
	
	Image->SetImage(Icon);
	Image->SetBoxSize(IconDimensions);
	Image->SetImageSize(IconDimensions);
}

void FInv_TextFragment::Assimilate(UInv_CompositeBase* Composite) const
{
	FInv_InventoryItemFragment::Assimilate(Composite);
	if (!MatchesWidgetTag(Composite)) return;

	UInv_Leaf_Text* LeafText = Cast<UInv_Leaf_Text>(Composite);
	if (!IsValid(LeafText)) return;
	
	LeafText->SetText(FragmentText);

	
}

void FInv_LabeledNumberFragment::Assimilate(UInv_CompositeBase* Composite) const
{
	FInv_InventoryItemFragment::Assimilate(Composite);
	if (!MatchesWidgetTag(Composite)) return;

	UInv_Leaf_LabeledValue* LabeledValue = Cast<UInv_Leaf_LabeledValue>(Composite);
	if (!IsValid(LabeledValue)) return;	
	
	LabeledValue->SetText_Label(Text_Label, bCollapseLabel);

	FNumberFormattingOptions Options;
	Options.MaximumFractionalDigits = 0;
	Options.MinimumFractionalDigits = 0;
	
	LabeledValue->SetText_Value(FText::AsNumber(Value, &Options), bCollapseValue);
}


void FInv_ConsumableFragment::OnConsume(APlayerController* PC)
{
	for (auto& Modifier : ConsumeModifiers)
	{
		auto& ModRef = Modifier.GetMutable();
		ModRef.OnConsume(PC);
	}
}

void FInv_ConsumableFragment::Assimilate(UInv_CompositeBase* Composite) const
{

	FInv_InventoryItemFragment::Assimilate(Composite);
	for (const auto& Modifier : ConsumeModifiers)
	{
		const auto& ModRef = Modifier.Get();
		ModRef.Assimilate(Composite);
	}
}

void FInv_HungerFragment::OnConsume(APlayerController* PC)
{
	// Get a stats component from the PC or the PC->GetPawn()
	// or get the Ability System Component and apply a gameplay effect
	// or call an interface function for Healing()
	
	UStatsComponent* StatsComponent = PC->FindComponentByClass<UStatsComponent>();
	if (!IsValid(StatsComponent)) return;
	StatsComponent->AddHunger(GetValue());
}

void FInv_HealFragment::OnConsume(APlayerController* PC)
{
	UStatsComponent* StatsComponent = PC->FindComponentByClass<UStatsComponent>();
	if (!IsValid(StatsComponent)) return;
	StatsComponent->AddHealth(GetValue());
}

void FInv_AttachmentFragment::OnEquip(APlayerController* PC)
{
	if (bEquipped) return;
	bEquipped = true;
	for (auto& Modifier : AttachmentModifiers)
	{
		auto& ModRef = Modifier.GetMutable();
		ModRef.OnEquip(PC);
	}
}

void FInv_AttachmentFragment::OnUnequip(APlayerController* PC)
{
	if (!bEquipped) return;
	bEquipped = false;
	for (auto& Modifier : AttachmentModifiers)
	{
		auto& ModRef = Modifier.GetMutable();
		ModRef.OnUnequip(PC);
	}
}

void FInv_AttachmentFragment::Assimilate(UInv_CompositeBase* Composite) const
{
	for (const auto& Modifier : AttachmentModifiers)
	{
		const auto& ModRef = Modifier.Get();
		ModRef.Assimilate(Composite);
	}}


void FInv_ThirstFragment::OnConsume(APlayerController* PC)
{
	UStatsComponent* StatsComponent = PC->FindComponentByClass<UStatsComponent>();
	if (!IsValid(StatsComponent)) return;
	StatsComponent->AddThirst(GetValue());
}

// Equipment Fragments
//

AInv_ToolActor* FInv_ToolFragment::SpawnAttachedActor(USkeletalMeshComponent* AttachMesh) const
{
	if (!IsValid(ToolActorClass) || !IsValid(AttachMesh)) return nullptr;
	
	AInv_ToolActor* SpawnedActor = AttachMesh->GetWorld()->SpawnActor<AInv_ToolActor>(ToolActorClass);
	SpawnedActor->AttachToComponent(AttachMesh, FAttachmentTransformRules::SnapToTargetNotIncludingScale, SocketAttachPoint);
	SpawnedActor->SetActorRelativeTransform(RelativeToolOffset);
	return SpawnedActor;
}

void FInv_ToolFragment::DestroyAttachedActor() const
{
	if (EquippedToolActor.IsValid())
	{
		EquippedToolActor->Destroy();
	}
}

void FInv_ToolFragment::SetToolActor(AInv_ToolActor* ToolActor)
{
	EquippedToolActor = ToolActor;
}

void FInv_ToolFragment::SetEnergy(const float NewAmount)
{
	FMath::Clamp(NewAmount, 0, MaxEnergy);
	Energy = NewAmount;
}

void FInv_ToolFragment::AddAttachment(UInv_InventoryItem* Attachment)
{
	Attachments.Add(Attachment);
}

void FInv_ToolFragment::RemoveAttachment(UInv_InventoryItem* Attachment)
{
	Attachments.Remove(Attachment);
}
