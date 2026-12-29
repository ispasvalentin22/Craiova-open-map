#include "Centru.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/DirectionalLightComponent.h"
#include "Components/InputComponent.h"
#include "Components/SkyLightComponent.h"
#include "Engine/Canvas.h"
#include "Engine/Engine.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/PlayerController.h"
#include "InputCoreTypes.h"
#include "Modules/ModuleManager.h"
#include "Misc/CommandLine.h"
#include "UnrealClient.h"
#include "ProceduralMeshComponent.h"
#include "Materials/MaterialInterface.h"
#include "InputKeyEventArgs.h"
#include "Components/ExponentialHeightFogComponent.h"
#if WITH_EDITOR
#include "ShaderCompiler.h"
#include "AssetCompilingManager.h"
#endif

IMPLEMENT_PRIMARY_GAME_MODULE(FDefaultGameModuleImpl, CraiovaCentru, "CraiovaCentru");

namespace Centru
{
    static const FVector Views[] = {
        FVector(0, 0, 100), FVector(-2900,-700,100), FVector(-4700,-3200,100)
    };
    static const FRotator Angles[] = {
        FRotator(14.8,-8.4,0), FRotator(13.5,74.75,0), FRotator(15.4,-142.5,0)
    };

    // The map stays small. Outside it, render only the exteriors from the supplied footprints.
    static void Horizon(AActor* Owner)
    {
        static constexpr int16 Blocks[] = {
#include "Fundal.inl"
        };
        auto* Shell=NewObject<UProceduralMeshComponent>(Owner);
        Owner->AddInstanceComponent(Shell);
        Shell->SetupAttachment(Owner->GetRootComponent());
        Shell->SetCanEverAffectNavigation(false);
        Shell->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        Shell->SetCastShadow(false);
        TArray<FVector> P,N;
        TArray<FVector2D> UV;
        TArray<FColor> C;
        TArray<int32> I;
        const TArray<FProcMeshTangent> T;
        auto Vertex=[&](FVector Point,FVector Normal,FColor Color,float U,float V)
        {
            P.Add(Point); N.Add(Normal); UV.Emplace(U,V); C.Add(Color);
        };
        FRandomStream Stream(1976);
        for (int32 Part=0; Part<2; ++Part)
        {
            P.Reset(); N.Reset(); UV.Reset(); C.Reset(); I.Reset();
            for (int32 Row=0;Row<UE_ARRAY_COUNT(Blocks);)
            {
                const int32 Count=Blocks[Row++], Floors=Blocks[Row++];
                const float Height=Floors*301.f+69.f;
                const auto Pos=[&](int32 J){return FVector(Blocks[Row+J*2]*10,Blocks[Row+J*2+1]*10,-28);};
                if (Part==0)
                {
                    const uint8 V=Stream.RandRange(92,185);
                    const FColor Shade(V,V-6,V-15,255);
                    for (int32 J=0;J<Count;J++)
                    {
                        const FVector A=Pos(J),B=Pos((J+1)%Count);
                        const FVector D=B-A,Up(0,0,Height);
                        if (D.SizeSquared()<1) continue;
                        const FVector Normal=FVector(D.Y,-D.X,0).GetSafeNormal();
                        const int32 Id=P.Num();
                        const float U=FMath::Max(1,FMath::RoundToInt(D.Size()/345.));
                        Vertex(A,Normal,Shade,0,Floors); Vertex(A+Up,Normal,Shade,0,0);
                        Vertex(B+Up,Normal,Shade,U,0); Vertex(B,Normal,Shade,U,Floors);
                        I.Append({Id,Id+1,Id+2,Id,Id+2,Id+3});
                    }
                }
                else
                {
                    const int32 Id=P.Num();
                    const uint8 V=Stream.RandRange(31,83);
                    const FColor Roof(V,V+2,V+4,255);
                    for (int32 J=0;J<Count;J++) Vertex(Pos(J)+FVector(0,0,Height),FVector::UpVector,Roof,0,0);
                    for (int32 J=2;J<Count;J++) I.Append({Id,Id+J,Id+J-1});
                }
                Row+=Count*2;
            }
            if (Part==1)
            {
                const int32 Id=P.Num();
                for (const FVector& A : {FVector(-130000,-130000,-15),FVector(-130000,130000,-15),
                    FVector(130000,130000,-15),FVector(130000,-130000,-15)})
                    Vertex(A,FVector::UpVector,FColor(58,62,54,255),0,0);
                I.Append({Id,Id+1,Id+2,Id,Id+2,Id+3});
            }
            Shell->CreateMeshSection(Part,P,I,N,UV,C,T,false);
            const TCHAR* Material=Part==0 ? TEXT("/Game/Centru/Materials/MI_Fatada.MI_Fatada") : TEXT("/Game/Centru/Materials/MI_Piatra.MI_Piatra");
            Shell->SetMaterial(Part,LoadObject<UMaterialInterface>(nullptr,Material));
        }
        Shell->RegisterComponent();
    }

