// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "BallActor.generated.h"

UCLASS()
class IMMERSIVEASSIGNMENT_API ABallActor : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ABallActor();

	UFUNCTION()
	void Launch(const FVector& Dir, float Speed);

	UFUNCTION()
	void ResetProjectile();

	UFUNCTION()
	void OnHit(UPrimitiveComponent* HitComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit);

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	UPROPERTY(EditDefaultsOnly)
	TObjectPtr<UStaticMeshComponent> BallMesh;

	UPROPERTY(EditDefaultsOnly)
	TObjectPtr<class USphereComponent> SphereCollider;

	UPROPERTY(EditDefaultsOnly)
	TObjectPtr<class UProjectileMovementComponent> ProjectileMovementComponent;

	UPROPERTY(EditAnywhere)
	int ScoreValue = 5;

	UPROPERTY(EditAnywhere)
	int MultiplierValue = 1;

	TObjectPtr<class UIWGameInstance> GI;


public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

};
