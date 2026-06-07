// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BasePawn.h"
#include "Tower.generated.h"

/**
 * 
 */
UCLASS()
class BATTLEBLASTER_API ATower : public ABasePawn
{
	GENERATED_BODY()

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// For connection to tank
	class ATank* Tank;

	UPROPERTY(EditAnywhere)
	float FireRange = 750.0f;
	
	UPROPERTY(EditAnywhere)
	float FireRate = 2.0f;

	// check tower status who shooting or not shooting
	void CheckFireCondition();

	// check distance condiyion
	bool IsFireRange();
};
