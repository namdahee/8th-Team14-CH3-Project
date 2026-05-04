#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "LightningManager.generated.h"

class ADirectionalLight;
class ASkyLight;
class UNiagaraSystem;
class USoundBase;

UCLASS()
class NBCTP_API ALightningManager : public AActor
{
    GENERATED_BODY()

public:
    ALightningManager();

protected:
    virtual void BeginPlay() override;

    void ScheduleLightning();
    void TriggerLightning();
    void ResetLight();
    void PlayThunder();

    UPROPERTY(VisibleAnywhere)
    class USceneComponent* RootSceneComponent;

    UPROPERTY(EditAnywhere, Category = "Lightning|References")
    ADirectionalLight* MainLight;

    UPROPERTY(EditAnywhere, Category = "Lightning|References")
    ASkyLight* SkyLight;


    UPROPERTY(EditAnywhere, Category = "Lightning|Settings")
    float MinInterval = 5.0f;

    UPROPERTY(EditAnywhere, Category = "Lightning|Settings")
    float MaxInterval = 15.0f;

    UPROPERTY(EditAnywhere, Category = "Lightning|Settings")
    float LightningIntensity = 50.0f;

    UPROPERTY(EditAnywhere, Category = "Lightning|Settings")
    float DefaultIntensity = 0.1f;

private:
    FTimerHandle LightningTimerHandle;
    FTimerHandle ResetTimerHandle;
    FTimerHandle ThunderTimerHandle;
    int32 LastThunderIndex = -1;

protected:
    UPROPERTY(EditAnywhere, Category = "Lightning")
    class UNiagaraSystem* LightningFX;

    UPROPERTY(EditAnywhere, Category = "Lightning")
    TArray<class USoundBase*> ThunderSounds;
};