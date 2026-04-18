// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "PoolManager.generated.h"

class ABallActor;

UCLASS()
class IMMERSIVEASSIGNMENT_API APoolManager : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	APoolManager();

	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<ABallActor> BallActorClass;

	UPROPERTY(EditAnywhere, Category = "Pool")
	int16 PoolSize;

	UFUNCTION()
	ABallActor* GetBallActor();


protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

private:

	TArray<TObjectPtr<ABallActor>> BallActorPool;

};
