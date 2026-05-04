#include "NBCGameMode.h"
#include "NBCTP/Character/MainCharacter.h"

ANBCGameMode::ANBCGameMode()
{
    static ConstructorHelpers::FClassFinder<APawn> PlayerPawnBPClass(TEXT("/Game/Path/To/Your/BP_MainCharacter.BP_MainCharacter_C"));

    if (PlayerPawnBPClass.Class != NULL)
    {
        DefaultPawnClass = PlayerPawnBPClass.Class;
    }
}