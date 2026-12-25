#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "RunnerCoin.generated.h"

class UStaticMeshComponent;

UCLASS()
class RAILRUSH_API ARunnerCoin : public AActor
{
    GENERATED_BODY()

public:
    ARunnerCoin();
    virtual void Tick(float DeltaSeconds) override;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
    TObjectPtr<UStaticMeshComponent> Mesh;

protected:
    UFUNCTION()
    void OnCoinOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
        UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep,
        const FHitResult& SweepResult);
};
