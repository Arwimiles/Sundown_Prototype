#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "Engine/Texture2D.h"
#include "Inventory/Items/DataAssets/ItemDataAsset/Inv_ItemDataAsset.h"
#include "StructUtils/InstancedStruct.h"

#include "Inv_ItemFragment.generated.h"

class UDatabankDataAsset;
class UInv_StatsComponent;
class AInv_ToolActor;
class AInv_EquipActor;
class APlayerController;

USTRUCT(BlueprintType)
struct FInv_ItemFragment
{
	GENERATED_BODY()
	
	FInv_ItemFragment() {}
	FInv_ItemFragment(const FInv_ItemFragment&) = default;
	FInv_ItemFragment& operator = (const FInv_ItemFragment&) = default;
	FInv_ItemFragment(FInv_ItemFragment&&) = default;
	FInv_ItemFragment& operator = (FInv_ItemFragment&&) = default;
	virtual ~FInv_ItemFragment() {}
	
	FGameplayTag GetFragmentTag() const { return FragmentTag; }
	void SetFragmentTag(FGameplayTag Tag) { FragmentTag = Tag; }
	virtual void Manifest() {}
private:
	
	UPROPERTY(EditAnywhere, Category = "Inventory", meta = (Categories="FragmentTags"))
	FGameplayTag FragmentTag = FGameplayTag::EmptyTag;
};

/*
 * Item Fragment specifically for assimilation into a widget
 */
class UInv_CompositeBase;
USTRUCT(BlueprintType)
struct FInv_InventoryItemFragment : public FInv_ItemFragment
{
	GENERATED_BODY()
	
	virtual void Assimilate(UInv_CompositeBase* Composite) const;
protected:
	bool MatchesWidgetTag(const UInv_CompositeBase* Composite) const;
};


USTRUCT(BlueprintType)
struct FInv_GridFragment : public FInv_ItemFragment
{
	GENERATED_BODY()
	FIntPoint GetGridSize() const { return GridSize; }
	void SetGridSize(const FIntPoint& Size) { GridSize = Size; }
	float GetGridPadding() const { return GridPadding; }
	void SetGridPadding(float Padding) { GridPadding = Padding; }

private:
	
	UPROPERTY(EditAnywhere, Category = "Inventory")
	FIntPoint GridSize{1, 1};

	UPROPERTY(EditAnywhere, Category = "Inventory")
	float GridPadding{0.f};

};

USTRUCT(BlueprintType)
struct FInv_ImageFragment : public FInv_InventoryItemFragment
{
	GENERATED_BODY()
	
	UTexture2D* GetIcon() const { return Icon; }
	virtual void Assimilate(UInv_CompositeBase* Composite) const override;
	
private:
	
	UPROPERTY(EditAnywhere, Category = "Inventory")
	TObjectPtr<UTexture2D> Icon{nullptr};
	
	UPROPERTY(EditAnywhere, Category = "Inventory")
	FVector2D IconDimensions{44.f, 44.f};
};

USTRUCT(BlueprintType)
struct FInv_TextFragment : public FInv_InventoryItemFragment
{
	GENERATED_BODY()
	
	FText GetText() const { return FragmentText; }
	void SetText(const FText& Text) { FragmentText = Text; }
	virtual void Assimilate(UInv_CompositeBase* Composite) const override;

private:
	
	UPROPERTY(EditAnywhere, Category = "Inventory")
	FText FragmentText;
};

USTRUCT(BlueprintType)
struct FInv_LabeledNumberFragment : public FInv_InventoryItemFragment
{
	GENERATED_BODY()
	virtual void Assimilate(UInv_CompositeBase* Composite) const override;
	float GetValue() const { return Value; }
	
private:
	
	UPROPERTY(EditAnywhere, Category = "Inventory")
	FText Text_Label{};
	
	UPROPERTY(EditAnywhere, Category = "Inventory")
	float Value{0.f};
	
	UPROPERTY(EditAnywhere, Category = "Inventory")
	bool bCollapseLabel{false};
	
	UPROPERTY(EditAnywhere, Category = "Inventory")
	bool bCollapseValue{false};
};


// Consume Fragments

USTRUCT(BlueprintType)
struct FInv_ConsumeModifier : public FInv_LabeledNumberFragment
{
	GENERATED_BODY()
	
	virtual void OnConsume(APlayerController* PC) {}

};

USTRUCT(BlueprintType)
struct FInv_ConsumableFragment : public FInv_InventoryItemFragment
{
	GENERATED_BODY()
	
	virtual void OnConsume(APlayerController* PC);
	virtual void Assimilate(UInv_CompositeBase* Composite) const override;
private:
	
