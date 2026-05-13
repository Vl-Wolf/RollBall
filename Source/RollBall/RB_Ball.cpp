// Fill out your copyright notice in the Description page of Project Settings.


#include "RB_Ball.h"

#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "Camera/CameraActor.h"
#include "Kismet/GameplayStatics.h"

ARB_Ball::ARB_Ball()
{

	PrimaryActorTick.bCanEverTick = true;
		
	BallMesh = CreateDefaultSubobject<UStaticMeshComponent>("BallMesh");
	BallMesh->SetSimulatePhysics(true);
	RootComponent = BallMesh;
		
#if WITH_EDITOR
	
	ForwardArrow = CreateDefaultSubobject<UArrowComponent>("ForwardArrow");
	ForwardArrow->SetupAttachment(BallMesh);
	ForwardArrow->ArrowSize = 2.0f;
	ForwardArrow->ArrowColor = FColor::Red;
	
	PhysicsArrow = CreateDefaultSubobject<UArrowComponent>("PhysicsArrow");
	PhysicsArrow->SetupAttachment(BallMesh);
	PhysicsArrow->ArrowSize = 2.0f;
	PhysicsArrow->ArrowColor = FColor::Blue;
	
#endif
}

void ARB_Ball::BeginPlay()
{
	Super::BeginPlay();
	
#if WITH_EDITOR
	
	if (bIsDebug)
	{
		ForwardArrow->SetHiddenInGame(!bIsDebug);
		PhysicsArrow->SetHiddenInGame(!bIsDebug);
	}
	
#endif
	
	if (ACameraActor* LevelCamera = Cast<ACameraActor>(UGameplayStatics::GetActorOfClass(GetWorld(), ACameraActor::StaticClass())))
	{
		if (APlayerController* PC = Cast<APlayerController>(Controller))
		{
			PC->SetViewTargetWithBlend(LevelCamera);
		}
	}
}

void ARB_Ball::Move(const FInputActionValue& Value)
{	
	FVector2D Movement = Value.Get<FVector2D>();
	
	if (Controller != nullptr)
	{		
		FVector ForwardForce = FVector::ForwardVector * Movement.Y * MovementForce;
		FVector RightForce = FVector::RightVector * Movement.X * MovementForce;
		
		BallMesh->AddForce(ForwardForce);
		BallMesh->AddForce(RightForce);
		
		Velocity = BallMesh->GetPhysicsLinearVelocity();
		
		BallMesh->AddTorqueInRadians(FVector::CrossProduct(Velocity, FVector::UpVector) * RollTorque);
		
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("ARB_Ball::Move - Controller is NULL"));
	}
}

void ARB_Ball::Exit(const FInputActionValue& Value)
{
	if (APlayerController* PC = Cast<APlayerController>(Controller))
	{
		UKismetSystemLibrary::QuitGame(GetWorld(), PC, EQuitPreference::Quit, true);
	}
}


void ARB_Ball::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	
#if WITH_EDITOR
	
	if (Velocity.Length() > 0.0f)
	{
		PhysicsArrow->SetWorldRotation(FRotationMatrix::MakeFromX(Velocity).Rotator());
	}
	
#endif
}


void ARB_Ball::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent))
	{
		EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &ARB_Ball::Move);
		
		EnhancedInputComponent->BindAction(ExitAction, ETriggerEvent::Started, this, &ARB_Ball::Exit);
		
	}
}

void ARB_Ball::NotifyControllerChanged()
{
	Super::NotifyControllerChanged();
	
	if (APlayerController* PlayerController = Cast<APlayerController>(Controller))
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer()))
		{
			Subsystem->AddMappingContext(InputMappingContext, 0);
		}
	}
}

