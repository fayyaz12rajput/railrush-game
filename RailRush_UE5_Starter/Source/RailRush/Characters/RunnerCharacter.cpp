#include "Characters/RunnerCharacter.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/PlayerController.h"
#include "TimerManager.h"

ARunnerCharacter::ARunnerCharacter()
{
    PrimaryActorTick.bCanEverTick = true;
    GetCapsuleComponent()->InitCapsuleSize(42.0f, 96.0f);
    GetCharacterMovement()->AirControl = 0.25f;
    GetCharacterMovement()->GravityScale = 2.0f;
    GetCharacterMovement()->MaxWalkSpeed = 0.0f;
    GetCharacterMovement()->bOrientRotationToMovement = false;
    bUseControllerRotationYaw = false;

    CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
    CameraBoom->SetupAttachment(RootComponent);
    CameraBoom->TargetArmLength = 650.0f;
    CameraBoom->SetRelativeLocation(FVector(0.0f, 0.0f, 180.0f));
    CameraBoom->SetRelativeRotation(FRotator(-12.0f, 0.0f, 0.0f));
    CameraBoom->bUsePawnControlRotation = false;

    FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
    FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
    FollowCamera->bUsePawnControlRotation = false;

    AutoPossessPlayer = EAutoReceiveInput::Player0;
}

void ARunnerCharacter::BeginPlay()
{
    Super::BeginPlay();
    BaseRunSpeed = RunSpeed;
    TargetY = GetActorLocation().Y;
}

void ARunnerCharacter::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);

    if (GetCharacterMovement()->IsFalling() == false)
    {
        // Keep the runner on the track while the world scrolls past.
    }

    AddActorWorldOffset(FVector(RunSpeed * BoostMultiplier * DeltaSeconds, 0.0f, 0.0f), true);

    FVector Location = GetActorLocation();
    const float NewY = FMath::FInterpTo(Location.Y, TargetY, DeltaSeconds, LaneInterpSpeed);
    AddActorWorldOffset(FVector(0.0f, NewY - Location.Y, 0.0f), true);
}

void ARunnerCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
    Super::SetupPlayerInputComponent(PlayerInputComponent);

    PlayerInputComponent->BindAction("Jump", IE_Pressed, this, &ARunnerCharacter::Jump);
    PlayerInputComponent->BindAction("Slide", IE_Pressed, this, &ARunnerCharacter::Slide);
    PlayerInputComponent->BindAction("LaneLeft", IE_Pressed, this, &ARunnerCharacter::MoveLane, -1);
    PlayerInputComponent->BindAction("LaneRight", IE_Pressed, this, &ARunnerCharacter::MoveLane, 1);

    PlayerInputComponent->BindTouch(IE_Pressed, this, &ARunnerCharacter::HandleTouchPressed);
    PlayerInputComponent->BindTouch(IE_Released, this, &ARunnerCharacter::HandleTouchReleased);
}

void ARunnerCharacter::MoveLane(int32 Direction)
{
    CurrentLane = FMath::Clamp(CurrentLane + Direction, 0, 2);
    TargetY = (CurrentLane - 1) * LaneWidth;
}

void ARunnerCharacter::Jump()
{
    if (CanJump())
    {
        LaunchCharacter(FVector(0.0f, 0.0f, JumpVelocity), false, true);
    }
}

void ARunnerCharacter::Slide()
{
    if (GetWorldTimerManager().IsTimerActive(SlideTimer)) return;

    GetCapsuleComponent()->SetCapsuleHalfHeight(48.0f, true);
    GetWorldTimerManager().SetTimer(SlideTimer, this, &ARunnerCharacter::RestoreCapsule, SlideDuration, false);
}

void ARunnerCharacter::RestoreCapsule()
{
    GetCapsuleComponent()->SetCapsuleHalfHeight(96.0f, true);
}

void ARunnerCharacter::SetBoostMultiplier(float Multiplier, float Duration)
{
    BoostMultiplier = FMath::Max(1.0f, Multiplier);
    GetWorldTimerManager().ClearTimer(BoostTimer);
    GetWorldTimerManager().SetTimer(BoostTimer, this, &ARunnerCharacter::ClearBoost, Duration, false);
}

void ARunnerCharacter::ClearBoost()
{
    BoostMultiplier = 1.0f;
}

void ARunnerCharacter::HandleTouchPressed(ETouchIndex::Type Finger, FVector Location)
{
    TouchStart = Location;
    bTouchActive = true;
}

void ARunnerCharacter::HandleTouchReleased(ETouchIndex::Type Finger, FVector Location)
{
    if (!bTouchActive) return;
    bTouchActive = false;

    const FVector Delta = Location - TouchStart;
    if (Delta.Size2D() < 45.0f) return;

    if (FMath::Abs(Delta.X) > FMath::Abs(Delta.Y))
    {
        MoveLane(Delta.X > 0.0f ? 1 : -1);
    }
    else if (Delta.Y > 0.0f)
    {
        Jump();
    }
    else
    {
        Slide();
    }
}
