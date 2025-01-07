// Copyright Epic Games, Inc. All Rights Reserved.

#include "D_M_JWheelFront.h"
#include "UObject/ConstructorHelpers.h"

UD_M_JWheelFront::UD_M_JWheelFront()
{
	AxleType = EAxleType::Front;
	bAffectedBySteering = true;
	MaxSteerAngle = 40.f;
}