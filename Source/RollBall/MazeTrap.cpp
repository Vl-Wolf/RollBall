// Fill out your copyright notice in the Description page of Project Settings.


#include "MazeTrap.h"

#include "RB_GameInstance.h"


AMazeTrap::AMazeTrap()
{

	PrimaryActorTick.bCanEverTick = true;
	
	TriggerBox = CreateDefaultSubobject<UBoxComponent>(TEXT("TriggerBox"));
	RootComponent = TriggerBox;
	
#if WITH_EDITOR

	TriggerBox->SetHiddenInGame(false);
	
#endif
}

void AMazeTrap::SetExit(bool Exit)
{
	bIsExit = Exit;
}

void AMazeTrap::SetTriggerBounds(const FVector& TriggerSize)
{
	if (TriggerBox)
		TriggerBox->SetBoxExtent(TriggerSize);
}

void AMazeTrap::BeginPlay()
{
	Super::BeginPlay();
	
	TriggerBox->OnComponentBeginOverlap.AddDynamic(this, &AMazeTrap::OnOverlapBegin);
	
}

void AMazeTrap::OnOverlapBegin(UPrimitiveComponent* OverlapComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherOverlapComponent, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (!OtherActor || !OtherActor->IsA<APawn>())
		return;
	
	if (!bIsExit)
	{
		if (URB_GameInstance* GI = Cast<URB_GameInstance>(GetGameInstance()))
			GI->RestartWithSameSeed();
	}
	else
	{
		if (URB_GameInstance* GI = Cast<URB_GameInstance>(GetGameInstance()))
		{
			GI->GenerateNewSeed();
			GI->RestartWithSameSeed();
		}
	}
	
}


