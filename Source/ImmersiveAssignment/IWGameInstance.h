// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "CoreStructs.h"
#include "IWGameInstance.generated.h"

/**
 * 
 */
UCLASS()
class IMMERSIVEASSIGNMENT_API UIWGameInstance : public UGameInstance
{
	GENERATED_BODY()
	
public:

	UPROPERTY(BlueprintReadOnly)
	FIWGameSettings GameSettings;

	virtual void Init() override;

	void LoadGameSettings();

};
