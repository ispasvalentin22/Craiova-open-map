#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "GameFramework/GameModeBase.h"
#include "GameFramework/HUD.h"
#include "Centru.generated.h"

UCLASS()
class CRAIOVACENTRU_API ACentruGameMode : public AGameModeBase
{
    GENERATED_BODY()
public:
    ACentruGameMode();
    virtual void InitGame(const FString& MapName, const FString& Options, FString& ErrorMessage) override;
    bool bReady = false;
};

UCLASS()
class CRAIOVACENTRU_API ACentruWalker : public ACharacter
{
    GENERATED_BODY()
public:
    ACentruWalker();
    virtual void SetupPlayerInputComponent(UInputComponent* Input) override;
    virtual void BeginPlay() override;
    virtual void Tick(float DeltaSeconds) override;
    bool bHelp = true;
    bool bDusk = false;
    bool bPanorama = false;
    bool bStats = false;
    float FrameTime = .0167f;
    FString LocationName;
    UPROPERTY()
    TObjectPtr<class UCameraComponent> Eyes;
private:
    FVector ReturnPoint = FVector::ZeroVector;
    FRotator ReturnView = FRotator::ZeroRotator;
    int32 AimFrames = 5;
    int32 TourFrame = -1;
    double StartTime = 0;
    UPROPERTY()
    TObjectPtr<class UProceduralMeshComponent> Water;
    float NextSplash=0.f;
    void Spray();
    void Panorama();
    void Stats();
    void Leave();
    void Rise(float Amount);
    void TestFrame();
    void Forward(float Amount);
    void Right(float Amount);
    void Turn(float Amount);
    void Look(float Amount);
    void RunOn();
    void RunOff();
    void StartJump();
    void EndJump();
    void MoveToView(int32 Index);
    void Palace();
    void Prefecture();
    void Mercur();
    void TimeOfDay();
    void Help();
};

UCLASS()
class CRAIOVACENTRU_API ACentruHUD : public AHUD
{
    GENERATED_BODY()
public:
    virtual void DrawHUD() override;
};
