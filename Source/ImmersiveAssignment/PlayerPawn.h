// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "PlayerPawn.generated.h"


UCLASS()
class IMMERSIVEASSIGNMENT_API APlayerPawn : public APawn
{
	GENERATED_BODY()

public:
	// Sets default values for this pawn's properties
	APlayerPawn();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	UPROPERTY(EditDefaultsOnly, Category = "State Machine")
	TObjectPtr<class UMoleStateMachineComponent> MoleStateMachine;

private:
	
	UPROPERTY(EditDefaultsOnly, Category = "Root")
	TObjectPtr<USceneComponent> Root;

	UPROPERTY(EditDefaultsOnly, Category = "Launch Point")
	TObjectPtr<USceneComponent> LaunchPoint;

	UPROPERTY(EditAnywhere)
	TObjectPtr<UStaticMeshComponent> ArrowMesh;

	UPROPERTY(EditDefaultsOnly, Category = "Spring Arm")
	TObjectPtr<class USpringArmComponent> SpringArm;

	UPROPERTY(EditDefaultsOnly, Category = "Follow Cam")
	TObjectPtr<class UCameraComponent> FollowCam;


	TObjectPtr<class AIWPlayerController> IW_PlayerCon;

	TObjectPtr<class APoolManager> PoolManager;

	UFUNCTION()
	void DrawTrajectory(float MappedVal);

	UPROPERTY(EditDefaultsOnly, Category = "ProjectileForce")
	float MaxProjectileForce;

	UPROPERTY()
	int16 Score;

	UFUNCTION()
	void UpdateScore(int16 NewScore);

	void SetArrowMeshDirection(FVector Dir);

	UFUNCTION()
	void SetProjectileDir(FVector Dir);

	UFUNCTION()
	void SetProjectileSpeed(float Speed);

	FVector ProjectileDir;
	float ProjectileForce;

	TArray<AActor*> ActorToIgnore;

	TObjectPtr<class UIWGameInstance> GI;



};
