// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "EnumTypes.h"

/**
 * 
 */

// delegates
DECLARE_MULTICAST_DELEGATE_OneParam(FSetSwipeDirection, FVector)
DECLARE_MULTICAST_DELEGATE_OneParam(FChangeState, EMoleGameStateMachine)
DECLARE_MULTICAST_DELEGATE_OneParam(FSetForcePercent, float);
DECLARE_MULTICAST_DELEGATE_OneParam(FSetScoreValue, int16);
DECLARE_MULTICAST_DELEGATE_OneParam(FUpdateScoreValue, int16);

class IMMERSIVEASSIGNMENT_API EventHandler
{

public:

	// events
	static FSetSwipeDirection SetSwipeDirection;
	static FChangeState ChangeState;
	static FSetForcePercent SetForcePercent;
	static FSetScoreValue SetScoreValue;
	static FUpdateScoreValue UpdateScoreValue;

	EventHandler();
	~EventHandler();
};
