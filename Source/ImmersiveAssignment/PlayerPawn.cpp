// Fill out your copyright notice in the Description page of Project Settings.


#include "PlayerPawn.h"
#include "GameFramework/SpringArmComponent.h"
#include "EventHandler.h"
#include "Camera/CameraComponent.h"
#include "Kismet/GameplayStatics.h"
#include "IWPlayerController.h"
#include "MoleStateMachineComponent.h"
#include "IWGameModeBase.h"
#include "IWGameInstance.h"
#include "BallActor.h"
#include "PoolManager.h"
#include "DrawDebugHelpers.h"

// Sets default values
APlayerPawn::APlayerPawn()
{
 	// Set this pawn to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	Root = CreateDefaultSubobject<USceneComponent>(TEXT("Player Root"));
	SetRootComponent(Root);

	LaunchPoint = CreateDefaultSubobject<USceneComponent>(TEXT("Launch Point"));
	LaunchPoint->AttachToComponent(Root, FAttachmentTransformRules::KeepRelativeTransform, NAME_None);

	SpringArm = CreateDefaultSubobject<USpringArmComponent>(TEXT("Spring Arm"));
	SpringArm->AttachToComponent(Root, FAttachmentTransformRules::KeepRelativeTransform, NAME_None);

	ArrowMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Arrow Mesh"));
	ArrowMesh->AttachToComponent(Root, FAttachmentTransformRules::KeepRelativeTransform, NAME_None);

	FollowCam = CreateDefaultSubobject<UCameraComponent>(TEXT("Follow Camera"));
	FollowCam->AttachToComponent(SpringArm, FAttachmentTransformRules::KeepRelativeTransform, NAME_None);

	// mole SM
	MoleStateMachine = CreateDefaultSubobject<UMoleStateMachineComponent>(TEXT("Mole State Machine"));
}

// Called when the game starts or when spawned
void APlayerPawn::BeginPlay()
{
	Super::BeginPlay();

	UE_LOG(LogTemp, Warning, TEXT("GAME STARTED"));

	if (GEngine)
	{
		GEngine->bEnableOnScreenDebugMessages = true;
		GEngine->AddOnScreenDebugMessage(-1, 10.f, FColor::Green, TEXT("Game Started"));
		UE_LOG(LogTemp, Warning, TEXT("Debug message"));
	}

	// get player Con
	APlayerController* PlayerCon = UGameplayStatics::GetPlayerController(GetWorld(), 0);
	IW_PlayerCon = Cast<AIWPlayerController>(PlayerCon);

	// get pool manager
	AIWGameModeBase* GM = Cast<AIWGameModeBase>(UGameplayStatics::GetGameMode(GetWorld()));
	if (GM)
	{
		PoolManager = GM->GetPoolManager();
	}

	// bind events
	EventHandler::SetSwipeDirection.AddUObject(this, &ThisClass::SetProjectileDir);
	EventHandler::SetForcePercent.AddUObject(this, &ThisClass::SetProjectileSpeed);
	EventHandler::SetScoreValue.AddUObject(this, &ThisClass::UpdateScore);

	ActorToIgnore.Add(this);

	// get game instance
	GI = Cast<UIWGameInstance>(GetWorld()->GetGameInstance());
}

// Called every frame
void APlayerPawn::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (!IW_PlayerCon) { return; }

	if (MoleStateMachine->GetCurrentState() == EMoleGameStateMachine::SET_ARROWDIR)
	{
		SetArrowMeshDirection(IW_PlayerCon->GetArrowDirection());
		//DrawTrajectory();
	}
}

// Called to bind functionality to input
void APlayerPawn::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

}

