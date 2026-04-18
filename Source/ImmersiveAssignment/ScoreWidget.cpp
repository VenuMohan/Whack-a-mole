// Fill out your copyright notice in the Description page of Project Settings.


#include "ScoreWidget.h"
#include "Components/TextBlock.h"
#include "EventHandler.h"

void UScoreWidget::NativeConstruct()
{
	Super::NativeConstruct();
	EventHandler::UpdateScoreValue.AddUObject(this, &UScoreWidget::SetScore);
}

void UScoreWidget::NativeDestruct()
{
	Super::NativeDestruct();
	EventHandler::UpdateScoreValue.RemoveAll(this);
}


void UScoreWidget::SetScore(int16 NewScore)
{
	if (ScoreText)
	{
		FString ScoreString = FString::Printf(TEXT("%d"), NewScore);
		ScoreText->SetText(FText::FromString(ScoreString));
	}
}