    static void SetSun(UDirectionalLightComponent* Sun, bool bLate)
    {
        Sun->SetWorldRotation(bLate ? FRotator(-11,67,0) : FRotator(-39,45,0));
        Sun->SetIntensity(bLate ? 3.4f : 4.65f);
        Sun->SetLightColor(bLate ? FLinearColor(1.f,.50f,.225f) : FLinearColor(1.f,.935f,.82f));
    }

}

ACentruGameMode::ACentruGameMode()
{
    DefaultPawnClass=ACentruWalker::StaticClass();
    HUDClass=ACentruHUD::StaticClass();
}

void ACentruGameMode::InitGame(const FString& MapName, const FString& Options, FString& ErrorMessage)
{
    Super::InitGame(MapName,Options,ErrorMessage);

    for (TActorIterator<AActor> It(GetWorld()); It; ++It)
        if (It->ActorHasTag(FName(TEXT("CraiovaSquare")))) { bReady=true; break; }
    UE_LOG(LogTemp,Display,TEXT("CRV: Map %s with city lighting %d"),*MapName,int32(bReady));
}

ACentruWalker::ACentruWalker()
{
    PrimaryActorTick.bCanEverTick=true;
    GetCapsuleComponent()->InitCapsuleSize(34,90);
    bUseControllerRotationYaw=true;
    Eyes=CreateDefaultSubobject<UCameraComponent>(TEXT("Eyes"));
    Eyes->SetupAttachment(GetCapsuleComponent());
    Eyes->SetRelativeLocation(FVector(0,0,75));
    Eyes->bUsePawnControlRotation=true;
    Eyes->FieldOfView=87.f;
    auto& Look=Eyes->PostProcessSettings;
    Look.bOverride_AutoExposureMethod=true;
    Look.AutoExposureMethod=AEM_Manual;
    Look.bOverride_AutoExposureApplyPhysicalCameraExposure=true;
    Look.AutoExposureApplyPhysicalCameraExposure=false;
    Look.bOverride_AutoExposureBias=true;
    Look.AutoExposureBias=-.52f;
    Look.bOverride_ColorContrast=true;
    Look.ColorContrast=FVector4(1,1,1,1.085);
    Look.bOverride_ColorSaturation=true;
    Look.ColorSaturation=FVector4(1,1,1,1.07);
    Look.bOverride_VignetteIntensity=true;
    Look.VignetteIntensity=.24f;
    Look.bOverride_BloomIntensity=true;
    Look.BloomIntensity=.16f;
    GetCharacterMovement()->MaxWalkSpeed=330.f;
    GetCharacterMovement()->JumpZVelocity=410.f;
}


void ACentruWalker::BeginPlay()
{
    Super::BeginPlay();
    Palace();
    for (TActorIterator<AActor> It(GetWorld()); It; ++It)
    {
        if (!It->ActorHasTag(FName(TEXT("CraiovaSquare")))) continue;
        Centru::Horizon(*It);
        Water=NewObject<UProceduralMeshComponent>(*It);
        It->AddInstanceComponent(Water);
        Water->SetupAttachment(It->GetRootComponent());
        Water->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        Water->SetCastShadow(false);
        Water->SetCanEverAffectNavigation(false);
        Water->SetMaterial(0,LoadObject<UMaterialInterface>(nullptr,TEXT("/Game/Centru/Materials/MI_Piatra.MI_Piatra")));
        Water->RegisterComponent();
        if (auto* Sun=It->FindComponentByClass<UDirectionalLightComponent>())
            Centru::SetSun(Sun,false);
        if (auto* Sky=It->FindComponentByClass<USkyLightComponent>())
        {
            Sky->SetIntensity(.35f);
            Sky->RecaptureSky();
        }
        if (auto* Fog=It->FindComponentByClass<UExponentialHeightFogComponent>())
        {
            Fog->SetFogDensity(.016f);
            Fog->SetFogHeightFalloff(.12f);
            Fog->SetStartDistance(6800.f);
            Fog->SetFogInscatteringColor(FLinearColor(.57f,.68f,.78f));
        }
    }
    if (FParse::Param(FCommandLine::Get(),TEXT("CraiovaTest"))) TourFrame=0;
}

