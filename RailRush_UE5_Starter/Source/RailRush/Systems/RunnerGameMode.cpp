#include "Systems/RunnerGameMode.h"
#include "Characters/RunnerCharacter.h"
#include "Blueprint/UserWidget.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/PlayerController.h"

ARunnerGameMode::ARunnerGameMode()
{
    PrimaryActorTick.bCanEverTick = true;
    DefaultPawnClass = ARunnerCharacter::StaticClass();
}

void ARunnerGameMode::BeginPlay()
{
    Super::BeginPlay();
    if (HUDWidgetClass)
    {
        if (APlayerController* PC = UGameplayStatics::GetPlayerController(this, 0))
        {
            HUDWidget = CreateWidget<UUserWidget>(PC, HUDWidgetClass);
            if (HUDWidget) HUDWidget->AddToViewport();
        }
    }
}

void ARunnerGameMode::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    if (!bRunOver) Score += DeltaSeconds * 10.0f;
}

void ARunnerGameMode::AddCoins(int32 Amount)
{
    if (!bRunOver) Coins += FMath::Max(0, Amount);
}

void ARunnerGameMode::EndRun()
{
    if (bRunOver) return;
    bRunOver = true;
    if (APlayerController* PC = UGameplayStatics::GetPlayerController(this, 0))
    {
        PC->SetPause(true);
    }
}
