// Fill out your copyright notice in the Description page of Project Settings.


#include "BasePawn.h"
#include "Components/CapsuleComponent.h"


// Sets default values
ABasePawn::ABasePawn()
{
 	// Set this pawn to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	CapsuleComp = CreateDefaultSubobject<UCapsuleComponent>(TEXT("RootComp"));
	SetRootComponent(CapsuleComp);

	BaseMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("BaseMesh"));
	BaseMesh->SetupAttachment(RootComponent);
	
	TurretMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("TurretMesh"));
	TurretMesh->SetupAttachment(BaseMesh);

	ProjectileSpawnPoint = CreateDefaultSubobject<USceneComponent>(TEXT("ProjectileSpawnPoint"));
	ProjectileSpawnPoint->SetupAttachment(TurretMesh);

}

// Called when the game starts or when spawned
void ABasePawn::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void ABasePawn::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

// Called to bind functionality to input
void ABasePawn::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

}

void ABasePawn::RotateTurret(const FVector LookAtTarget)
{
	FVector VectorToTarget = LookAtTarget - TurretMesh->GetComponentLocation();
	FRotator LookAtRotator = FRotator(0.0f, VectorToTarget.Rotation().Yaw, 0.0f);
	
	FRotator LookAtRotatorInterpConstant = FMath::RInterpConstantTo(TurretMesh->GetComponentRotation(), LookAtRotator, GetWorld()->GetDeltaSeconds(), 350.0f);
	TurretMesh->SetWorldRotation(LookAtRotatorInterpConstant);
}

void ABasePawn::Fire()
{
	UE_LOG(LogTemp, Error, TEXT("Fire"));
	FVector ProjectileLocation = ProjectileSpawnPoint->GetComponentLocation();
	FRotator ProjectileRotator = ProjectileSpawnPoint->GetComponentRotation();

	//DrawDebugSphere(GetWorld(), ProjectileLocation, 8, 16, FColor::Green, false, 3.0f);
	AProjectile* Projectile = GetWorld()->SpawnActor<AProjectile>(ProjectileClass, ProjectileLocation, ProjectileRotator);
	if (Projectile) {
		Projectile->SetOwner(this);
		AActor* ProjectileOwner = Projectile->GetOwner();
		if (ProjectileOwner) {
			UE_LOG(LogTemp, Warning, TEXT("Projectile for: %s actor"), *ProjectileOwner->GetActorNameOrLabel());
		}
	}

}

