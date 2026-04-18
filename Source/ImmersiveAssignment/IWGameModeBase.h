// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "IWGameModeBase.generated.h"

class APoolManager;
class AMoleContainer;

/**
 * 
 */
UCLASS()
class IMMERSIVEASSIGNMENT_API AIWGameModeBase : public AGameModeBase
{
	GENERATED_BODY()

protected:
	virtual void BeginPlay() override;

	UPROPERTY(EditDefaultsOnly, Category = "Pool Manager")
	TSubclassOf<APoolManager> PoolManagerClass;

	UPROPERTY(EditDefaultsOnly, Category = "Mole Container")
	TSubclassOf<AMoleContainer> MoleContainerClass;

private:

	UPROPERTY()
	TObjectPtr<APoolManager> PoolManagerInstance;

	UPROPERTY()
	TObjectPtr<AMoleContainer> MoleContainerInstance;

	UPROPERTY()
	TObjectPtr<AActor> TargetActor;

public:

	APoolManager* GetPoolManager()const { return PoolManagerInstance; }

	
};
