// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Components/BoxComponent.h"
#include "SpawnArea.generated.h"

class AMovingObject;

UCLASS()
class PUZZLE_API ASpawnArea : public AActor
{
	GENERATED_BODY()
	
public:	
	ASpawnArea();

protected:
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;

public:
	UFUNCTION(BlueprintCallable, Category = "Area")
	void SpawnMovingObject();

	UFUNCTION(BlueprintCallable, Category = "Area")
	const FVector& GetObjectSpawnLocation();

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Area|Comp")
	UBoxComponent* BoxComp;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Area|Comp")
	FVector BoxExtent;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Area|Object")
	TSubclassOf<AMovingObject> MovingObjectClass;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Area|Object")
	int32 SpawnObjectCount;
};
