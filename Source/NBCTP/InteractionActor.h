#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "InteractionActor.generated.h"

UCLASS()
class NBCTP_API AInteractionActor : public AActor
{
    GENERATED_BODY()

public:
    AInteractionActor();

protected:
    virtual void BeginPlay() override;

public:
    virtual void Tick(float DeltaTime) override;

    virtual void OnInteract(AActor* Caller);


protected:
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Interaction")
    FString InteractionPrompt = TEXT("조사하기 (E)");

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Interaction")
    bool bIsOpened = false;

    UFUNCTION(BlueprintImplementableEvent, Category = "Interaction")
    void PlayOpenAnimation(bool bOpen);
};