// Fill out your copyright notice in the Description page of Project Settings.


#include "MazeGenerator.h"

#include "MazeTrap.h"
#include "RB_GameInstance.h"


AMazeGenerator::AMazeGenerator()
{
	RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
}

void AMazeGenerator::GenerateMaze()
{
	ClearMaze();;
	
	int32 Seed = 0;
	
	if (BaseMaterial)
		BaseMaterialDynamic = UMaterialInstanceDynamic::Create(BaseMaterial, this);
	
	if (URB_GameInstance* GI = Cast<URB_GameInstance>(GetGameInstance()))
	{
		Seed = GI->MazeSeed;
	}
		
	FRandomStream RandomStream(Seed);
	
	Grid.Init(0, MazeSizeX * MazeSizeY);	
	Visited.Init(false, MazeSizeX * MazeSizeY);
	CarvePassages(0, 0, RandomStream);
	
	for (int32 y = 0; y < MazeSizeY; ++y)
	{
		for (int32 x = 0; x < MazeSizeX; ++x)
		{
			SpawnFloor(x, y, RandomStream);
			
			uint8 Cell = Grid[y * MazeSizeX + x];
			
			if (!(Cell & 0b01)) SpawnWallS(x, y);
			if (!(Cell & 0b10)) SpawnWallE(x, y);
		}
	}
	
	for (int32 x = 0; x < MazeSizeX; ++x)
	{
		SpawnWallS(x, MazeSizeY);
	}
	for (int32 y = 0; y < MazeSizeY; ++y)
	{
		SpawnWallE(-1, y);
	}
	
	FVector ExitLocation = GetActorLocation() + CellOrigin(MazeSizeX - 1, MazeSizeY - 1) + FVector(CellSize * 0.5f, CellSize * 0.5f, 0.0f);
	AMazeTrap* Exit = GetWorld()->SpawnActor<AMazeTrap>(AMazeTrap::StaticClass(), ExitLocation, FRotator::ZeroRotator);
	if (Exit)
	{
		Exit->SetExit(true);
		Exit->SetTriggerBounds(FVector(150.0f, 150.0f, 10.0f));
	}
}

void AMazeGenerator::ClearMaze()
{
	for (auto* C : SpawnedComponents)
		if (C) C->DestroyComponent();
	SpawnedComponents.Empty();
}

void AMazeGenerator::CarvePassages(int32 CX, int32 CY, FRandomStream& Stream)
{
	Visited[CY * MazeSizeX + CX] = true;
	
	TArray<TPair<int32, int32>> Dirs = {{0, -1}, {0, 1}, {-1, 0}, {1, 0}};
	
	for (int32 i = 3; i > 0; --i)
	{
		int32 j = Stream.RandRange(0, i);
		Dirs.Swap(i, j);
	}
	
	for (auto& D : Dirs)
	{
		int32 NX = CX + D.Key, NY = CY + D.Value;
		if (NX >= 0 && NX < MazeSizeX && NY >= 0 && NY < MazeSizeY && !Visited[NY * MazeSizeX + NX])
		{
			if (D.Value == -1) Grid[CY * MazeSizeX + CX] |= 0b01;
			if (D.Key == 1) Grid[CY * MazeSizeX + CX] |= 0b10;
			if (D.Value == 1) Grid[NY * MazeSizeX + NX] |= 0b01;
			if (D.Key == -1) Grid[NY * MazeSizeX + NX] |= 0b10;
			
			CarvePassages(NX, NY, Stream);
		}
	}
}

void AMazeGenerator::SpawnFloor(int32 X, int32 Y, FRandomStream& Stream)
{
	bool bIsStart = (X == 0 && Y == 0);
	bool bIsEnd = (X == MazeSizeX - 1 && Y == MazeSizeY - 1);
	
	bool bIsTrap = TrapFloorMesh && !bIsStart && !bIsEnd && Stream.RandRange(0, 99) < TrapChance;
	
	auto* C = NewObject<UStaticMeshComponent>(this);
	
	C->SetStaticMesh(bIsTrap ? TrapFloorMesh : FloorMesh);
	C->AttachToComponent(RootComponent, FAttachmentTransformRules::KeepRelativeTransform);
	C->SetRelativeLocation(CellOrigin(X, Y));
	C->RegisterComponent();
	
	SpawnedComponents.Add(C);

	if (bIsTrap)
	{
		FVector TrapLocation = GetActorLocation() + CellOrigin(X, Y) + FVector(CellSize * 0.5f, CellSize * 0.5f, 0.0f);
		GetWorld()->SpawnActor<AMazeTrap>(AMazeTrap::StaticClass(), TrapLocation, FRotator::ZeroRotator);
	}
	
	if (bIsEnd && BaseMaterialDynamic)
	{
		C->SetMaterial(0, BaseMaterialDynamic);
		BaseMaterialDynamic->SetVectorParameterValue(TEXT("Color"), FLinearColor::Green);
	}
}

void AMazeGenerator::SpawnWallS(int32 X, int32 Y)
{
	auto* C = NewObject<UStaticMeshComponent>(this);
	
	C->SetStaticMesh(WallMesh);
	C->AttachToComponent(RootComponent, FAttachmentTransformRules::KeepRelativeTransform);
	FVector Location = CellOrigin(X, Y);
	C->SetRelativeLocation(Location);
	C->SetRelativeRotation(FRotator(0.0f, 0.0f, 0.0f));
	C->RegisterComponent();
	
	SpawnedComponents.Add(C);
}

void AMazeGenerator::SpawnWallE(int32 X, int32 Y)
{
	auto* C = NewObject<UStaticMeshComponent>(this);
	
	C->SetStaticMesh(WallMesh);
	C->AttachToComponent(RootComponent, FAttachmentTransformRules::KeepRelativeTransform);
	FVector Location = CellOrigin(X, Y) + FVector(CellSize, 0, 0);
	C->SetRelativeLocation(Location);
	C->SetRelativeRotation(FRotator(0.0f, 90.0f, 0.0f));
	C->RegisterComponent();
	
	SpawnedComponents.Add(C);
}

FVector AMazeGenerator::CellOrigin(int32 X, int32 Y)
{
	return FVector(X * CellSize, Y * CellSize, 0.0f);
}

void AMazeGenerator::BeginPlay()
{
	Super::BeginPlay();
	
	GenerateMaze();
}


