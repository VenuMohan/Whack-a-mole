// Fill out your copyright notice in the Description page of Project Settings.


#include "IWPlayerController.h"
#include "Kismet/GameplayStatics.h"
#include "ForceSlider.h"
#include "ScoreWidget.h"
#include "Blueprint/UserWidget.h"
#include "PlayerPawn.h"

AIWPlayerController::AIWPlayerController()
{
	PrimaryActorTick.bCanEverTick = true;

	CurrentState = EMoleGameStateMachine::SET_ARROWDIR;
}

void AIWPlayerController::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (CurrentState == EMoleGameStateMachine::SET_ARROWDIR)
	{
		SetArrowDirection();
	}
	
}

void AIWPlayerController::BeginPlay()
{
	Super::BeginPlay();

	//bShowMouseCursor = true;
	bEnableClickEvents = true;
	bEnableMouseOverEvents = true;

	// add widget to viewport
	if (CursorWidgetClass)
	{
		CursorWidget = CreateWidget<UUserWidget>(this, CursorWidgetClass);
		if (CursorWidget)
		{
			CursorWidget->AddToViewport();
		}
	}

	// add slider to viewport
	if (SliderWidgetClass)
	{
		ForceSliderWidget = CreateWidget<UForceSlider>(this, SliderWidgetClass);
		if (ForceSliderWidget)
		{
			ForceSliderWidget->AddToViewport(1);
		}

		ForceSliderWidget->StopSlider();
	}

	// add score widget
	if (ScoreWidgetClass)
	{
		ScoreWidget = CreateWidget<UScoreWidget>(this, ScoreWidgetClass);

		if (ScoreWidget)
		{
			ScoreWidget->AddToViewport();
			ScoreWidget->SetScore(0);
		}
	}

	EventHandler::ChangeState.RemoveAll(this);
	EventHandler::ChangeState.AddUObject(this, &ThisClass::ChangeEnumState);
}

void AIWPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();

	InputComponent->BindAction("Left Click", IE_Pressed, this, &AIWPlayerController::HandleClick);
	//InputComponent->BindAction("Left Click", IE_Released, this, &AIWPlayerController::HandleRelease);
}

void AIWPlayerController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);

}

void AIWPlayerController::HandleClick()
{
	if (CurrentState == EMoleGameStateMachine::SET_ARROWDIR)
	{

		GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Blue, TEXT("ARROW DIR"));
		EventHandler::SetSwipeDirection.Broadcast(ArrowDir);
		ForceSliderWidget->StartSlider();
	}

	else if (CurrentState == EMoleGameStateMachine::SET_FORCE)
	{
		GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Blue, TEXT("FORCE VAL"));
		float ForcePercent = ForceSliderWidget->GetCurrentSliderValue();
		ForceSliderWidget->StopSlider();
		EventHandler::SetForcePercent.Broadcast(ForcePercent);
	}
}

void AIWPlayerController::HandleRelease()
{

}

void AIWPlayerController::ChangeEnumState(EMoleGameStateMachine State)
{
	

	UE_LOG(LogTemp, Warning, TEXT("Controller received state change: %d"), (int)State);
	CurrentState = State;
}

void AIWPlayerController::SetArrowDirection()
{
	// deproject and trace
	FVector WorldLoc;
	FVector WorldDir;

	bool bTraceToActor = DeprojectMousePositionToWorld(WorldLoc, WorldDir);
	if (!bTraceToActor) { return; }

	// world pos becomes start and end is start + dir
	FVector TraceStart = WorldLoc;
	ArrowDir = TraceStart + (WorldDir * TraceLength);

	if (!CursorWidget) return;

	// set widget to mouse position
	float MouseX, MouseY;
	if (GetMousePosition(MouseX, MouseY))
	{
		FVector2D NewPos(MouseX, MouseY);
		CursorWidget->SetPositionInViewport(NewPos - MousePosOffset, true);
	}
}
