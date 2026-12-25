#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "RunnerCharacter.generated.h"

class USpringArmComponent;
class UCameraComponent;

UCLASS()
class RAILRUSH_API ARunnerCharacter : public ACharacter
{
    GENERATED_BODY()

public:
    ARunnerCharacter();

    virtual void Tick(float DeltaSeconds) override;
    virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Runner|Movement")
    float RunSpeed = 900.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Runner|Movement")
    float LaneWidth = 300.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Runner|Movement")
    float LaneInterpSpeed = 10.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Runner|Movement")
    float JumpVelocity = 850.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Runner|Movement")
    float SlideDuration = 0.8f;

    UFUNCTION(BlueprintCallable, Category="Runner")
    void MoveLane(int32 Direction);

    UFUNCTION(BlueprintCallable, Category="Runner")
    void Jump();

    UFUNCTION(BlueprintCallable, Category="Runner")
    void Slide();

    UFUNCTION(BlueprintCallable, Category="Runner")
    void SetBoostMultiplier(float Multiplier, float Duration);

    int32 GetCurrentLane() const { return CurrentLane; }

protected:
    virtual void BeginPlay() override;

private:
    UPROPERTY(VisibleAnywhere, Category="Runner|Camera")
    TObjectPtr<USpringArmComponent> CameraBoom;

    UPROPERTY(VisibleAnywhere, Category="Runner|Camera")
    TObjectPtr<UCameraComponent> FollowCamera;

    int32 CurrentLane = 1;
    float TargetY = 0.0f;
    float BaseRunSpeed = 900.0f;
    float BoostMultiplier = 1.0f;
    FTimerHandle SlideTimer;
    FTimerHandle BoostTimer;

    FVector TouchStart = FVector::ZeroVector;
    bool bTouchActive = false;

    void RestoreCapsule();
    void ClearBoost();
    void HandleTouchPressed(ETouchIndex::Type Finger, FVector Location);
    void HandleTouchReleased(ETouchIndex::Type Finger, FVector Location);
};
