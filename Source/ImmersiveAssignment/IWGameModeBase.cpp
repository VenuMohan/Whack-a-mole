// Fill out your copyright notice in the Description page of Project Settings.


#include "IWGameModeBase.h"
#include "PoolManager.h"
#include "MoleContainer.h"
#include "TargetActor.h"
#include "Kismet/GameplayStatics.h"

void AIWGameModeBase::BeginPlay()
{
	Super::BeginPlay();

	// spawn pool manager 
	if (PoolManagerClass)
	{
		PoolManagerInstance = GetWorld()->SpawnActor<APoolManager>(PoolManagerClass, FVector::ZeroVector, FRotator::ZeroRotator);
	}

	TargetActor = UGameplayStatics::GetActorOfClass(GetWorld(), ATargetActor::StaticClass());

	// spawn mole container
	if (MoleContainerClass)
	{
		MoleContainerInstance = GetWorld()->SpawnActor<AMoleContainer>(MoleContainerClass, TargetActor->GetActorLocation(), FRotator::ZeroRotator);
	}

}
