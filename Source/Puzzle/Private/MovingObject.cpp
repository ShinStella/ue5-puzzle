// Fill out your copyright notice in the Description page of Project Settings.


#include "MovingObject.h"
#include "SpawnArea.h"
#include "Kismet/GameplayStatics.h"

AMovingObject::AMovingObject()
{
	MinMoveSpeed = 10.0f;
	MaxMoveSpeed = 100.0f;
	MinMaxRange = 50.0f;
	MaxMaxRange = 200.0f;
	MinLifeTime = 5.0f;
	MaxLifeTime = 50.0f;

	MoveSpeed = FVector(FMath::FRandRange(MinMoveSpeed, MaxMoveSpeed));
	MaxRange = FVector(FMath::FRandRange(MinMaxRange, MaxMaxRange));
	LifeTime = FMath::FRandRange(MinLifeTime, MaxLifeTime);

	IsForward = true;
}

void AMovingObject::BeginPlay()
{
	Super::BeginPlay();

	StartLocation = GetActorLocation();
	SetDestroyTimer();
}

void AMovingObject::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	SetObjectLocation(DeltaTime);
}

void AMovingObject::SetObjectLocation(float DeltaTime)
{
	FVector CurrentLocation = GetActorLocation();

	if (IsForward)
	{
		CurrentLocation += MoveSpeed * DeltaTime;
	}
	else
	{
		CurrentLocation -= MoveSpeed * DeltaTime;
	}

	SetActorLocation(CurrentLocation);
	CheckEndPoint(CurrentLocation);
}

void AMovingObject::CheckEndPoint(FVector CurrentLocation)
{
	if (IsForward && CheckOutOfRange(StartLocation + MaxRange, CurrentLocation))
	{
		IsForward = false;
	}
	else if (!IsForward && CheckOutOfRange(StartLocation, CurrentLocation))
	{
		IsForward = true;
	}
}

bool AMovingObject::CheckOutOfRange(FVector StandardLocation, FVector CurrentLocation)
{
	if (IsForward &&
		(StandardLocation.X <= CurrentLocation.X || StandardLocation.Y <= CurrentLocation.Y || StandardLocation.Z <= CurrentLocation.Z))
	{
		return true;
	}
	else if (!IsForward &&
		(CurrentLocation.X <= StandardLocation.X || CurrentLocation.Y <= StandardLocation.Y || CurrentLocation.Z <= StandardLocation.Z))
	{
		return true;
	}

	return false;
}

void AMovingObject::SetDestroyTimer()
{
	GetWorldTimerManager().SetTimer(DestroyTimer, this, &AMovingObject::OnTimerExpired, LifeTime, false);
}

void AMovingObject::OnTimerExpired()
{
	TArray<AActor*> Actors{};
	UGameplayStatics::GetAllActorsWithTag(GetWorld(), FName(TEXT("SpawnArea")), Actors);

	if (!Actors.IsEmpty())
	{
		Cast<ASpawnArea>(Actors[0])->SpawnMovingObject();
	}

	Destroy();
}
