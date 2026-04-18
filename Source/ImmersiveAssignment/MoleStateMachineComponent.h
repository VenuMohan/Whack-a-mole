// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "EnumTypes.h"
#include "MoleStateMachineComponent.generated.h"


UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class IMMERSIVEASSIGNMENT_API UMoleStateMachineComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UMoleStateMachineComponent();

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	EMoleGameStateMachine GetCurrentState() { return MoleCurrentState; }

	UFUNCTION()
	void SetNextState();

private:

	UPROPERTY()
	EMoleGameStateMachine MoleCurrentState = EMoleGameStateMachine::SET_ARROWDIR;

	UPROPERTY()
	EMoleGameStateMachine PreviousState;
		
};
