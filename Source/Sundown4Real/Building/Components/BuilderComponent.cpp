// Fill out your copyright notice in the Description page of Project Settings.


#include "BuilderComponent.h"

#include "AssetRegistry/AssetRegistryModule.h"
#include "Blueprint/UserWidget.h"
#include "Building/DataAssets/SliceDataAsset/SliceDataAsset.h"
#include "Building/SkyportParent/SkyportParent.h"
#include "Building/Slices/BaseSlice/BaseSkyportSlice.h"
#include "Building/Widgets/InsertButton/InsertButton.h"
#include "Building/Widgets/Menu/BuildingMenu.h"
#include "Building/Widgets/SkyportBuilderButton/SkyportBuilderButton.h"
#include "Building/Widgets/SkyportSliceSlot/SkyportSliceSlot.h"
#include "Building/Widgets/SliceItemDescription/SliceItemDescription.h"
#include "Building/Widgets/SliceMenuSlot/SliceMenuSlot.h"
#include "Components/CanvasPanel.h"
#include "Inventory/Crafting/Structs/RecipeEntryResultStruct/RecipeEntryResultStruct.h"
#include "Inventory/InventoryManagement/Components/PlayerInventoryComponent/Inv_PlayerInventoryComponent.h"
#include "Inventory/InventoryManagement/Utils/Inv_InventoryStatics.h"
#include "Inventory/Items/Fragments/FragmentTags/Inv_FragmentTags.h"
#include "Inventory/Items/Fragments/ItemFragment/Inv_ItemFragment.h"


// Sets default values for this component's properties
UBuilderComponent::UBuilderComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}

void UBuilderComponent::TickComponent(float DeltaTime, enum ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	if (bDragging == true)
	{
		float X, Y;
		OwningController->GetMousePosition(X, Y);
		FVector2D CurrentMousePosition = FVector2D(X, Y);
		
		FVector2D MousePositionDifference = MousePositionOnDragStart - CurrentMousePosition;
		CurrentSkyport->RotateCamera(MousePositionDifference);
	}
	if (bHoveringOverSlot == true)
	{
		SetItemDescriptionSizeAndPosition();
	}
}

// Called when the game starts
void UBuilderComponent::BeginPlay()
{
	Super::BeginPlay();
	
	RegisterSliceDataAssets();
	ConstructBuildingMenu();
	CreateSliceSlots();
	
	BuildingMenu->GetCancelButton()->SkyportButtonClicked.AddDynamic(this, &ThisClass::OnCancelButtonClicked);
	BuildingMenu->GetConfirmButton()->SkyportButtonClicked.AddDynamic(this, &ThisClass::OnConfirmButtonClicked);
	BuildingMenu->GetExitButton()->SkyportButtonClicked.AddDynamic(this, &ThisClass::OnExitButtonClicked);
	BuildingMenu->GetDeconstructButton()->SkyportButtonClicked.AddDynamic(this, &ThisClass::OnDeconstructButtonClicked);
	BuildingMenu->BuildingMenuMouseDown.AddDynamic(this, &ThisClass::OnMouseDragStarted);
	BuildingMenu->BuildingMenuMouseUp.AddDynamic(this, &ThisClass::OnMouseDragEnded);
}


void UBuilderComponent::BeginBuilding(ASkyportParent* Skyport)
{
	CurrentSkyport = Skyport;
	
	if (OwningController.IsValid()) OwningController->SetViewTarget(Skyport);
	
	RefreshSkyportSliceViewer();
	BuildingMenu->SetVisibility(ESlateVisibility::Visible);
		
	FInputModeGameAndUI InputMode;

	OwningController->SetInputMode(InputMode);
	OwningController->SetShowMouseCursor(true);
}

void UBuilderComponent::EndBuilding()
{
	if (CurrentSkyport == nullptr) return;
	
	CurrentSkyport = nullptr;
	
	if (OwningController.IsValid()) OwningController->SetViewTarget(OwningController->GetPawn());
	
	BuildingMenu->SetVisibility(ESlateVisibility::Collapsed);
		
	FInputModeGameOnly InputMode;

	OwningController->SetInputMode(InputMode);
	OwningController->SetShowMouseCursor(false);
}

void UBuilderComponent::ConstructBuildingMenu()
{
	OwningController = Cast<APlayerController>(GetOwner());
	if (!OwningController.IsValid()) return;
	
	BuildingMenu = CreateWidget<UBuildingMenu>(OwningController.Get(), BuildingMenuClass);
	BuildingMenu->AddToViewport();
	BuildingMenu->SetVisibility(ESlateVisibility::Collapsed);

}

