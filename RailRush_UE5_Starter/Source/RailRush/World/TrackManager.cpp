#include "World/TrackManager.h"
#include "Characters/RunnerCharacter.h"
#include "Actors/RunnerObstacle.h"
#include "Actors/RunnerCoin.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMeshActor.h"
#include "UObject/UObjectGlobals.h"
#include "Kismet/GameplayStatics.h"

ATrackManager::ATrackManager()
{
    PrimaryActorTick.bCanEverTick = true;
}

void ATrackManager::BeginPlay()
{
    Super::BeginPlay();
    Runner = Cast<ARunnerCharacter>(UGameplayStatics::GetPlayerCharacter(this, 0));
    for (int32 i = 0; i < SegmentsAhead; ++i)
    {
        SpawnSegment(NextSegmentX);
        NextSegmentX += SegmentLength;
    }
}

void ATrackManager::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    MaintainTrack();
}

void ATrackManager::MaintainTrack()
{
    if (!Runner) Runner = Cast<ARunnerCharacter>(UGameplayStatics::GetPlayerCharacter(this, 0));
    if (!Runner) return;

    const float RunnerX = Runner->GetActorLocation().X;
    while (NextSegmentX < RunnerX + SegmentLength * SegmentsAhead)
    {
        SpawnSegment(NextSegmentX);
        NextSegmentX += SegmentLength;
    }

    for (int32 i = SpawnedSegments.Num() - 1; i >= 0; --i)
    {
        if (SpawnedSegments[i] && SpawnedSegments[i]->GetActorLocation().X < RunnerX - SegmentLength * 2.0f)
        {
            SpawnedSegments[i]->Destroy();
            SpawnedSegments.RemoveAt(i);
        }
    }
}

void ATrackManager::SpawnSegment(float X)
{
    UWorld* World = GetWorld();
    if (!World) return;

    FActorSpawnParameters Params;
    AStaticMeshActor* Floor = World->SpawnActor<AStaticMeshActor>(FVector(X + SegmentLength * 0.5f, 0.0f, -60.0f), FRotator::ZeroRotator, Params);
    if (Floor)
    {
        UStaticMesh* CubeMesh = LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Cube.Cube"));
        if (CubeMesh)
        {
            Floor->GetStaticMeshComponent()->SetStaticMesh(CubeMesh);
            Floor->GetStaticMeshComponent()->SetWorldScale3D(FVector(SegmentLength / 100.0f, 9.0f, 1.2f));
            Floor->GetStaticMeshComponent()->SetCollisionProfileName(TEXT("BlockAll"));
        }
        SpawnedSegments.Add(Floor);
    }

    if (ObstacleClass)
    {
        const int32 ObstacleLane = FMath::RandRange(0, 2);
        const float Y = (ObstacleLane - 1) * LaneWidth;
        ARunnerObstacle* Obstacle = World->SpawnActor<ARunnerObstacle>(
            FVector(X + FMath::RandRange(700.0f, 1600.0f), Y, 100.0f),
            FRotator::ZeroRotator, Params);
        if (Obstacle) SpawnedSegments.Add(Obstacle);
    }

    if (CoinClass)
    {
        const int32 CoinLane = FMath::RandRange(0, 2);
        const float Y = (CoinLane - 1) * LaneWidth;
        for (int32 i = 0; i < 5; ++i)
        {
            ARunnerCoin* Coin = World->SpawnActor<ARunnerCoin>(
                FVector(X + 500.0f + i * 140.0f, Y, 140.0f), FRotator::ZeroRotator, Params);
            if (Coin) SpawnedSegments.Add(Coin);
        }
    }
}
