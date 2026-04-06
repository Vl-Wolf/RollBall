// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "RB_GameInstance.generated.h"

/**
 * 
 */
UCLASS()
class ROLLBALL_API URB_GameInstance : public UGameInstance
{
	GENERATED_BODY()
	
public:
	
	UPROPERTY(BlueprintReadWrite, Category="Maze")
	int32 MazeSeed = 0;
	
	UFUNCTION(BlueprintCallable, Category="Maze")
	void GenerateNewSeed();
	
	UFUNCTION(BlueprintCallable, Category="Maze")
	void RestartWithSameSeed();
	
	virtual void Init() override;
	
private:
	
	bool bIsSeedInitialized = false;
	
};
