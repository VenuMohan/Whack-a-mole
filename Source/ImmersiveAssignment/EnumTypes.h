#pragma once

#include "CoreMinimal.h"
#include "EnumTypes.generated.h"

UENUM(BlueprintType)
enum class EMoleGameStateMachine : uint8
{
	SET_ARROWDIR,
	SET_FORCE,
	LAUNCH_PROJECTILE,
	SET_SCORE
};

UENUM(BlueprintType)
enum class EMoleType : uint8 
{
	REG, 
	ADVANCED
};