void UBuilderComponent::RegisterSliceDataAssets()
{
	TArray<FAssetData> SliceDatas;

	FARFilter Filter;
	Filter.ClassPaths.Add(USliceDataAsset::StaticClass()->GetClassPathName());
	
	FAssetRegistryModule::GetRegistry().GetAssets(Filter, SliceDatas);
	
	for (auto& SliceData : SliceDatas)
	{
		USliceDataAsset* SliceDataAsset = Cast<USliceDataAsset>(SliceData.GetAsset());
		if (!IsValid(SliceDataAsset)) continue;
		
		SliceDataAssets.Add(SliceDataAsset);
	}
}

void UBuilderComponent::OnSkyportSliceSlotClicked(int Index, const FPointerEvent& MouseEvent)
{
	SkyportSliceSlotClicked(Index);
	BuildingMenu->SetDeconstructButtonVisibility(ESlateVisibility::Visible);
	BuildingMenu->SetMenuType(Main);
}

void UBuilderComponent::OnBaseSliceSlotClicked(int Index, const FPointerEvent& MouseEvent)
{
	SkyportSliceSlotClicked(Index);
	BuildingMenu->SetMenuType(Base);
}

void UBuilderComponent::SkyportSliceSlotClicked(int Index)
{
	// Ensure we haven't just clicked on a button that was already selected
	if (bAreWeInserting == false && SelectedSkyportSliceIndex == Index) return;
	
	bAreWeInserting = false;
	SelectedSkyportSliceIndex = Index;
	SwappingSlice = CurrentSkyport->GetSlices()[Index]->GetSliceDataAsset();
	BuildingMenu->SetCancelButtonVisibility(ESlateVisibility::Visible);
	BuildingMenu->SetConfirmButtonVisibility(ESlateVisibility::Collapsed);
	
	NewThingSelected();
	SkyportSliceSlots[Index]->SelectSlot();
}

void UBuilderComponent::OnInsertButtonClicked(int Index, const FPointerEvent& MouseEvent)
{
	// Ensure we haven't just clicked on a button that was already selected
	if (bAreWeInserting == true && SelectedSkyportSliceIndex == Index) return;
	
	bAreWeInserting = true;
	SelectedSkyportSliceIndex = Index;
	BuildingMenu->SetCancelButtonVisibility(ESlateVisibility::Visible);
	BuildingMenu->SetConfirmButtonVisibility(ESlateVisibility::Collapsed);
	
	NewThingSelected();
	InsertButtons[Index]->SelectButton();
	
	BuildingMenu->SetMenuType(Main);
}

void UBuilderComponent::OnCatalogueSliceSlotClicked(int Index, const FPointerEvent& MouseEvent)
{
	USliceDataAsset* SliceDataAsset = SliceDataAssets[Index];
	BuildingMenu->SetConfirmButtonVisibility(ESlateVisibility::Visible);
	
	// If another slice is pending, remove it
	if (bAreWeInserting == true)
	{
		if (IsValid(PendingSlice))
		{
			CurrentSkyport->RemoveSliceSimple(PendingSlice);
		}
		
		PendingSlice = CurrentSkyport->InsertSlice(SelectedSkyportSliceIndex, SliceDataAsset, SliceRotation);
	}
	else
	{
		PendingSlice = CurrentSkyport->SwapSlice(SelectedSkyportSliceIndex, SliceDataAsset, SliceRotation);
		// SkyportSliceSlots[SelectedSkyportSliceIndex]->SetSliceName(SliceDataAsset->GetSliceName());
	}
}

void UBuilderComponent::CreateSliceSlots()
{
	for (int i = 0; i < SliceDataAssets.Num(); i++)
	{
		USliceDataAsset* SliceDataAsset = SliceDataAssets[i];
		if (SliceDataAsset->GetItemManifest().GetItemType().MatchesTag(DockingRoofTagType)) continue;
		
		USliceMenuSlot* SliceSlot = CreateWidget<USliceMenuSlot>(OwningController.Get(), SliceSlotClass);
		
		const FInv_TextFragment* TextFragment = SliceDataAsset->GetItemManifest().GetFragmentOfTypeWithTag<FInv_TextFragment>(FragmentTags::ItemNameFragment);
		const FInv_ImageFragment* ImageFragment = SliceDataAsset->GetItemManifest().GetFragmentOfTypeWithTag<FInv_ImageFragment>(FragmentTags::IconFragment);
		if (TextFragment != nullptr) SliceSlot->SetSliceName(TextFragment->GetText());
		if (ImageFragment != nullptr) SliceSlot->SetSliceImage(ImageFragment->GetIcon());
		SliceSlot->SetIndex(i);
		SliceSlot->SliceSlotClicked.AddDynamic(this, &ThisClass::OnCatalogueSliceSlotClicked);
		SliceSlot->SliceSlotHovered.AddDynamic(this, &ThisClass::OnCatalogueSliceSlotHovered);
		SliceSlot->SliceSlotUnhovered.AddDynamic(this, &ThisClass::OnCatalogueSliceSlotUnhovered);
		
		
		if (SliceDataAsset->GetItemManifest().GetItemType().MatchesTag(BaseTagType))
		{
			BuildingMenu->AddMenuSliceToBaseScrollBox(SliceSlot);
		}
		else
		{
			BuildingMenu->AddMenuSliceToMainScrollBox(SliceSlot);
		}
	}
}

