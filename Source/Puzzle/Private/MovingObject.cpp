// Fill out your copyright notice in the Description page of Project Settings.


#include "MovingObject.h"

AMovingObject::AMovingObject()
{
	MoveSpeed = FVector(10.0f);
	MaxRange = FVector(100.0f);
	IsForward = true;
}

void AMovingObject::BeginPlay()
{
	Super::BeginPlay();

	StartLocation = GetActorLocation();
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
