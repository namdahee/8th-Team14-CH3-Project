#include "NBCGameMode.h"
#include "NBCTP/IntroSequenceWidget.h"
#include "Blueprint/UserWidget.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/PlayerController.h"

ANBCGameMode::ANBCGameMode()
{
}

void ANBCGameMode::BeginPlay()
{
    Super::BeginPlay();

    if (!IntroWidgetClass)
    {
        UE_LOG(LogTemp, Warning, TEXT("ANBCGameMode: IntroWidgetClass가 설정되지 않았습니다."));
        return;
    }

    APlayerController* PC = GetWorld()->GetFirstPlayerController();
    if (!PC) return;

    // ── 위젯 생성 및 뷰포트에 추가 ──────────────────────────
    IntroWidget = CreateWidget<UIntroSequenceWidget>(PC, IntroWidgetClass);
    if (!IntroWidget) return;

    IntroWidget->AddToViewport(100);   // ZOrder 높게 → 기존 HUD 위에 올라옴
    IntroWidget->OnGameStartRequested.AddDynamic(this, &ANBCGameMode::HandleGameStartRequested);

    // ── 입력 모드: UI + 게임 혼합 ────────────────────────────
    // 인트로 중 마우스 보이게 + UI 클릭 가능 + 게임 Tick도 살아있음
    PC->bShowMouseCursor = true; // false 변경도 고려

    // FInputModeGameOnly, FInputModeGameAndUI, FInputModeUIOnly가 있음
    FInputModeUIOnly InputMode;
    // DoNotLock, LockAlways, LockInFullScreen
    InputMode.SetLockMouseToViewportBehavior(EMouseLockMode::LockAlways);
    PC->SetInputMode(InputMode);

    // ── 선택: 인트로 중 게임 일시정지 ───────────────────────
    if (bPauseDuringIntro) // 현재 bPauseDuringIntro = false라서 조건문 진입 X 
    {
        UGameplayStatics::SetGamePaused(this, true);
    }

    // ── 시퀀스 시작 ─────────────────────────────────────────
    IntroWidget->StartIntroSequence();
}

void ANBCGameMode::HandleGameStartRequested()
{
    APlayerController* PC = GetWorld()->GetFirstPlayerController();
    if (PC)
    {
        PC->bShowMouseCursor = false;

        FInputModeGameOnly InputMode;
        PC->SetInputMode(InputMode);
    }

    // 일시정지 해제 (된 적 없음)
    if (bPauseDuringIntro)
    {
        UGameplayStatics::SetGamePaused(this, false);
    }

    // 위젯 제거
    if (IntroWidget)
    {
        IntroWidget->RemoveFromParent();
        IntroWidget = nullptr;
    }
}