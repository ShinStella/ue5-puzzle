// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "StaticObject.h"
#include "MovingObject.generated.h"

/**
 *
 */
UCLASS()
class PUZZLE_API AMovingObject : public AStaticObject
{
	GENERATED_BODY()

public:
	AMovingObject();

protected:
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;

public:
	UFUNCTION(BlueprintCallable, Category = "Object")
	void SetObjectLocation(float DeltaTime);

	UFUNCTION(BlueprintCallable, Category = "Object")
	void CheckEndPoint(FVector CurrentLocation);

	UFUNCTION(BlueprintCallable, Category = "Object")
	bool CheckOutOfRange(FVector StandardLocation, FVector CurrentLocation);

	UFUNCTION(BlueprintCallable, Category = "Object")
	void SetDestroyTimer();

	UFUNCTION(BlueprintCallable, Category = "Object")
	void OnTimerExpired();

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Object|Move")
	FVector StartLocation;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Object|Move|Speed")
	FVector MoveSpeed;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Object|Move|Speed")
	float MinMoveSpeed;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Object|Move|Speed")
	float MaxMoveSpeed;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Object|Move|Range")
	FVector MaxRange;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Object|Move|Range")
	float MinMaxRange;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Object|Move|Range")
	float MaxMaxRange;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Object|Move|LifeTime")
	float LifeTime;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Object|Move|LifeTime")
	float MinLifeTime;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Object|Move|LifeTime")
	float MaxLifeTime;

private:
	bool IsForward;
	FTimerHandle DestroyTimer;
};
