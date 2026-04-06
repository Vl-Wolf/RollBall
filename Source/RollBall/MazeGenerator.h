// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "MazeGenerator.generated.h"

UCLASS()
class ROLLBALL_API AMazeGenerator : public AActor
{
	GENERATED_BODY()

public:
	
	AMazeGenerator();
	
	UPROPERTY(EditAnywhere,Category="MazeGenerator")
	int32 MazeSizeX = 10;
	
	UPROPERTY(EditAnywhere,Category="MazeGenerator")
	int32 MazeSizeY = 10;
	
	UPROPERTY(EditAnywhere,Category="MazeGenerator")
	float CellSize = 400.0f;
	
	UPROPERTY(EditAnywhere,Category="MazeGenerator|Mesh")
	UStaticMesh* FloorMesh;
	
	UPROPERTY(EditAnywhere,Category="MazeGenerator|Mesh")
	UStaticMesh* WallMesh;
	
	UPROPERTY(EditAnywhere, Category="MazeGenerator|Mesh")
	UStaticMesh* TrapFloorMesh;
	
	UPROPERTY(EditAnywhere, Category="MazeGenerator|Mesh")
	UMaterial* BaseMaterial;
	
	UPROPERTY(EditAnywhere, Category="MazeGenerator|Mesh")
	UMaterialInstanceDynamic* BaseMaterialDynamic;
	
	UPROPERTY(EditAnywhere, Category="MazeGenerator", meta=(ClampMin="0", ClampMax="100"))
	int32 TrapChance = 10;
	
	UFUNCTION(CallInEditor, Category="MazeGenerator")
	void GenerateMaze();
	
	UFUNCTION(CallInEditor, Category="MazeGenerator")
	void ClearMaze();
	
protected:
	
	virtual void BeginPlay() override;
	
private:
	
	TArray<uint8> Grid;
	TArray<bool> Visited;
		
	void CarvePassages(int32 CX, int32 CY, FRandomStream& Stream);
	void SpawnFloor(int32 X, int32 Y, FRandomStream& Stream);
	void SpawnWallS(int32 X, int32 Y);
	void SpawnWallE(int32 X, int32 Y);
	
	FVector CellOrigin(int32 X, int32 Y);
	
	UPROPERTY()
	TArray<UStaticMeshComponent*> SpawnedComponents;


};
