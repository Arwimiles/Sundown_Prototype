// ©2023 JDSherbert. All Rights Reserved.

#pragma once

#include <Runtime/Core/Public/CoreMinimal.h>

#include <Runtime/CoreUObject/Public/UObject/Interface.h>

#include "InteractionInterface.generated.h"

class UInv_InteractableComponent;
class UInv_InteractorComponent;

UINTERFACE(MinimalAPI)
class UInteractionInterface : public UInterface
{
	GENERATED_BODY()
};

/* ---------------------------- Interface Definition ----------------------------- */

/**
* Interactable Component Interface. Receives calls from an Interactor Component.
* Define custom behavior in the inherited interface's "Interact" method.
*/

class SUNDOWN4REAL_API IInteractionInterface
{
	GENERATED_BODY()

public:

	/**
	* Interaction method. Should be called only by an Interactor Component when the input action is pressed, once.
	* @param InteractInstigator : The interactor component that is interacting with this object.
	*/
	virtual void Interact(UInv_InteractorComponent* InteractInstigator) = 0;
	
	virtual FString PickUpMessage();
	
};