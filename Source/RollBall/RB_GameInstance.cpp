// Fill out your copyright notice in the Description page of Project Settings.


#include "RB_GameInstance.h"

#include "Kismet/GameplayStatics.h"

void URB_GameInstance::GenerateNewSeed()
{
	FGuid Guid = FGuid::NewGuid();
	MazeSeed = static_cast<int32>(Guid.A ^ Guid.B ^ Guid.C ^ Guid.D);
	if (MazeSeed == 0) 
		MazeSeed = 1;
}

void URB_GameInstance::RestartWithSameSeed()
{
	UGameplayStatics::OpenLevel(GetWorld(), (TEXT("%s"), *UGameplayStatics::GetCurrentLevelName(GetWorld())));
}

void URB_GameInstance::Init()
{
	Super::Init();
	
	if (!bIsSeedInitialized)
	{
		GenerateNewSeed();
		bIsSeedInitialized = true;
	}
}
