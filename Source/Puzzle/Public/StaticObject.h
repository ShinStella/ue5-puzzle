// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "StaticObject.generated.h"

UCLASS()
class PUZZLE_API AStaticObject : public AActor
{
	GENERATED_BODY()
	
public:	
	AStaticObject();

protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Object")
	USceneComponent* SceneComp;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Object")
	UStaticMeshComponent* StaticMeshComp;
};
