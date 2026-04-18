// Fill out your copyright notice in the Description page of Project Settings.


#include "MoleStateMachineComponent.h"
#include "EventHandler.h"

// Sets default values for this component's properties
UMoleStateMachineComponent::UMoleStateMachineComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = false;

	
}


// Called when the game starts
void UMoleStateMachineComponent::BeginPlay()
{
	Super::BeginPlay();

	
	
}


// Called every frame
void UMoleStateMachineComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	
}

void UMoleStateMachineComponent::SetNextState()
{
	PreviousState = MoleCurrentState;

    switch(MoleCurrentState)
    {
        case EMoleGameStateMachine::SET_ARROWDIR:
			UE_LOG(LogTemp, Warning, TEXT("Proj Dir"));
            MoleCurrentState = EMoleGameStateMachine::SET_FORCE;
            break;

        case EMoleGameStateMachine::SET_FORCE:

			UE_LOG(LogTemp, Warning, TEXT("Proj Speed"));
            MoleCurrentState = EMoleGameStateMachine::SET_ARROWDIR;
            break;

    }

    EventHandler::ChangeState.Broadcast(MoleCurrentState);
}