void UBuilderComponent::RefreshSkyportSliceViewer()
{
	BuildingMenu->ClearSkyportSliceVerticalBox();
	SkyportSliceSlots.Empty();
	InsertButtons.Empty();
	SelectedSkyportSliceIndex = INDEX_NONE;
	BuildingMenu->SetMenuType(Closed);
	
	TArray<TObjectPtr<ABaseSkyportSlice>> Slices = CurrentSkyport->GetSlices();
	
	for (int i = 0; i < Slices.Num(); i++)
	{
		ABaseSkyportSlice* Slice = Slices[i];
		
		// Create slice widget
		
		USkyportSliceSlot* SliceSlot = CreateWidget<USkyportSliceSlot>(OwningController.Get(), SkyportSliceSlotClass);
		SliceSlot->SetSliceName(Slice->GetSliceName());
		SliceSlot->SetSliceIndex(i);
		SkyportSliceSlots.Add(SliceSlot);
		
		if (i == 0)
		{
			SliceSlot->SetSliceLevel(TopSliceName);
		}
		else if (i == Slices.Num() - 1)
		{
			SliceSlot->SetSliceLevel(BottomSliceName);
			SliceSlot->SkyportSliceSlotClicked.AddDynamic(this, &ThisClass::OnBaseSliceSlotClicked);
		}
		else
		{
			FString StringToShow = (SliceName.ToString() + FString::FromInt(i));
			SliceSlot->SetSliceLevel(FText::FromString(StringToShow));
			
			SliceSlot->SkyportSliceSlotClicked.AddDynamic(this, &ThisClass::OnSkyportSliceSlotClicked);
		}
		
		BuildingMenu->AddWidgetToSkyportSliceVerticalBox(SliceSlot);
		
		// If this is not the first or last slice (as in the docking roof or base), create widget to insert slice inbetween
		
		if (i != Slices.Num() - 1)
		{
			UInsertButton* InsertButton = CreateWidget<UInsertButton>(OwningController.Get(), InsertButtonClass);
			InsertButton->SetIndexOfAbove(i);
			InsertButton->InsertButtonClicked.AddDynamic(this, &ThisClass::OnInsertButtonClicked);
			BuildingMenu->AddWidgetToSkyportSliceVerticalBox(InsertButton);
			InsertButtons.Add(InsertButton);
		}
	}
}

void UBuilderComponent::NewThingSelected()
{
	if (IsValid(PendingSlice))
	{
		CurrentSkyport->RemoveSlice(PendingSlice);
		PendingSlice = nullptr;
	}
	
	UnselectEverything();
}

void UBuilderComponent::UnselectEverything()
{
	for (auto& Button : InsertButtons)
	{
		Button->UnselectButton();
	}
	for (auto& Slot : SkyportSliceSlots)
	{
		Slot->UnselectSlot();
	}
}

void UBuilderComponent::OnCancelButtonClicked(const FPointerEvent& MouseEvent)
{
	if (IsValid(PendingSlice))
	{
		if (bAreWeInserting == true)
		{
			CurrentSkyport->RemoveSlice(PendingSlice);
		}
		else
		{
			CurrentSkyport->RemoveSliceSimple(PendingSlice);
			ABaseSkyportSlice* Slice = CurrentSkyport->InsertSlice(SelectedSkyportSliceIndex - 1, SwappingSlice, SliceRotation);
			Slice->ConfirmPlacement();
		}
		
		PendingSlice = nullptr;
	}
	
	SelectedSkyportSliceIndex = INDEX_NONE;
	UnselectEverything();
	BuildingMenu->SetMenuType(Closed);
	CollapseButtons();
}

void UBuilderComponent::CollapseButtons()
{
	BuildingMenu->SetCancelButtonVisibility(ESlateVisibility::Collapsed);
	BuildingMenu->SetConfirmButtonVisibility(ESlateVisibility::Collapsed);
	BuildingMenu->SetDeconstructButtonVisibility(ESlateVisibility::Collapsed);
}

