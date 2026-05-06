#include "LightningManager.h"
#include "Components/LightComponent.h"
#include "Components/SkyLightComponent.h"
#include "Engine/DirectionalLight.h"
#include "Engine/SkyLight.h"
#include "TimerManager.h"
#include "Kismet/GameplayStatics.h"
#include "NiagaraFunctionLibrary.h"
#include "NiagaraComponent.h"

ALightningManager::ALightningManager()
{
    PrimaryActorTick.bCanEverTick = false;

    RootSceneComponent = CreateDefaultSubobject<USceneComponent>(TEXT("RootComponent"));
    RootComponent = RootSceneComponent;
}

void ALightningManager::BeginPlay()
{
    Super::BeginPlay();
    ScheduleLightning();
}

void ALightningManager::ScheduleLightning()
{
    float RandomInterval = FMath::FRandRange(MinInterval, MaxInterval);
    GetWorldTimerManager().SetTimer(LightningTimerHandle, this, &ALightningManager::TriggerLightning, RandomInterval, false);
}

void ALightningManager::TriggerLightning()
{
    // Α¶Έν Ήΰ°Τ
    if (MainLight && MainLight->GetLightComponent())
        MainLight->GetLightComponent()->SetIntensity(LightningIntensity);

    if (LightningFX)
    {
        UE_LOG(LogTemp, Warning, TEXT("Lightning Triggered!"));

        FVector StartPos = GetActorLocation();
        FVector EndPos = GetActorLocation() + FVector(0, 0, -3000.f);

        UNiagaraComponent* NiagaraComp = UNiagaraFunctionLibrary::SpawnSystemAtLocation(
            GetWorld(), LightningFX, StartPos
        );

        if (NiagaraComp)
        {
            NiagaraComp->SetVariableVec3(TEXT("User.BeamStart"), StartPos);
            NiagaraComp->SetVariableVec3(TEXT("User.BeamEnd"), EndPos);

            float RandomWidth = FMath::RandRange(5.0f, 25.0f);
            NiagaraComp->SetVariableFloat(TEXT("User.BeamWidth"), RandomWidth);

            FLinearColor BrightBlue = FLinearColor(0.8f, 1.2f, 5.0f) * 30.0f;
            NiagaraComp->SetVariableLinearColor(TEXT("User.Linear Color"), BrightBlue);
        }
    }

    // ΓµµΥ ΌÒΈ®
    APawn* PlayerPawn = UGameplayStatics::GetPlayerPawn(GetWorld(), 0);
    if (PlayerPawn && ThunderSounds.Num() > 0)
    {
        float Distance = FVector::Dist(PlayerPawn->GetActorLocation(), GetActorLocation());
        float ThunderDelay = FMath::Clamp(Distance / 34000.0f, 0.1f, 5.0f);
        GetWorldTimerManager().SetTimer(ThunderTimerHandle, this, &ALightningManager::PlayThunder, ThunderDelay, false);
    }

    GetWorldTimerManager().SetTimer(ResetTimerHandle, this, &ALightningManager::ResetLight, 0.15f, false);
    ScheduleLightning();
}

void ALightningManager::ResetLight()
{
    if (MainLight && MainLight->GetLightComponent())
    {
        MainLight->GetLightComponent()->SetIntensity(DefaultIntensity);
    }

    if (SkyLight && SkyLight->GetLightComponent())
    {
        SkyLight->GetLightComponent()->SetIntensity(DefaultIntensity);
    }
}

void ALightningManager::PlayThunder()
{
    if (ThunderSounds.Num() == 0) return;

    int32 Index;
    do {
        Index = FMath::RandRange(0, ThunderSounds.Num() - 1);
    } while (Index == LastThunderIndex && ThunderSounds.Num() > 1);

    LastThunderIndex = Index;

    UGameplayStatics::PlaySoundAtLocation(GetWorld(), ThunderSounds[Index], GetActorLocation());
}
