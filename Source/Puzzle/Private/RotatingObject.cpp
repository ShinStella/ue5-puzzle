// Fill out your copyright notice in the Description page of Project Settings.


#include "RotatingObject.h"

ARotatingObject::ARotatingObject()
{
	RotateChange = FRotator(10.0f);
}

void ARotatingObject::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	SetObjectRotation(DeltaTime);
}

void ARotatingObject::SetObjectRotation(float DeltaTime)
{
	AddActorLocalRotation(RotateChange * DeltaTime);
}
