#include "Actors/RunnerCoin.h"
#include "Characters/RunnerCharacter.h"
#include "Systems/RunnerGameMode.h"
#include "Components/StaticMeshComponent.h"
#include "UObject/ConstructorHelpers.h"

ARunnerCoin::ARunnerCoin()
{
    PrimaryActorTick.bCanEverTick = true;
    Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("CoinMesh"));
    SetRootComponent(Mesh);
    static ConstructorHelpers::FObjectFinder<UStaticMesh> SphereMesh(TEXT("/Engine/BasicShapes/Cylinder.Cylinder"));
    if (SphereMesh.Succeeded()) Mesh->SetStaticMesh(SphereMesh.Object);
    Mesh->SetRelativeScale3D(FVector(0.22f, 0.22f, 0.08f));
    Mesh->SetCollisionProfileName(TEXT("OverlapAllDynamic"));
    Mesh->SetGenerateOverlapEvents(true);
    Mesh->OnComponentBeginOverlap.AddDynamic(this, &ARunnerCoin::OnCoinOverlap);
}

void ARunnerCoin::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    AddActorLocalRotation(FRotator(0.0f, 180.0f * DeltaSeconds, 0.0f));
}

void ARunnerCoin::OnCoinOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
    UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
    if (Cast<ARunnerCharacter>(OtherActor))
    {
        if (ARunnerGameMode* GM = GetWorld()->GetAuthGameMode<ARunnerGameMode>())
        {
            GM->AddCoins(1);
        }
        Destroy();
    }
}
