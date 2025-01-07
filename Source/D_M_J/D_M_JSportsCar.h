// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "D_M_JPawn.h"
#include "D_M_JSportsCar.generated.h"

/**
 *  Sports car wheeled vehicle implementation
 */
UCLASS(abstract)
class D_M_J_API AD_M_JSportsCar : public AD_M_JPawn
{
	GENERATED_BODY()
	
public:

	AD_M_JSportsCar();
};
