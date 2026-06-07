// Fill out your copyright notice in the Description page of Project Settings.


#include "HealthComponentORG.h"

// Sets default values for this component's properties
UHealthComponentORG::UHealthComponentORG()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}


// Called when the game starts
void UHealthComponentORG::BeginPlay()
{
	Super::BeginPlay();

	Health = MaxHealth;

	GetOwner()->OnTakeAnyDamage.AddDynamic(this, &UHealthComponentORG::OnDamageTaken);
	
}


// Called every frame
void UHealthComponentORG::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}

void UHealthComponentORG::OnDamageTaken(AActor* DamagedActor, float Damage, const UDamageType* DamageType, AController* InstigatedBy, AActor* DamageCauser)
{
	if (Damage > 0.0f) {
		Health -= Damage;
		if (Health <= 0) {
			GetOwner()->Destroy();
		 }
	}
}