void ACentruWalker::Spray()
{
    if (!Water) return;
    const float Clock=GetWorld()->GetTimeSeconds();
    if (Clock<NextSplash) return;
    NextSplash=Clock+.033f;
    const bool bNew=(Water->GetNumSections()==0);
    TArray<FVector> P,N;
    TArray<int32> I;
    TArray<FColor> C;
    const TArray<FVector2D> UV;
    const TArray<FProcMeshTangent> T;
    // The original ten jets are the core. Drops follow short ballistic arcs around each one.
    FRandomStream Seed(113);
    const FVector Eye=Eyes->GetComponentLocation();
    for (int32 Basin=0;Basin<2;Basin++)
    {
        const double X=-1440.-650.*Basin;
        for (int32 Nozzle=0;Nozzle<5;Nozzle++)
        {
            const FVector Base(X,840.+200.*Nozzle,31.);
            const FVector Normal=(Eye-Base).GetSafeNormal();
            const FVector Side=FVector::CrossProduct(FVector::UpVector,Normal).GetSafeNormal();
            for (int32 J=0;J<100;J++)
            {
                const double Speed=Seed.FRandRange(442,591);
                const double Flight=Speed/490.;
                const double Time=FMath::Fmod(Clock+Seed.FRand()*Flight,Flight);
                const double Angle=Seed.FRandRange(0,2*PI);
                const FVector Drift=FVector(FMath::Cos(Angle),FMath::Sin(Angle),0)*Seed.FRandRange(6,56);
                const FVector Point=Base+Drift*Time+FVector(0,0,(Speed-490.*Time)*Time);
                const FVector Travel=(Drift+FVector(0,0,Speed-980.*Time)).GetSafeNormal()*Seed.FRandRange(1.7,4.4);
                const FVector Width=Side*Seed.FRandRange(.48,1.43);
                const int32 V=P.Num();
                P.Append({Point-Travel-Width,Point+Travel-Width,Point+Travel+Width,Point-Travel+Width});
                const uint8 Value=Seed.RandRange(126,195);
                for (int32 K=0;K<4;K++){ N.Add(Normal); C.Emplace(Value,Value+40,246,255); }
                if (bNew) I.Append({V,V+1,V+2,V,V+2,V+3});
            }
        }
    }
    if (bNew) Water->CreateMeshSection(0,P,I,N,UV,C,T,false);
    else Water->UpdateMeshSection(0,P,N,UV,C,T);
}

void ACentruWalker::Tick(float Dt)
{
    Super::Tick(Dt);
    Spray();
    if (AimFrames>0)
    {
        --AimFrames;
        if (auto* PC=GetController()) PC->SetControlRotation(Centru::Angles[0]);
    }
    FrameTime=FMath::Lerp(FrameTime,FMath::Min(Dt,.25f),.08f);
    if (GetActorLocation().Z < -180.) Palace();
    if (bPanorama)
    {
        const FVector P=GetActorLocation();
        const FVector Q(FMath::Clamp(P.X,-14900.,14900.),FMath::Clamp(P.Y,-14900.,14900.),FMath::Clamp(P.Z,200.,11000.));
        if (!P.Equals(Q)) SetActorLocation(Q);
    }
    if (TourFrame>=0) TestFrame();
}

