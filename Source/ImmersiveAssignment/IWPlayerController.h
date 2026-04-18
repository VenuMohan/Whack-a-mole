// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "EventHandler.h"
#include "IWPlayerController.generated.h"

/**
 * 
 */

class UForceSlider;
class UScoreWidget;

UCLASS()
class IMMERSIVEASSIGNMENT_API AIWPlayerController : public APlayerController
{
	GENERATED_BODY()
	
public:
	AIWPlayerController();

	virtual void Tick(float DeltaTime) override;

	FVector GetArrowDirection() { return ArrowDir; }

protected:

	virtual void BeginPlay() override;

	virtual void SetupInputComponent() override;

	virtual void OnPossess(APawn* aPawn) override;

	UPROPERTY(EditDefaultsOnly, Category = "Aim Widget")
	TSubclassOf<UUserWidget> CursorWidgetClass;

	UPROPERTY(EditDefaultsOnly, Category = "Slider Widget")
	TSubclassOf<UUserWidget> SliderWidgetClass;

	UPROPERTY(EditDefaultsOnly, Category = "Score Widget")
	TSubclassOf<UUserWidget> ScoreWidgetClass;

	UFUNCTION()
	void HandleClick();

	UFUNCTION()
	void HandleRelease();

	UFUNCTION()

	void ChangeEnumState(EMoleGameStateMachine State);

	UFUNCTION()
	void SetArrowDirection();

private:
	UPROPERTY()
	FVector ArrowDir;

	TObjectPtr<UUserWidget> CursorWidget;
	TObjectPtr<UForceSlider> ForceSliderWidget;
	TObjectPtr<UScoreWidget> ScoreWidget;

	UPROPERTY(EditDefaultsOnly, Category = "TraceLength")
	float TraceLength = 500.f;

	UPROPERTY(EditDefaultsOnly, Category = "Aim Offset")
	FVector2D MousePosOffset;

	UPROPERTY(VisibleAnywhere)
	EMoleGameStateMachine CurrentState = EMoleGameStateMachine::SET_ARROWDIR;

};
