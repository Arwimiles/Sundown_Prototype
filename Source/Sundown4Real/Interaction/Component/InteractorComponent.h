// ©2023 JDSherbert. All Rights Reserved.

#pragma once

#include <Runtime/Core/Public/CoreMinimal.h>

#include <Runtime/Engine/Classes/Components/ActorComponent.h>
#include <Runtime/Engine/Classes/GameFramework/HUD.h>
#include <Runtime/Engine/Classes/GameFramework/PlayerController.h>
#include <Runtime/UMG/Public/Blueprint/UserWidget.h>
#include "InputActionValue.h"
#include "Interaction/InteractionInterface/InteractionInterface.h"

#include "InteractorComponent.generated.h"

class AHUD;
class APlayerController;
class UInputAction;
class UUserWidget;

UCLASS( ClassGroup = (Custom), Blueprintable, meta = (BlueprintSpawnableComponent))
class SUNDOWN4REAL_API UInteractorComponent : public UActorComponent, public IInteractionInterface
{
	GENERATED_BODY()

public:	

	UInteractorComponent();
	
	void SetIsEnabled(const bool State);

private:
	
	bool bIsEnabled { true };

	/* Max distance to use/focus on actors. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Interaction", meta = (AllowPrivateAccess = "true"))
	float MaxInteractionRange;

	/* True only in first frame when focused on new usable actor. */
	UPROPERTY(Transient, VisibleInstanceOnly, Category = "Interaction")
	bool bHasNewFocus;

	/* Actor derived from UsableActor currently in center-view. */
	UPROPERTY(Transient, VisibleInstanceOnly, Category = "Interaction")
	AActor* FocusedInteractableActor;

	/* The associated player controller. */
	UPROPERTY(Transient, VisibleInstanceOnly, Category = "Interaction")
	APlayerController* PlayerController;

	bool bIsInteractableAComponent {false};

protected:

	virtual void BeginPlay() override;

public:

	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

protected:
	
	void Init();

public:

	/**
	* Raycast method. Scans for an interactable component on a hit object and returns the currently looked at object.
	* Called every tick.
	* @return UInteractableComponent* : The Interactable Component that is being looked at.
	*/
	UFUNCTION(BlueprintCallable, Category = "Interaction")
	AActor* RaycastForInteractable();

	/**
	* Setter method. Assigns the currently focused interactable component into the cache.
	* Invokes OnLookAt event.
	* @param NewInteractableActor : Sets this as the currently focused interactable.
	* @return UInteractableComponent* : The Interactable Component that is currently focused.
	*/
	UFUNCTION(BlueprintCallable, Category = "Interaction")
	AActor* AssignFocusedInteractable(AActor* NewInteractableActor);

	/**
	* Unsetter method. Unassigns the currently focused interactable component in the cache (sets to nullptr).
	* Invokes OnLookAway event.
	*/
	UFUNCTION(BlueprintCallable, Category = "Interaction")
	void UnassignFocusedInteractable();

	/**
	* Interaction method. Sends a message to the interactable component on the focused object in a generic way by using events on that component. 
	* @param Instigator : Should always be "this", or "self". Lets the interactable know who or what is interacting with it.
	*/
	UFUNCTION(BlueprintCallable, Category = "Interaction")
	void Interact(UInteractorComponent* Instigator);

	/**
	* Comparison method. Returns true if the new interactable component is the same as the currently focused interactable in the cache.
	* Used to help prevent multiple calls to OnLookAt events on the same interactable.
	* @param NewInteractableActor : The new interactable to compare.
	* @return bool : True if NewInteractableComponent matches the cached one.
	*/
	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "Interaction")
	FORCEINLINE bool CompareInteractable(AActor* NewInteractableActor) { return NewInteractableActor == FocusedInteractableActor; }

	/**
	* Getter method. Returns the owner's HUD, if it has one.
	* @return AHUD* : The HUD, if one is found. Otherwise, returns nullptr.
	*/
	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "Interaction")
	FORCEINLINE AHUD* GetInteractorHUD() const { return GetPlayerController()->GetHUD(); }
	
	UFUNCTION()
	APlayerController* GetPlayerController() const;
	
	UActorComponent* GetInteractableComponent() const;
	
};