void UBuilderComponent::OnConfirmButtonClicked(const FPointerEvent& MouseEvent)
{
	if (IsValid(PendingSlice))
	{
		if (bAreWeInserting)
		{
			PendingSlice->ConfirmPlacement();
			PendingSlice = nullptr;
			
			RefreshSkyportSliceViewer();
		}
		else
		{
			// This means we are swapping
			// We must check to see if we have enough resources and enough space for the items we are getting back in the players inventory
			
			UInv_PlayerInventoryComponent* InventoryComponent = UInv_InventoryStatics::GetPlayerInventoryComponent(OwningController.Get());
			TMap<UInv_ItemDataAsset*, int32> Recipe = PendingSlice->GetSliceDataAsset()->GetRecipe();
			
			bool bInventoryHasRoomForItems = InventoryComponent->TryAddRecipe(Recipe);
			
			if (bInventoryHasRoomForItems == true)
			{
				PendingSlice->ConfirmPlacement();
				PendingSlice = nullptr;
				
				SelectedSkyportSliceIndex = INDEX_NONE;
                UnselectEverything();
                BuildingMenu->SetMenuType(Closed);
			}
			else
			{
				return;
			}
		}
	} 
	
	CollapseButtons();
	
}

void UBuilderComponent::OnExitButtonClicked(const FPointerEvent& MouseEvent)
{
	EndBuilding();
}

void UBuilderComponent::OnDeconstructButtonClicked(const FPointerEvent& MouseEvent)
{
	UInv_PlayerInventoryComponent* InventoryComponent = UInv_InventoryStatics::GetPlayerInventoryComponent(OwningController.Get());
	TMap<UInv_ItemDataAsset*, int32> Recipe = CurrentSkyport->GetSlices()[SelectedSkyportSliceIndex]->GetSliceDataAsset()->GetRecipe();
			
	bool bInventoryHasRoomForItems = InventoryComponent->TryAddRecipe(Recipe);
	
	if (bInventoryHasRoomForItems == true)
	{
		CurrentSkyport->RemoveSlice(CurrentSkyport->GetSlices()[SelectedSkyportSliceIndex]);
		RefreshSkyportSliceViewer();
		CollapseButtons();
	}
}

void UBuilderComponent::RotateSlice(float InputValue)
{
	if (!IsValid(CurrentSkyport)) return;
	
	SliceRotation = SliceRotation + (45 * InputValue);
	
	if (SliceRotation < 0) SliceRotation = 360;
	else if (SliceRotation > 360) SliceRotation = 0;
	
	if (SelectedSkyportSliceIndex != INDEX_NONE)
	{
		CurrentSkyport->RotateSlice(SelectedSkyportSliceIndex, SliceRotation);
	}
}

void UBuilderComponent::OnMouseDragStarted()
{
	float X, Y;
	OwningController->GetMousePosition(X, Y);
	MousePositionOnDragStart = FVector2D(X, Y);
	
	bDragging = true;
}

void UBuilderComponent::OnMouseDragEnded()
{
	bDragging = false;
	
	CurrentSkyport->RotateCameraEnded();
}

void UBuilderComponent::OnCatalogueSliceSlotHovered(int Index)
{
	USliceDataAsset* SliceDataAsset = SliceDataAssets[Index];
	
	const auto& Manifest = SliceDataAsset->GetItemManifest();
	USliceItemDescription* DescriptionWidget = GetSliceDescription();
	DescriptionWidget->SetVisibility(ESlateVisibility::HitTestInvisible);
	Manifest.AssimilateInventoryFragments(DescriptionWidget);
	
	TMap<UInv_ItemDataAsset*, int32> Recipe = SliceDataAsset->GetRecipe();
	TTuple<bool, TArray<FRecipeEntryResultStruct>> RecipeResult = UInv_InventoryStatics::GetPlayerInventoryComponent(OwningController.Get())->QueryRecipe(Recipe);
	DescriptionWidget->AssimilateRecipe(Recipe, RecipeResult.Value);
	DescriptionWidget->SetSliceDescriptionStats(SliceDataAsset->GetIntegrityModifier(), SliceDataAsset->GetEnergyModifier(), SliceDataAsset->GetVisibilityModifier());
	
	SetItemDescriptionSizeAndPosition();
	bHoveringOverSlot = true;
}

void UBuilderComponent::OnCatalogueSliceSlotUnhovered()
{
	SliceItemDescription->SetVisibility(ESlateVisibility::Collapsed);
	bHoveringOverSlot = false;
}

USliceItemDescription* UBuilderComponent::GetSliceDescription()
{
	if (!IsValid(SliceItemDescription))
	{
		SliceItemDescription = CreateWidget<USliceItemDescription>(OwningController.Get(), SliceItemDescriptionClass);
		SliceItemDescription->SetVisibility(ESlateVisibility::Collapsed);
		BuildingMenu->GetCanvasPanel()->AddChild(SliceItemDescription);
	}
	return SliceItemDescription;
}

void UBuilderComponent::SetItemDescriptionSizeAndPosition()
{
	UInv_InventoryStatics::GetPlayerInventoryComponent(OwningController.Get())->SetItemDescriptionSizeAndPosition(SliceItemDescription, BuildingMenu->GetCanvasPanel());
}