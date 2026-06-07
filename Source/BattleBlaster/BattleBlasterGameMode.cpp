// Fill out your copyright notice in the Description page of Project Settings.


#include "BattleBlasterGameMode.h"
#include "Tank.h"
#include "Tower.h"
#include "Kismet/GameplayStatics.h"

void ABattleBlasterGameMode::BeginPlay()
{
	Super::BeginPlay();
	
	// Get all actor of Tower class
	TArray<AActor*> Towers;
	UGameplayStatics::GetAllActorsOfClass(GetWorld(), ATower::StaticClass(), Towers);
	TowerCount = Towers.Num();

	// Initialize  Tank variable
	APawn* PlayerPawn = UGameplayStatics::GetPlayerPawn(GetWorld(), 0);
	if (PlayerPawn) {
		Tank = Cast<ATank>(PlayerPawn);
		if (!Tank) {
			UE_LOG(LogTemp, Error, TEXT("We can't casted Tank Actor!!"));
		}

		
	}

	for (int i=0; i<TowerCount; i++) {
		AActor* TowerActor = Towers[i];
		if (TowerActor) {
			ATower* Tower = Cast<ATower>(TowerActor);
			if (Tower && Tank) {
				Tower->Tank = Tank;
				UE_LOG(LogTemp, Warning, TEXT("yesssss"));

			}
			else
				UE_LOG(LogTemp, Error, TEXT("noooooo"));

		}
		
	}


}