void ACentruWalker::Panorama()
{
    auto* PC=GetController();
    if (!PC) return;
    auto* Move=GetCharacterMovement();
    Move->StopMovementImmediately();
    bPanorama=!bPanorama;
    if (bPanorama)
    {
        ReturnPoint=GetActorLocation();
        ReturnView=PC->GetControlRotation();
        Move->SetMovementMode(MOVE_Flying);
        Move->MaxFlySpeed=1050.f;
        Move->BrakingDecelerationFlying=3400.f;
        GetCapsuleComponent()->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        const FVector LookFrom(-5500,-1500,2500);
        const FRotator CameraAngle=(FVector(-400,2400,1270)-LookFrom).Rotation();
        SetActorLocationAndRotation(LookFrom-FVector(0,0,75),FRotator(0,CameraAngle.Yaw,0),false,nullptr,ETeleportType::TeleportPhysics);
        PC->SetControlRotation(CameraAngle);
        Eyes->SetFieldOfView(83.f);
    }
    else
    {
        SetActorLocationAndRotation(ReturnPoint,FRotator(0,ReturnView.Yaw,0),false,nullptr,ETeleportType::TeleportPhysics);
        GetCapsuleComponent()->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
        Move->SetMovementMode(MOVE_Walking);
        PC->SetControlRotation(ReturnView);
        Eyes->SetFieldOfView(87.f);
    }
}
void ACentruWalker::Rise(float Amount){if (bPanorama) AddMovementInput(FVector::UpVector,Amount);}
void ACentruWalker::Stats(){bStats=!bStats;}
void ACentruWalker::Leave()
{
    if (GetWorld()->WorldType==EWorldType::Game) FPlatformMisc::RequestExit(false);
}

