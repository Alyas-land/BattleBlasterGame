// Fill out your copyright notice in the Description page of Project Settings.


#include "Tower.h"
#include "Tank.h"

void ATower::BeginPlay()
{
	Super::BeginPlay();

	FTimerHandle FireTimerHandle;
	GetWorldTimerManager().SetTimer(FireTimerHandle, this, &ATower::CheckFireCondition, FireRate, true);
}

void ATower::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	
	if (IsFireRange()) {
		RotateTurret(Tank->GetActorLocation());
	}
}

void ATower::CheckFireCondition()
{
	if (Tank && IsFireRange()) {
		Fire();
	}
}

bool ATower::IsFireRange()
{
	if (Tank) {
		float distance = FVector::Dist(Tank->GetActorLocation(), GetActorLocation());
		if (distance < FireRange) {
			return true;
		}
	}
	return false;
}


