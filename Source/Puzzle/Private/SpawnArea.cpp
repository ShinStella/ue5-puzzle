// Fill out your copyright notice in the Description page of Project Settings.


#include "SpawnArea.h"
#include "MovingObject.h"

ASpawnArea::ASpawnArea()
{
	PrimaryActorTick.bCanEverTick = true;

	BoxComp = CreateDefaultSubobject<UBoxComponent>(TEXT("Spawn Box"));
	SetRootComponent(BoxComp);

	BoxExtent = FVector(300.0f);
	BoxComp->SetBoxExtent(BoxExtent);

	SpawnObjectCount = 10;
}

void ASpawnArea::BeginPlay()
{
	Super::BeginPlay();
	
	BoxComp->SetBoxExtent(BoxExtent);

	for (int32 i = 0; i < SpawnObjectCount; i++)
	{
		SpawnMovingObject();
	}
}

void ASpawnArea::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void ASpawnArea::SpawnMovingObject()
{
	FVector SpawnObjectLocation = GetObjectSpawnLocation();
	GetWorld()->SpawnActor<AMovingObject>(MovingObjectClass, SpawnObjectLocation, FRotator::ZeroRotator);
}

const FVector& ASpawnArea::GetObjectSpawnLocation()
{
	static FVector SpawnObjectLocation{};
	FVector Location = GetActorLocation();

	float LocationX = FMath::RandRange(Location.X - BoxExtent.X, Location.X + BoxExtent.X);
	float LocationY = FMath::RandRange(Location.Y - BoxExtent.Y, Location.Y + BoxExtent.Y);
	float LocationZ = FMath::RandRange(Location.Z - BoxExtent.Z, Location.Z + BoxExtent.Z);

	SpawnObjectLocation.X = LocationX;
	SpawnObjectLocation.Y = LocationY;
	SpawnObjectLocation.Z = LocationZ;

	return SpawnObjectLocation;
}

