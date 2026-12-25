#include "Actors/RunnerObstacle.h"
#include "Characters/RunnerCharacter.h"
#include "Systems/RunnerGameMode.h"
#include "Components/StaticMeshComponent.h"
#include "UObject/ConstructorHelpers.h"

ARunnerObstacle::ARunnerObstacle()
{
    PrimaryActorTick.bCanEverTick = false;
    Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("ObstacleMesh"));
    SetRootComponent(Mesh);
    static ConstructorHelpers::FObjectFinder<UStaticMesh> CubeMesh(TEXT("/Engine/BasicShapes/Cube.Cube"));
    if (CubeMesh.Succeeded()) Mesh->SetStaticMesh(CubeMesh.Object);
    Mesh->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
    Mesh->SetCollisionProfileName(TEXT("OverlapAllDynamic"));
    Mesh->SetGenerateOverlapEvents(true);
    Mesh->SetRelativeScale3D(FVector(1.2f, 1.2f, 1.8f));
    Mesh->OnComponentBeginOverlap.AddDynamic(this, &ARunnerObstacle::OnObstacleOverlap);
}

void ARunnerObstacle::OnObstacleOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
    UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
    if (Cast<ARunnerCharacter>(OtherActor) && bCausesGameOver)
    {
        if (ARunnerGameMode* GM = GetWorld()->GetAuthGameMode<ARunnerGameMode>())
        {
            GM->EndRun();
        }
    }
}
