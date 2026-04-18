// Fill out your copyright notice in the Description page of Project Settings.


#include "PoolManager.h"
#include "BallActor.h"

// Sets default values
APoolManager::APoolManager()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

ABallActor* APoolManager::GetBallActor()
{
	// get actor from pool
	for (auto Ball : BallActorPool)
	{
		// return if hidden
		if (Ball->IsHidden())
		{
			return Ball;
		}

	}
	return nullptr;
}

// Called when the game starts or when spawned
void APoolManager::BeginPlay()
{
	Super::BeginPlay();

	// init pool
	// spawn ball actors and hide 
	for (int16 i = 0; i < PoolSize; i++)
	{
		TObjectPtr<ABallActor> Ball = GetWorld()->SpawnActor<ABallActor>(BallActorClass);
		Ball->ResetProjectile();
		BallActorPool.Add(Ball);
	}	
}

// Called every frame
void APoolManager::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

