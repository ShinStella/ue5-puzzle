// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "StaticObject.h"
#include "RotatingObject.generated.h"

/**
 * 
 */
UCLASS()
class PUZZLE_API ARotatingObject : public AStaticObject
{
	GENERATED_BODY()
	
public:
	ARotatingObject();

protected:
	virtual void Tick(float DeltaTime) override;

public:
	UFUNCTION(BlueprintCallable, Category = "Object")
	void SetObjectRotation(float DeltaTime);

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Object|Rotate")
	FRotator RotateChange;
};
