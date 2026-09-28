// ©2023 JDSherbert. All Rights Reserved.

#include "Inv_InteractorComponent.h"

#include <Runtime/Engine/Classes/Components/InputComponent.h>
#include <Runtime/Engine/Classes/GameFramework/Character.h>
#include <Runtime/Engine/Classes/GameFramework/HUD.h>
#include <Runtime/UMG/Public/Blueprint/UserWidget.h>

#include "EnhancedInput/Public/EnhancedInputComponent.h"
#include "EnhancedInput/Public/EnhancedInputSubsystems.h"
#include "InputMappingContext.h"
#include "Interaction/InteractionInterface/InteractionInterface.h"
#include "Inventory/Items/Component/Inv_ItemComponent.h"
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

UInv_InteractorComponent::UInv_InteractorComponent()
	: MaxInteractionRange(InteractorComponentDefs::DefaultMaxInteractionRange)
	, bHasNewFocus(false)
	, FocusedInteractableActor(nullptr)
	, bDebugMode(false)
	, PlayerController(nullptr)
	, InteractAction(nullptr)
{
	PrimaryComponentTick.bCanEverTick = true;
	SetIsReplicatedByDefault(true);
}

void UInv_InteractorComponent::SetIsEnabled(const bool State)
{
	bIsEnabled = State;
	if (bIsEnabled == false)
	{
		UnassignFocusedInteractable();
	}
}

/* ------------------------------------------------------------------------------- */

void UInv_InteractorComponent::BeginPlay()
{
	Super::BeginPlay();
	Init();
}

/* ------------------------------------------------------------------------------- */

void UInv_InteractorComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	if (bIsEnabled == false) return;
	
	RaycastForInteractable();
}

/* ------------------------------------------------------------------------------- */

void UInv_InteractorComponent::Init()
{
	PlayerController = GetPlayerController();
}


/* ------------------------------------------------------------------------------- */

UUserWidget* UInv_InteractorComponent::MakeUIWidget(TSubclassOf<UUserWidget> Template, UUserWidget* Instance, FName UIName)
{
	// Create UI instance widget and apply to PlayerController
	if (Instance == nullptr && Template != nullptr) 
	{
		Instance = CreateWidget<UUserWidget>
		(
			GetPlayerController(),
			Template,
			UIName
		);
	}

	// Shove it into the viewport and collapse it to make it invisible
	if (Instance != nullptr)
	{
		Instance->AddToViewport(0);
		Instance->SetVisibility(ESlateVisibility::Collapsed);
	}
	return Instance;
}

/* ------------------------------------------------------------------------------- */

AActor* UInv_InteractorComponent::RaycastForInteractable()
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

AActor* UInv_InteractorComponent::AssignFocusedInteractable(AActor* NewActor)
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

void UInv_InteractorComponent::UnassignFocusedInteractable()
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

void UInv_InteractorComponent::Interact(UInv_InteractorComponent* Instigator)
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

APlayerController* UInv_InteractorComponent::GetPlayerController() const
{
	APlayerController* Controller = CastChecked<APlayerController>(GetOwner());
	if (IsValid(Controller))
	{
		return Controller;
	}
	return nullptr;
}

/* ------------------------------------------------------------------------------- */

UActorComponent* UInv_InteractorComponent::GetInteractableComponent() const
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