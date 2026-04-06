// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/BoxComponent.h"
#include "GameFramework/Actor.h"
#include "MazeTrap.generated.h"

UCLASS()
class ROLLBALL_API AMazeTrap : public AActor
{
	GENERATED_BODY()

public:

	AMazeTrap();
	
	bool bIsExit = false;

protected:

	virtual void BeginPlay() override;
	
private:
	
	UPROPERTY()
	UBoxComponent* TriggerBox;
	
	UFUNCTION()
	void OnOverlapBegin(UPrimitiveComponent* OverlapComponent, AActor* OtherActor, 
		UPrimitiveComponent* OtherOverlapComponent, int32 OtherBodyIndex, bool bFromSweep, 
		const FHitResult& SweepResult);
};