// Reproducible, opt-in rendering and movement check for the Mac runner.
void ACentruWalker::TestFrame()
{
    ++TourFrame;
    const auto Capture=[](const TCHAR* Name)
    {
        const FString File=FPaths::ConvertRelativePathToFull(FPaths::ProjectSavedDir()/TEXT("Pilot")/Name);
        FScreenshotRequest::RequestScreenshot(File,false,false);
    };
    if (TourFrame==1) IFileManager::Get().MakeDirectory(*(FPaths::ProjectSavedDir()/TEXT("Pilot")),true);
#if WITH_EDITOR
    if (TourFrame==40)
    {
        UE_LOG(LogTemp,Display,TEXT("CRV: Pending shaders %d"),GShaderCompilingManager ? GShaderCompilingManager->GetNumRemainingJobs() : 0);
        FAssetCompilingManager::Get().FinishAllCompilation();
        if (GShaderCompilingManager) GShaderCompilingManager->FinishAllCompilation();
    }
#endif
    if (TourFrame==90) StartTime=FPlatformTime::Seconds();
    if (TourFrame==210)
    {
        UE_LOG(LogTemp,Display,TEXT("CRV: Still 120 frames %.3f s"),FPlatformTime::Seconds()-StartTime);
        Capture(TEXT("Palace.png"));
    }
    auto Press=[&](FKey Key,bool Down)
    {
        if (auto* PC=Cast<APlayerController>(GetController()))
            PC->InputKey(FInputKeyEventArgs::CreateSimulated(Key,Down?IE_Pressed:IE_Released,Down?1.f:0.f));
    };
    if (TourFrame==220 || TourFrame==222) { Press(EKeys::H,TourFrame==220); Press(EKeys::Two,TourFrame==220); }
    if (TourFrame==280) Capture(TEXT("Prefectura.png"));
    if (TourFrame==290 || TourFrame==292) Press(EKeys::Three,TourFrame==290);
    if (TourFrame==350) Capture(TEXT("Mercur.png"));
    if (TourFrame==360 || TourFrame==362) Press(EKeys::V,TourFrame==360);
    if (TourFrame==425) Capture(TEXT("Piata.png"));
    if (TourFrame==435 || TourFrame==437) Press(EKeys::T,TourFrame==435);
    if (TourFrame==505) Capture(TEXT("Apus.png"));
    if (TourFrame==515) { Panorama(); Palace(); TimeOfDay(); }
    if (TourFrame==535 || TourFrame==655) Press(EKeys::W,TourFrame==535);
    if (TourFrame==575) { Press(EKeys::LeftShift,true); Press(EKeys::SpaceBar,true); }
    if (TourFrame==600) Press(EKeys::SpaceBar,false);
    if (TourFrame==655) Press(EKeys::LeftShift,false);
    if (TourFrame==700)
    {
        FHitResult Hit;
        const bool bWall=GetWorld()->LineTraceSingleByChannel(Hit,FVector(0,0,110),FVector(8000,-1440,110),ECC_Visibility);
        UE_LOG(LogTemp,Display,TEXT("CRV: collision towards Palace %d, distance %.1f"),int32(bWall),Hit.Distance);
    }
    if (TourFrame%20==0 || TourFrame==1)
        UE_LOG(LogTemp,Display,TEXT("CRV: Frame %d at %s, look %s, mode %d, speed %.1f"),TourFrame,
            *GetActorLocation().ToString(),*GetControlRotation().ToString(),int32(GetCharacterMovement()->MovementMode),GetVelocity().Size());
    if (TourFrame==715) FPlatformMisc::RequestExit(false);
}
void ACentruWalker::SetupPlayerInputComponent(UInputComponent* Input)
{
    Super::SetupPlayerInputComponent(Input);
    Input->BindAxis(TEXT("CentruRise"),this,&ACentruWalker::Rise);
    Input->BindKey(EKeys::V,IE_Pressed,this,&ACentruWalker::Panorama);
    Input->BindKey(EKeys::F,IE_Pressed,this,&ACentruWalker::Stats);
    Input->BindKey(EKeys::Escape,IE_Pressed,this,&ACentruWalker::Leave);
    Input->BindAxis(TEXT("CentruForward"),this,&ACentruWalker::Forward);
    Input->BindAxis(TEXT("CentruRight"),this,&ACentruWalker::Right);
    Input->BindAxis(TEXT("CentruTurn"),this,&ACentruWalker::Turn);
    Input->BindAxis(TEXT("CentruLook"),this,&ACentruWalker::Look);
    Input->BindKey(EKeys::LeftShift,IE_Pressed,this,&ACentruWalker::RunOn);
    Input->BindKey(EKeys::LeftShift,IE_Released,this,&ACentruWalker::RunOff);
    Input->BindKey(EKeys::SpaceBar,IE_Pressed,this,&ACentruWalker::StartJump);
    Input->BindKey(EKeys::SpaceBar,IE_Released,this,&ACentruWalker::EndJump);
    Input->BindKey(EKeys::One,IE_Pressed,this,&ACentruWalker::Palace);
    Input->BindKey(EKeys::Two,IE_Pressed,this,&ACentruWalker::Prefecture);
    Input->BindKey(EKeys::Three,IE_Pressed,this,&ACentruWalker::Mercur);
    Input->BindKey(EKeys::T,IE_Pressed,this,&ACentruWalker::TimeOfDay);
    Input->BindKey(EKeys::H,IE_Pressed,this,&ACentruWalker::Help);
}
void ACentruWalker::Forward(float Amount){AddMovementInput(bPanorama ? GetControlRotation().Vector() : GetActorForwardVector(),Amount);}
void ACentruWalker::Right(float Amount){AddMovementInput(GetActorRightVector(),Amount);}
void ACentruWalker::Turn(float Amount){if (AimFrames==0) AddControllerYawInput(FMath::Clamp(Amount,-25.f,25.f));}
void ACentruWalker::Look(float Amount){if (AimFrames==0) AddControllerPitchInput(FMath::Clamp(Amount,-25.f,25.f));}
void ACentruWalker::RunOn(){GetCharacterMovement()->MaxWalkSpeed=700.f;}
void ACentruWalker::RunOff(){GetCharacterMovement()->MaxWalkSpeed=330.f;}
void ACentruWalker::StartJump(){if(!bPanorama) Jump();}
void ACentruWalker::EndJump(){StopJumping();}
void ACentruWalker::Help(){bHelp=!bHelp;}
void ACentruWalker::Palace(){MoveToView(0);}
void ACentruWalker::Prefecture(){MoveToView(1);}
void ACentruWalker::Mercur(){MoveToView(2);}
void ACentruWalker::MoveToView(int32 Index)
{
    if (bPanorama) Panorama();
    const FRotator Rotation=Centru::Angles[Index];
    GetCharacterMovement()->StopMovementImmediately();
    SetActorLocationAndRotation(Centru::Views[Index],FRotator(0,Rotation.Yaw,0),false,nullptr,ETeleportType::TeleportPhysics);
    if (AController* PC=GetController()) PC->SetControlRotation(Rotation);
    LocationName = Index==0 ? TEXT("Palace") : (Index==1 ? TEXT("Prefectura") : TEXT("Mercur"));
}
void ACentruWalker::TimeOfDay()
{
    bDusk=!bDusk;
    Eyes->PostProcessSettings.AutoExposureBias=bDusk ? -.25f : -.52f;
    for (TActorIterator<AActor> It(GetWorld()); It; ++It)
    {
        if (!It->ActorHasTag(FName(TEXT("CraiovaSquare")))) continue;
        if (auto* Sun=It->FindComponentByClass<UDirectionalLightComponent>())
            Centru::SetSun(Sun,bDusk);
        if (auto* Sky=It->FindComponentByClass<USkyLightComponent>()) Sky->RecaptureSky();
        break;
    }
}

