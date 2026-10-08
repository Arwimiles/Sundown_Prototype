#pragma once

#include "CoreMinimal.h"
#include "Inventory/InventoryManagement/GridSlot/GridTypes/Inv_GridTypes.h"
#include "StructUtils/InstancedStruct.h"
#include "GameplayTagContainer.h"
#include "Templates/SubclassOf.h"

#include "Inv_ItemManifest.generated.h"


/**
 * The item manifest contains all of the nessesary data
 * for creating a new inventory item
 */

class AInv_ItemActor;
class UInv_InventoryItem;
struct FInv_ItemFragment;
class UInv_CompositeBase;

USTRUCT(BlueprintType)
struct SUNDOWN4REAL_API FInv_ItemManifest
{
	GENERATED_BODY()
	
	TArray<TInstancedStruct<FInv_ItemFragment>>&  GetFragmentsMutable() { return Fragments; }
	UInv_InventoryItem* Manifest(UObject*  NewOuter);
	FGameplayTag GetItemType() const { return ItemType; }
	TSubclassOf<AActor> GetActorClass() const { return PickupActorClass; }
	void AssimilateInventoryFragments(UInv_CompositeBase* Composite) const;
	
	template<typename T> requires std::derived_from<T, FInv_ItemFragment>
	const T* GetFragmentOfTypeWithTag(const FGameplayTag& FragmentTag) const;
	
	template<typename T> requires std::derived_from<T, FInv_ItemFragment>
	const T* GetFragmentOfType() const;
	
	template<typename T> requires std::derived_from<T, FInv_ItemFragment>
	T* GetFragmentOfTypeMutable();
	
	template<typename T> requires std::derived_from<T, FInv_ItemFragment>
	TArray<const T*> GetAllFragmentsOfType() const;
	
	AInv_ItemActor* SpawnPickupActor(const UObject* WorldContextObject, const FVector& SpawnLocation, const FRotator& SpawnRotation, const bool bShouldItemDrop);
	
	void ClearFragments();

	// function to allow data assets to populate manifests
	template<typename FragmentType> requires std::derived_from<FragmentType, FInv_ItemFragment>
	FragmentType* CreateItemFragment();
	

private:
	
	UPROPERTY(EditAnywhere, Category = "Inventory", meta = (ExcludeBaseStruct))
	TArray<TInstancedStruct<FInv_ItemFragment>> Fragments;
	
	UPROPERTY(EditAnywhere, Category = "Inventory")
	FGameplayTag ItemType;
	
	UPROPERTY(EditAnywhere, Category = "Inventory")
	TSubclassOf<AActor> PickupActorClass;	
	
};

template<typename T>
requires std::derived_from<T, FInv_ItemFragment>
const T* FInv_ItemManifest::GetFragmentOfTypeWithTag(const FGameplayTag& FragmentTag) const
{
	for (const TInstancedStruct<FInv_ItemFragment>& Fragment : Fragments)
	{
		if (const T* FragmentPtr = Fragment.GetPtr<T>())
		{
			if (!FragmentPtr->GetFragmentTag().MatchesTagExact(FragmentTag)) continue;
			return FragmentPtr;
		}
	}
	
	return nullptr;
}

template <typename T> 
requires std::derived_from<T, FInv_ItemFragment>
const T* FInv_ItemManifest::GetFragmentOfType() const
{
	for (const TInstancedStruct<FInv_ItemFragment>& Fragment : Fragments)
	{
		if (const T* FragmentPtr = Fragment.GetPtr<T>())
		{
			return FragmentPtr;
		}
	}
	
	return nullptr;
}

template <typename T> 
requires std::derived_from<T, FInv_ItemFragment>
T* FInv_ItemManifest::GetFragmentOfTypeMutable()
{
	for (TInstancedStruct<FInv_ItemFragment>& Fragment : Fragments)
	{
		if (T* FragmentPtr = Fragment.GetMutablePtr<T>())
		{
			return FragmentPtr;
		}
	}
	
	return nullptr;
}

template <typename T> requires std::derived_from<T, FInv_ItemFragment>
TArray<const T*> FInv_ItemManifest::GetAllFragmentsOfType() const
{
	TArray<const T*> Result;
	for (const TInstancedStruct<FInv_ItemFragment>& Fragment : Fragments)
	{
		if (const T* FragmentPtr = Fragment.GetPtr<T>())
		{
			Result.Add(FragmentPtr);
		}
	}
	return Result;
}

template <typename FragmentType> requires std::derived_from<FragmentType, FInv_ItemFragment>
FragmentType* FInv_ItemManifest::CreateItemFragment()
{
	// Add a new FragmentType entry to the array and return it. Should be filled in by the calling function.
	TInstancedStruct<FragmentType> NewStruct = TInstancedStruct<FragmentType>::Make();
	Fragments.Add(NewStruct);
	return Fragments.Last().GetMutablePtr<FragmentType>();
}

