#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "RunnerGameMode.generated.h"

class UUserWidget;
class ARunnerCharacter;

UCLASS()
class RAILRUSH_API ARunnerGameMode : public AGameModeBase
{
    GENERATED_BODY()

public:
    ARunnerGameMode();

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Runner|UI")
    TSubclassOf<UUserWidget> HUDWidgetClass;

    UFUNCTION(BlueprintCallable, Category="Runner|Game")
    void AddCoins(int32 Amount);

    UFUNCTION(BlueprintCallable, Category="Runner|Game")
    void EndRun();

    UFUNCTION(BlueprintCallable, Category="Runner|Game")
    int32 GetCoins() const { return Coins; }

    UFUNCTION(BlueprintCallable, Category="Runner|Game")
    float GetScore() const { return Score; }

    UFUNCTION(BlueprintCallable, Category="Runner|Game")
    bool IsRunOver() const { return bRunOver; }

    virtual void Tick(float DeltaSeconds) override;

protected:
    virtual void BeginPlay() override;

private:
    int32 Coins = 0;
    float Score = 0.0f;
    bool bRunOver = false;

    UPROPERTY()
    TObjectPtr<UUserWidget> HUDWidget;
};
