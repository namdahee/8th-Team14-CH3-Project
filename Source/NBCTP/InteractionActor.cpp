#include "InteractionActor.h"

AInteractionActor::AInteractionActor()
{
    PrimaryActorTick.bCanEverTick = true;
}

void AInteractionActor::BeginPlay()
{
    Super::BeginPlay();
}

void AInteractionActor::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);
}

void AInteractionActor::OnInteract(AActor* Caller)
{
    bIsOpened = !bIsOpened;
    PlayOpenAnimation(bIsOpened);

    GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Green, TEXT("상호작용 성공!"));
}