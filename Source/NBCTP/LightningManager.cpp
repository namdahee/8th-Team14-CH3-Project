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
    // 1. 기존의 DirectionalLight 밝기 조절 (기존 로직이 있다면 여기에 넣으세요)

    if (LightningFX)
    {
        if (MainLight && MainLight->GetLightComponent())
        {
            MainLight->GetLightComponent()->SetIntensity(LightningIntensity);
        }
        UE_LOG(LogTemp, Warning, TEXT("Lightning Triggered!"));
        // [수정 포인트] SpawnSystemAtLocation 인자들을 정확히 채워주세요.
        UNiagaraComponent* NiagaraComp = UNiagaraFunctionLibrary::SpawnSystemAtLocation(
            GetWorld(),
            LightningFX,
            GetActorLocation()
        );

        if (NiagaraComp)
        {
            // 번개 시작점 (하늘 위) → 끝점 (땅)
            FVector StartPos = GetActorLocation() + FVector(0, 0, 1500.f);
            FVector EndPos = GetActorLocation() + FVector(0, 0, -500.f);

            NiagaraComp->SetVariableVec3(TEXT("BeamStart"), StartPos);
            NiagaraComp->SetVariableVec3(TEXT("BeamEnd"), EndPos);

            float RandomWidth = FMath::RandRange(5.0f, 25.0f);
            NiagaraComp->SetVariableFloat(TEXT("User.BeamWidth"), RandomWidth);

            FLinearColor BrightBlue = FLinearColor(0.8f, 1.2f, 5.0f) * 150.0f;
            NiagaraComp->SetVariableLinearColor(TEXT("User.Linear Color"), BrightBlue);
        }
    }

    // 2. 천둥 소리 및 타이머 로직
    APawn* PlayerPawn = UGameplayStatics::GetPlayerPawn(GetWorld(), 0);
    if (PlayerPawn && ThunderSounds.Num() > 0)
    {
        float Distance = FVector::Dist(PlayerPawn->GetActorLocation(), GetActorLocation());
        // 거리에 따른 소리 지연 시간 계산 (Clamp로 최소/최대 제한)
        float ThunderDelay = FMath::Clamp(Distance / 34000.0f, 0.1f, 5.0f);

        GetWorldTimerManager().SetTimer(ThunderTimerHandle, this, &ALightningManager::PlayThunder, ThunderDelay, false);
    }

    // 3. 조명 리셋 및 다음 번개 예약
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