void ACentruHUD::DrawHUD()
{
    Super::DrawHUD();
    if (!Canvas || !PlayerOwner || !GEngine) return;
    const auto* Player=Cast<ACentruWalker>(PlayerOwner->GetPawn());
    if (!Player) return;
    const auto* Mode=GetWorld()->GetAuthGameMode<ACentruGameMode>();
    const float S=FMath::Clamp(FMath::Min(Canvas->SizeX/1280.f,Canvas->SizeY/720.f),.74f,2.4f);
    const float Width=Canvas->SizeX/S, Height=Canvas->SizeY/S;
    const FLinearColor White(.967f,.955f,.92f);
    const FLinearColor Gold(1.f,.55f,.15f);
    const FLinearColor Ink(.006f,.012f,.02f,.83f);
    const FLinearColor Soft(.73f,.80f,.85f);
    const auto Box=[&](float X,float Y,float W,float Tall,FLinearColor C)
    {
        DrawRect(C,X*S,Y*S,W*S,Tall*S);
    };
    const auto Label=[&](const FString& T,float X,float Y,float Scale,FLinearColor C)
    {
        DrawText(T,C,X*S,Y*S,GEngine->GetMediumFont(),Scale*S);
    };
    if (Mode && !Mode->bReady)
        Label(TEXT("Verifică harta PiataMihaiViteazul în Content/Centru."),22,108,1.15f,FLinearColor::Red);

    if (Player->bHelp)
    {
        Box(22,22,247,62,Ink);
        Box(22,22,3,62,Gold);
        Label(TEXT("C R A I O V A    /    CENTRU"),38,30,.89f,Gold);
        Label(TEXT("Piața Mihai Viteazul"),37,48,1.42f,White);
        const float Bar=Height-109;
        Box(22,Bar,480,72,Ink);
        const auto Key=[&](const TCHAR* K,const TCHAR* Caption,float X,float Y,float W=20.f)
        {
            Box(X,Y,W,20,FLinearColor(.85f,.9f,.94f,.16f));
            Label(K,X+5,Y+2,.98f,White);
            Label(Caption,X+W+6,Y+2,1.02f,Soft);
        };
        Key(TEXT("1"),TEXT("Palace"),34,Bar+10);
        Key(TEXT("2"),TEXT("Prefectură"),127,Bar+10);
        Key(TEXT("3"),TEXT("Mercur"),239,Bar+10);
        Key(TEXT("T"),Player->bDusk ? TEXT("Zi") : TEXT("Apus"),335,Bar+10);
        Key(TEXT("H"),TEXT("Meniu"),414,Bar+10);
        Key(TEXT("WASD"),Player->bPanorama ? TEXT("Zbor") : TEXT("Mers"),34,Bar+42,48);
        if (Player->bPanorama)
        {
            Key(TEXT("Q / E"),TEXT("Altitudine"),149,Bar+42,40);
            Key(TEXT("V"),TEXT("La sol"),274,Bar+42);
        }
        else
        {
            Key(TEXT("Shift"),TEXT("Alergi"),149,Bar+42,38);
            Key(TEXT("Space"),TEXT("Salt"),250,Bar+42,45);
            Key(TEXT("V"),TEXT("Panoramă"),345,Bar+42);
        }
    }
    if (Player->bStats)
    {
        Box(Width-130,22,108,34,Ink);
        Label(FString::Printf(TEXT("%.0f FPS"),1.f/FMath::Max(Player->FrameTime,.001f)),Width-115,29,1.19f,Gold);
    }
    Box(22,Height-31,270,20,FLinearColor(.01f,.02f,.02f,.53f));
    Label(TEXT("© contribuitorii OpenStreetMap  ·  ODbL"),30,Height-29,.9f,White);
}
