#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "TrackManager.generated.h"

class ARunnerCharacter;
class ARunnerObstacle;
class ARunnerCoin;
class UStaticMesh;

UCLASS()
class RAILRUSH_API ATrackManager : public AActor
{
    GENERATED_BODY()

public:
    ATrackManager();
    virtual void Tick(float DeltaSeconds) override;

    UPROPERTY(EditAnywhere, Category="Track")
    float SegmentLength = 2000.0f;

    UPROPERTY(EditAnywhere, Category="Track")
    float LaneWidth = 300.0f;

    UPROPERTY(EditAnywhere, Category="Track")
    int32 SegmentsAhead = 5;

    UPROPERTY(EditAnywhere, Category="Track")
    TSubclassOf<ARunnerObstacle> ObstacleClass;

    UPROPERTY(EditAnywhere, Category="Track")
    TSubclassOf<ARunnerCoin> CoinClass;

protected:
    virtual void BeginPlay() override;

private:
    UPROPERTY()
    TObjectPtr<ARunnerCharacter> Runner;

    UPROPERTY()
    TArray<TObjectPtr<AActor>> SpawnedSegments;

    float NextSegmentX = 0.0f;
    void SpawnSegment(float X);
    void MaintainTrack();
};
