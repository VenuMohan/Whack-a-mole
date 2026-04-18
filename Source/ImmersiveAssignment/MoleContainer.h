// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "MoleContainer.generated.h"

class AMoleActor;

UCLASS()
class IMMERSIVEASSIGNMENT_API AMoleContainer : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AMoleContainer();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	UPROPERTY(EditDefaultsOnly)
	TObjectPtr<UStaticMeshComponent> MoleContainerMesh;

	UPROPERTY(EditDefaultsOnly)
	FName TagName;

	UPROPERTY(EditDefaultsOnly, Category = "Mole Actor Class")
	TSubclassOf<AMoleActor> MoleActorClass;



public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	/*UFUNCTION()
	void ToggleMoleActors();*/



private:
	UPROPERTY()
	TArray<TObjectPtr<USceneComponent>> MoleMeshArray;

	UPROPERTY()
	TArray<TObjectPtr<AMoleActor>> MoleActorArray;

	UPROPERTY(EditDefaultsOnly)
	TArray<TSubclassOf<AMoleActor>> MoleTypes;

	UPROPERTY(EditAnywhere)
	int16 MoleCount = 6;

};