void APlayerPawn::DrawTrajectory(float MappedVal)
{
	if (!PoolManager) return;

	FVector StartPos = LaunchPoint->GetComponentLocation();
	FVector LaunchDir = ProjectileDir.GetSafeNormal();

	float Speed = FMath::Clamp(MappedVal * MaxProjectileForce, 0.f, 1000.f);

	FPredictProjectilePathParams Params;
	Params.StartLocation = StartPos;
	Params.LaunchVelocity = LaunchDir * Speed;
	Params.ProjectileRadius = 1.f;
	Params.MaxSimTime = 1.f;
	Params.bTraceWithCollision = false;
	Params.SimFrequency = 15.f;
	Params.DrawDebugType = EDrawDebugTrace::None;
	//Params.TraceChannel = ECC_Visibility;
	Params.ActorsToIgnore = ActorToIgnore;

	FPredictProjectilePathResult Result;
	UGameplayStatics::PredictProjectilePath(this, Params, Result);

	for (const FPredictProjectilePathPointData& Point : Result.PathData)
	{
		DrawDebugSphere(GetWorld(), Point.Location, 6.f, 8, FColor::Green, false, 1.0f, 0, 1.f);
	}
}

void APlayerPawn::UpdateScore(int16 NewScore)
{
	Score += NewScore;

	// broadcast updated score
	EventHandler::UpdateScoreValue.Broadcast(Score);
}

void APlayerPawn::SetArrowMeshDirection(FVector Dir)
{
	FRotator Rot = Dir.GetSafeNormal().Rotation();
	ArrowMesh->SetWorldRotation(Rot);
}

void APlayerPawn::SetProjectileDir(FVector Dir)
{
	if (MoleStateMachine->GetCurrentState() == EMoleGameStateMachine::SET_ARROWDIR)
	{
		UE_LOG(LogTemp, Warning, TEXT("Projectile Dir"));
		FRotator Rot = Dir.GetSafeNormal().Rotation();
		ArrowMesh->SetWorldRotation(Rot);

		// change state
		MoleStateMachine->SetNextState();

		// set projectile dir 
		ProjectileDir = Dir;

	}
}

void APlayerPawn::SetProjectileSpeed(float Speed)
{
	GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Red, TEXT("Set Force State"));
	if (MoleStateMachine->GetCurrentState() == EMoleGameStateMachine::SET_FORCE)
	{
		GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Yellow, TEXT("Set Force"));
		if (!PoolManager) 
		{
			AIWGameModeBase* GM = Cast<AIWGameModeBase>(UGameplayStatics::GetGameMode(GetWorld()));
			if (GM)
			{
				PoolManager = GM->GetPoolManager();
			}
		}
		if (!PoolManager) { return; }

		// get Ball
		ABallActor* Ball = PoolManager->GetBallActor();
		if (!Ball) 
		{
			GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Yellow, TEXT("Ball actor not found"));
			return; 
		}

		UE_LOG(LogTemp, Warning, TEXT("Proj Speed"));
		// set ball pos and rot
		Ball->SetActorLocation(LaunchPoint->GetComponentLocation());
		Ball->SetActorHiddenInGame(false);

		// clamp speed value
		float MappedSpeedValue = FMath::GetMappedRangeValueClamped(FVector2D(0.f, 1.f), FVector2D(0.2f, 1.2f), Speed);
		float SpeedValue = MappedSpeedValue * GI->GameSettings.MaxProjectileForce;

		//DrawDebugLine(GetWorld(), LaunchPoint->GetComponentLocation(), LaunchPoint->GetComponentLocation() + ProjectileDir * 10, FColor::Blue, false, 2.0f);

		// launch ball
		FVector BallDir = (ProjectileDir - LaunchPoint->GetComponentLocation()).GetSafeNormal();
		Ball->Launch(BallDir, SpeedValue);

		// change state
		MoleStateMachine->SetNextState();


		// draw traj
		//FlushPersistentDebugLines(GetWorld());
		//DrawTrajectory(MappedSpeedValue);
   
		GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Black, TEXT("LAUNCH"));

		// set projectile speed
		ProjectileForce = MappedSpeedValue;
	}
}

