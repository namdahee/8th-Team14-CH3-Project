#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "NBCGameMode.generated.h"

/**
 * 인트로 시퀀스 및 게임 모드 전환을 관리하는 게임모드 클래스
 */
UCLASS()
class NBCTP_API ANBCGameMode : public AGameModeBase
{
    GENERATED_BODY()

public:
    ANBCGameMode();

    virtual void BeginPlay() override;

protected:
    /** WBP_IntroSequence 위젯 블루프린트 클래스 (에디터에서 할당) */
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Intro")
    TSubclassOf<class UIntroSequenceWidget> IntroWidgetClass;

    /** 인트로 중 게임 물리/틱 정지 여부 */
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Intro")
    bool bPauseDuringIntro = false;

private:
    /** 생성된 인트로 위젯 인스턴스 저장 */
    UPROPERTY()
    class UIntroSequenceWidget* IntroWidget;

    /** 위젯에서 게임 시작 버튼 클릭 시 호출될 함수 */
    UFUNCTION()
    void HandleGameStartRequested();
};