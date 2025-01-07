// Copyright Epic Games, Inc. All Rights Reserved.

#include "D_M_JWheelRear.h"
#include "UObject/ConstructorHelpers.h"

UD_M_JWheelRear::UD_M_JWheelRear()
{
	AxleType = EAxleType::Rear;
	bAffectedByHandbrake = true;
	bAffectedByEngine = true;
}