	UPROPERTY(EditAnywhere, Category = "Inventory", meta = (ExcludeBaseStruct))
	TArray<TInstancedStruct<FInv_ConsumeModifier>> ConsumeModifiers;
};



USTRUCT(BlueprintType)
struct FInv_HungerFragment : public FInv_ConsumeModifier
{
	GENERATED_BODY()
	
	virtual void OnConsume(APlayerController* PC) override;
};

USTRUCT(BlueprintType)
struct FInv_ThirstFragment : public FInv_ConsumeModifier
{
	GENERATED_BODY()
	
	virtual void OnConsume(APlayerController* PC) override;
};

USTRUCT(BlueprintType)
struct FInv_HealFragment : public FInv_ConsumeModifier
{
	GENERATED_BODY()
	
	virtual void OnConsume(APlayerController* PC) override;
};

// Equipment
//

USTRUCT(BlueprintType)
struct FInv_AttachmentModifier : public FInv_LabeledNumberFragment
{
	GENERATED_BODY()

	virtual void OnEquip(APlayerController* PC) {}
	virtual void OnUnequip(APlayerController* PC) {}
	
};

USTRUCT(BlueprintType)
struct FInv_AttachmentFragment : public FInv_InventoryItemFragment
{
	GENERATED_BODY()
	
	bool bEquipped{false};
	void OnEquip(APlayerController* PC);
	void OnUnequip(APlayerController* PC);
	virtual void Assimilate(UInv_CompositeBase* Composite) const override;
private:
	
	UPROPERTY(EditAnywhere, Category = "Inventory", meta = (ExcludeBaseStruct))
	TArray<TInstancedStruct<FInv_AttachmentModifier>> AttachmentModifiers;
};

// Equipment
//

UENUM(BlueprintType)
enum class EInv_ToolOverlayState : uint8
{
	UprightHandle,
	ForwardHandle,
	Trigger,
	Default,
};

USTRUCT(BlueprintType)
struct FInv_ToolFragment : public FInv_InventoryItemFragment
{
	GENERATED_BODY()
	
	
	AInv_ToolActor* SpawnAttachedActor(USkeletalMeshComponent* AttachMesh) const;
	void DestroyAttachedActor() const;
	void SetToolActor(AInv_ToolActor* ToolActor);
	void SetEnergy(const float NewAmount);
	float GetEnergy() const { return Energy; }
	int8 GetNumAttachmentSlots() const { return AttachmentSlots; }
	FGameplayTag GetAttachmentTypeTag() const { return AttachmentTypeTag; }
	EInv_ToolOverlayState GetToolOverlayState() const { return ToolOverlayState; }
	void AddAttachment(UInv_InventoryItem* Attachment);
	void RemoveAttachment(UInv_InventoryItem* Attachment);
	TArray<UInv_InventoryItem*> GetAttachments() const { return Attachments; }
	
private:
	
	UPROPERTY(EditAnywhere, Category = "Inventory")
	float Energy = 100;
	
	UPROPERTY(EditAnywhere, Category = "Inventory")
	float MaxEnergy = 100;
	
	UPROPERTY(EditAnywhere, Category = "Inventory")
	TSubclassOf<AInv_ToolActor> ToolActorClass = nullptr;
	
	UPROPERTY(EditAnywhere, Category = "Inventory")
	EInv_ToolOverlayState ToolOverlayState = EInv_ToolOverlayState::Default;
	
	UPROPERTY(EditAnywhere, Category = "Inventory")
	int8 AttachmentSlots = 0;
	
	UPROPERTY(EditAnywhere, Category = "Inventory", meta = (Categories = "GameItems.Attachments"))
	FGameplayTag AttachmentTypeTag;
	
	UPROPERTY()
	TArray<TObjectPtr<UInv_InventoryItem>> Attachments;
	
	UPROPERTY(EditAnywhere, Category = "Inventory")
	FTransform RelativeToolOffset;
	
	UPROPERTY(EditAnywhere, Category = "Inventory")
	FName SocketAttachPoint{NAME_None};
	
	TWeakObjectPtr<AInv_ToolActor> EquippedToolActor = nullptr;
};

USTRUCT(BlueprintType)
struct FInv_DatabankFragment : public FInv_ItemFragment
{
	GENERATED_BODY()
	
	UDatabankDataAsset* GetDatabankAsset() const { return DatabankDataAsset; }

private:
	
	UPROPERTY(EditAnywhere, Category = "Inventory")
	UDatabankDataAsset* DatabankDataAsset = nullptr;
	
};

