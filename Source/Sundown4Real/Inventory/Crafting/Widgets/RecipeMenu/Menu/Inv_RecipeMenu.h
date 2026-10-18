// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "Blueprint/UserWidget.h"
#include "Inv_RecipeMenu.generated.h"

class UCanvasPanel;
class UInv_CraftingItemDescription;
class UInv_CraftedItemDataAsset;
class UScrollBox;
class URecipeMenuCategory;

USTRUCT(BlueprintType)
struct FCategoryStruct
{
	GENERATED_BODY()

public:
	
	FText* GetCategoryName() { return &CategoryName; }
	FGameplayTag GetCategoryTag() const { return CategoryTags; }
	
private:
	
	UPROPERTY(EditAnywhere, Category = "Inventory")
	FText CategoryName;
	
	UPROPERTY(EditAnywhere, Category = "Inventory")
	FGameplayTag CategoryTags;
};

UCLASS()
class SUNDOWN4REAL_API UInv_RecipeMenu : public UUserWidget
{
	GENERATED_BODY()
	
public:
	
	virtual void NativeOnInitialized() override;
	void SetItemDescriptionSizeAndPosition();
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;
	
private:
	
	void PopulateMenu();
	UInv_CraftingItemDescription* GetCraftingItemDescription();
	
	UFUNCTION()
	void RecipeItemSlotHovered(UInv_CraftedItemDataAsset* CraftedItemDataAsset);
	
	UFUNCTION()
	void RecipeItemSlotUnHovered();
	
	UPROPERTY()
	UCanvasPanel* CanvasPanel;
	
	UPROPERTY(EditAnywhere, Category = "Inventory")
	TSubclassOf<URecipeMenuCategory> RecipeMenuCategoryClass;
		
	UPROPERTY()
	TObjectPtr<UInv_CraftingItemDescription> CraftingItemDescription;
	
	UPROPERTY(EditAnywhere, Category = "Inventory")
	TSubclassOf<UInv_CraftingItemDescription> CraftingItemDescriptionClass;
	
	UPROPERTY(EditDefaultsOnly, Category = "Inventory")
	TArray<FCategoryStruct> Categories;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UScrollBox> ScrollBox;
	
	bool bHoveringOverSlot;
	
};
