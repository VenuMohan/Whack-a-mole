// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "EnumTypes.h"
#include "MoleActor.generated.h"

UCLASS()
class IMMERSIVEASSIGNMENT_API AMoleActor : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AMoleActor();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	UPROPERTY(EditDefaultsOnly)
	TObjectPtr<class UBoxComponent> BoxCollider;

	UPROPERTY(EditDefaultsOnly)
	TObjectPtr<UStaticMeshComponent> MoleMesh;


public:	
	// Called every frame
	//virtual void Tick(float DeltaTime) override;

	//UFUNCTION()
	//void AlterVisibility(bool bIsVisible);

	UFUNCTION()
	void KillMoleActor();

	UFUNCTION()
	void ShowMoleActor();

	UFUNCTION()
	void HideMoleActor();

	UPROPERTY()
	bool bIsKilled;

private:
	FTimerHandle ToggleTimerHandle;

	UPROPERTY(EditAnywhere)
	EMoleType MoleType;

	TObjectPtr<class UIWGameInstance> GI;
};

