// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BasePawn.h"

#include "InputActionValue.h"
#include "Tank.generated.h"

/**
 * 
 */
UCLASS()
class BATTLEBLASTER_API ATank : public ABasePawn
{
	GENERATED_BODY()

public:
	// Sets default values for this pawn's properties
	ATank();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	// Register IMC
	UPROPERTY(EditAnywhere, Category="Input")
	class UInputMappingContext* DefaultMappingContext;

	// Input Actions
	UPROPERTY(EditAnywhere, Category = "Input")
	class UInputAction* MoveAction;

	UPROPERTY(EditAnywhere, Category = "Input")
	class UInputAction* RotateAction;

	UPROPERTY(EditAnywhere, Category = "Input")
	class UInputAction* FireAction;

	// Function to bind input
	void MoveInput(const FInputActionValue& Value);
	void RotateInput(const FInputActionValue& Value);


	// Speed of player(tank) move
	UPROPERTY(EditAnywhere)
	float Speed = 300.f;

	// Speed of player(tank) Rotate
	UPROPERTY(EditAnywhere)
	float RSpeed = 150.0f;


	UPROPERTY(EditAnywhere)
	class UCameraComponent* CameraComp;

	UPROPERTY(EditAnywhere)
	class USpringArmComponent* SpringArmComp;


	
};
