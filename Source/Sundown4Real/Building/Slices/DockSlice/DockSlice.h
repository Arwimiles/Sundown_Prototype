// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Building/Interfaces/SliceInterface/SliceInterface.h"
#include "Building/Slices/BaseSlice/BaseSkyportSlice.h"
#include "DockSlice.generated.h"

class UCapsuleComponent;

UCLASS()
class SUNDOWN4REAL_API ADockSlice : public ABaseSkyportSlice, public ISliceInterface
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	ADockSlice();
	
	UFUNCTION()
	void OnDockingOverlapBegin(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult & SweepResult);

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	
private:
	
	virtual void UpdateStatMaxes_Implementation(float MaxEnergy, float MaxIntegrity) override;
	virtual void UpdateStats_Implementation(float Integrity, float Energy, float Visibility) override;
	
	UPROPERTY(EditAnywhere)
	TObjectPtr<UCapsuleComponent> DockingOverlap = nullptr;

};
