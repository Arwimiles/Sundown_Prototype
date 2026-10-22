// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "GameplayTagContainer.h"
#include "Inv_ToolActor.generated.h"

struct FInv_ToolFragment;

UCLASS()
class SUNDOWN4REAL_API AInv_ToolActor : public AActor
{
	GENERATED_BODY()

public:
	
	AInv_ToolActor();
	virtual void Tick(float DeltaTime) override;
	void SetToolFragment(FInv_ToolFragment* Fragment);
	virtual void PrimaryUseTool() {}
	virtual void SecondaryUseTool() {}
	virtual void AxisUseTool(float InputValue) {}
	bool HasAttachment(FGameplayTag AttachmentTag) const;
	void SetOwningPlayerController(const TWeakObjectPtr<APlayerController> Controller) { OwningPlayerController = Controller; }
	
protected:
	
	void SetToolEnergy(float Energy) const;
	float GetToolEnergy() const;
	
	TWeakObjectPtr<APlayerController> OwningPlayerController;
	
private:
	
	FInv_ToolFragment* ToolFragment;
};
