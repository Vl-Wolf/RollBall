// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "InputMappingContext.h"
#include "Components/ArrowComponent.h"
#include "GameFramework/Pawn.h"
#include "RB_Ball.generated.h"

UCLASS()
class ROLLBALL_API ARB_Ball : public APawn
{
	GENERATED_BODY()
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Ball|Component", meta=(AllowPrivateAccess="true"))
	UStaticMeshComponent* BallMesh;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Ball|Input", meta=(AllowPrivateAccess="true"))
	UInputMappingContext* InputMappingContext;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Ball|Input", meta=(AllowPrivateAccess="true"))
	UInputAction* MoveAction;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Ball|Input", meta=(AllowPrivateAccess="true"))
	UInputAction* ExitAction;
	
#if WITH_EDITORONLY_DATA
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Ball|Component", meta=(AllowPrivateAccess="true"))
	UArrowComponent* ForwardArrow;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Ball|Component", meta=(AllowPrivateAccess="true"))
	UArrowComponent* PhysicsArrow;
	
#endif

public:
	
	ARB_Ball();

protected:
	
	virtual void BeginPlay() override;
	
	void Move(const FInputActionValue& Value);
	
	void Exit(const FInputActionValue& Value);
	
	UPROPERTY(EditAnywhere, Category="Movement")
	FVector Velocity;
	
	UPROPERTY(EditAnywhere, Category="Movement")
	float MovementForce;
	
	UPROPERTY(EditAnywhere, Category="Movement")
	float RollTorque;
	
#if WITH_EDITORONLY_DATA
	
	UPROPERTY(EditAnywhere, Category="Movement")
	bool bIsDebug = false;
	
#endif

public:
	
	virtual void Tick(float DeltaTime) override;
	
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
	
	virtual void NotifyControllerChanged() override;
};
