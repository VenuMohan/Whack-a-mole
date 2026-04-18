// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CoreStructs.generated.h"


USTRUCT(BlueprintType)
struct FIWGameSettings
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float MaxProjectileForce = 1000.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	int BaseScoreValue = 5;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float ForceSliderMoveSpeed = 0.5f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float RegMoleHiddenTime = 2;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float RegMoleVisibleTime = 2;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float AdvMoleHiddenTime = 3;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float AdvMoleVisibleTime = 1;

};
