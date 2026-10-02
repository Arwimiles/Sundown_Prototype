// ©2023 JDSherbert. All Rights Reserved.

#include "InteractorComponent.h"

#include <Runtime/Engine/Classes/Components/InputComponent.h>
#include <Runtime/Engine/Classes/GameFramework/Character.h>
#include <Runtime/Engine/Classes/GameFramework/HUD.h>
#include <Runtime/UMG/Public/Blueprint/UserWidget.h>

#include "EnhancedInput/Public/EnhancedInputComponent.h"
#include "EnhancedInput/Public/EnhancedInputSubsystems.h"
#include "Interaction/InteractionInterface/InteractionInterface.h"
#include "Player/PlayerController/SunsuitController.h"
#include "UI/HUDWidget/HUDWidget.h"

/* --------------------------------- Namespace ----------------------------------- */

namespace InteractorComponentDefs
{
	const TCHAR* DefaultTraceLineName = TEXT("Interaction");
	// Set trace channel to the interaction trace channel
	const ECollisionChannel DefaultInteractionCollisionChannel = ECollisionChannel::ECC_GameTraceChannel2;
	constexpr float DefaultMaxInteractionRange = 200.0f;
}

/* ---------------------------- Method Definitions ------------------------------- */

UInteractorComponent::UInteractorComponent()
	: MaxInteractionRange(InteractorComponentDefs::DefaultMaxInteractionRange)
	, bHasNewFocus(false)
	, FocusedInteractableActor(nullptr)
	, PlayerController(nullptr)
{
	PrimaryComponentTick.bCanEverTick = true;
	SetIsReplicatedByDefault(true);
}

void UInteractorComponent::SetIsEnabled(const bool State)
{
	bIsEnabled = State;
	if (bIsEnabled == false)
	{
		UnassignFocusedInteractable();
	}
}

/* ------------------------------------------------------------------------------- */

void UInteractorComponent::BeginPlay()
{
	Super::BeginPlay();
	Init();
}

/* ------------------------------------------------------------------------------- */

void UInteractorComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	if (bIsEnabled == false) return;
	
	RaycastForInteractable();
}

/* ------------------------------------------------------------------------------- */

void UInteractorComponent::Init()
{
	PlayerController = GetPlayerController();
}

/* ------------------------------------------------------------------------------- */

AActor* UInteractorComponent::RaycastForInteractable()
{
	if (AController* Controller = GetPlayerController())
	{
		FVector camLoc;
		FRotator camRot;
		Controller->GetPlayerViewPoint(camLoc, camRot);
		const FVector TraceStart = camLoc;
		const FVector Direction = camRot.Vector();
		const FVector TraceEnd = TraceStart + (Direction * MaxInteractionRange);

		FCollisionQueryParams TraceParams(InteractorComponentDefs::DefaultTraceLineName, true, Controller);
		TraceParams.AddIgnoredActor(Controller);
		TraceParams.bDebugQuery = true;
		TraceParams.bReturnPhysicalMaterial = false;
		TraceParams.bTraceComplex = true;

		if (const UWorld* World = GetWorld())
		{
			FHitResult OutHit(ForceInit);
			
			GetWorld()->LineTraceSingleByChannel
			(
				OutHit,
				TraceStart, 
				TraceEnd, 
				InteractorComponentDefs::DefaultInteractionCollisionChannel, 
				TraceParams
			);
			
			if (OutHit.bBlockingHit)
			{
				if (AActor* Actor = OutHit.GetActor())
				{
					return AssignFocusedInteractable(Actor);
				}
			}
		}

		UnassignFocusedInteractable();
	}
	
	return nullptr;
}

/* ------------------------------------------------------------------------------- */

AActor* UInteractorComponent::AssignFocusedInteractable(AActor* NewActor)
{
	if (!CompareInteractable(NewActor))
	{
		FocusedInteractableActor = NewActor;
		if (FocusedInteractableActor != nullptr)
		{
			ASunsuitController* Controller = Cast<ASunsuitController>(PlayerController);
			if (Controller)
			{
				if (Cast<IInteractionInterface>(FocusedInteractableActor))
                {
					bIsInteractableAComponent = false;
                	const FString Message = Cast<IInteractionInterface>(FocusedInteractableActor)->PickUpMessage();
                	Controller->GetHUDWidget()->ShowPickupMessage(Message);
					
                }
				
				else
				{
					UActorComponent* Component = GetInteractableComponent();
					if (!IsValid(Component)) return nullptr;
					
					bIsInteractableAComponent = true;
					const FString Message = Cast<IInteractionInterface>(Component)->PickUpMessage();
					Controller->GetHUDWidget()->ShowPickupMessage(Message);
				}
			}
			
		}

		return FocusedInteractableActor;
	}

	return nullptr;
}

/* ------------------------------------------------------------------------------- */

void UInteractorComponent::UnassignFocusedInteractable()
{
	if (FocusedInteractableActor != nullptr)
	{
		ASunsuitController* Controller = Cast<ASunsuitController>(PlayerController);
		if (Controller)
		{
            if (FocusedInteractableActor)
            {
            	Controller->GetHUDWidget()->HidePickupMessage();
            }
		}
		
		FocusedInteractableActor = nullptr;
	}
}

/* ------------------------------------------------------------------------------- */

void UInteractorComponent::Interact(UInteractorComponent* Instigator)
{
	if (bIsEnabled == false) return;
	
	if (FocusedInteractableActor != nullptr)
	{
		if (bIsInteractableAComponent == false)
		{
			if (Cast<IInteractionInterface>(FocusedInteractableActor))
            {
            	Cast<IInteractionInterface>(FocusedInteractableActor)->Interact(Instigator);	
            }
		}
		else
		{
			Cast<IInteractionInterface>(GetInteractableComponent())->Interact(Instigator);	
		}
	}
}

/* ------------------------------------------------------------------------------- */

APlayerController* UInteractorComponent::GetPlayerController() const
{
	APlayerController* Controller = CastChecked<APlayerController>(GetOwner());
	if (IsValid(Controller))
	{
		return Controller;
	}
	return nullptr;
}

/* ------------------------------------------------------------------------------- */

UActorComponent* UInteractorComponent::GetInteractableComponent() const
{
	TSet<UActorComponent*> Components = FocusedInteractableActor->GetComponents();
	for (auto Component : Components)
	{
		if (Cast<IInteractionInterface>(Component))
		{
			return Component;
		}
	}
	
	return nullptr;
}