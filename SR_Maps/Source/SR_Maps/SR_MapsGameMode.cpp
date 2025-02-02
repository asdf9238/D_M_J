// Copyright Epic Games, Inc. All Rights Reserved.

#include "SR_MapsGameMode.h"
#include "SR_MapsCharacter.h"
#include "UObject/ConstructorHelpers.h"

ASR_MapsGameMode::ASR_MapsGameMode()
{
	// set default pawn class to our Blueprinted character
	static ConstructorHelpers::FClassFinder<APawn> PlayerPawnBPClass(TEXT("/Game/ThirdPerson/Blueprints/BP_ThirdPersonCharacter"));
	if (PlayerPawnBPClass.Class != NULL)
	{
		DefaultPawnClass = PlayerPawnBPClass.Class;
	}
}
