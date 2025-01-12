// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BasePawn.h"
#include "PlayerTurret.generated.h"

/**
 * 
 */
UCLASS()
class D_M_J_API APlayerTurret : public ABasePawn
{
	GENERATED_BODY()

public:
	APlayerTurret();

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

private:
   
	UPROPERTY(VisibleAnyWhere, Category ="Components")
	class UCameraComponent* Camera;

	UPROPERTY(EditAnywhere, Category = "Movement")
		float TurnRate = 45.f;


	void Turn(float Value);
	
};
