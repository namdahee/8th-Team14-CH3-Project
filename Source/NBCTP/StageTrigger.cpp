#include "StageTrigger.h"
#include "Character/MainCharacter.h"

AStageTrigger::AStageTrigger()
{
    PrimaryActorTick.bCanEverTick = false;

    TriggerBox = CreateDefaultSubobject<UBoxComponent>(TEXT("TriggerBox"));
    RootComponent = TriggerBox;

    TriggerBox->SetCollisionProfileName(TEXT("Trigger"));
}

void AStageTrigger::BeginPlay()
{
    Super::BeginPlay();

    TriggerBox->OnComponentBeginOverlap.AddDynamic(this, &AStageTrigger::OnOverlapBegin);
}

void AStageTrigger::OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
    UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
    bool bFromSweep, const FHitResult& SweepResult)
{
    if (OtherActor && (OtherActor != this))
    {
        AMainCharacter* Player = Cast<AMainCharacter>(OtherActor);
        if (Player)
        {
            if (!NextLevelName.IsNone())
            {
                UGameplayStatics::OpenLevel(GetWorld(), NextLevelName);
            }
        }
    }
}