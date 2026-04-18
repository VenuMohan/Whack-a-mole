// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "ScoreWidget.generated.h"

class UTextBlock;
/**
 * 
 */
UCLASS()
class IMMERSIVEASSIGNMENT_API UScoreWidget : public UUserWidget
{
	GENERATED_BODY()
	
public:

	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;

	void SetScore(int16 NewScore);

private:

	UPROPERTY(meta = (BindWidget))
	UTextBlock* ScoreText;
};
