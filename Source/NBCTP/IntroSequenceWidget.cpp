// IntroSequenceWidget.cpp

#include "IntroSequenceWidget.h"

#include "Components/Image.h"
#include "Components/TextBlock.h"
#include "Components/Button.h"
#include "Kismet/KismetMathLibrary.h"

//  라이프사이클

void UIntroSequenceWidget::NativeConstruct()
{
    Super::NativeConstruct();

    if (StartButton)
        StartButton->OnClicked.AddDynamic(this, &UIntroSequenceWidget::HandleStartClicked);

    InitHide();
}

void UIntroSequenceWidget::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
    Super::NativeTick(MyGeometry, InDeltaTime);

    if (!bStarted) return;

    // 페이드 전환 중이면 다른 업데이트 중단
    if (bFadingOut || bFadingIn)
    {
        TickFade(InDeltaTime);
        return;
    }

    switch (CurrentPhase)
    {
    case EIntroPhase::Phase_Letter:    TickLetterPhase(InDeltaTime);    break;
    case EIntroPhase::Phase_Character: TickCharacterPhase(InDeltaTime); break;
    case EIntroPhase::Phase_Title:     TickTitlePhase(InDeltaTime);     break;
    default: break;
    }
}

//  공개 함수

void UIntroSequenceWidget::StartIntroSequence()
{
    if (bStarted) return;
    bStarted = true;

    InitHide();
    EnterPhase(EIntroPhase::Phase_Letter);
}

void UIntroSequenceWidget::SkipCurrentPhase()
{
    if (!bStarted || bFadingOut || bFadingIn) return;

    switch (CurrentPhase)
    {
    case EIntroPhase::Phase_Letter:
        BeginFadeTo(EIntroPhase::Phase_Character);
        break;

    case EIntroPhase::Phase_Character:
        BeginFadeTo(EIntroPhase::Phase_Title);
        break;

    case EIntroPhase::Phase_Title:
        // 타이틀 & 버튼 즉시 완성
        if (TitleText) { TitleText->SetRenderOpacity(1.f); }
        if (StartButton) { StartButton->SetVisibility(ESlateVisibility::Visible); StartButton->SetRenderOpacity(1.f); }
        bTitleAnimDone = true;
        bButtonAppeared = true;
        break;

    default: break;
    }
}

//  초기화

void UIntroSequenceWidget::InitHide()
{
    // DimOverlay – 완전 투명에서 시작 (서서히 등장)
    if (DimOverlay)
    {
        DimOverlay->SetVisibility(ESlateVisibility::Visible);
        DimOverlay->SetColorAndOpacity(FLinearColor(0.f, 0.f, 0.f, 0.f));
    }

    // 편지 – 숨김
    if (LetterImage)
    {
        LetterImage->SetVisibility(ESlateVisibility::Visible);
        LetterImage->SetRenderOpacity(0.f);
    }
    if (LetterBodyText)
    {
        LetterBodyText->SetVisibility(ESlateVisibility::Collapsed);
    }

    // 자막 – 숨김
    if (SubtitleText)
    {
        SubtitleText->SetVisibility(ESlateVisibility::Visible);
        SubtitleText->SetRenderOpacity(0.f);
        SubtitleText->SetText(FText::GetEmpty());
    }

    // 타이틀 – 숨김
    if (TitleText)
    {
        TitleText->SetVisibility(ESlateVisibility::Collapsed);
        TitleText->SetRenderOpacity(0.f);
        TitleText->SetText(GameTitleText);
    }

    // 시작 버튼 – 숨김
    if (StartButton)
    {
        StartButton->SetVisibility(ESlateVisibility::Collapsed);
        StartButton->SetRenderOpacity(0.f);
    }
    if (StartButtonText)
    {
        StartButtonText->SetText(StartButtonLabel);
    }

    // FadeOverlay – 처음엔 완전 불투명 (검정), 페이드인으로 열릴 것
    SetFadeAlpha(1.f);

    // 상태 초기화
    PhaseTimer = 0.f;
    FadeTimer = 0.f;
    DimFadeTimer = 0.f;
    bDimFadeDone = false;
    LetterFadeTimer = 0.f;
    bLetterVisible = false;
    SubtitleIndex = 0;
    SubtitleHoldTimer = 0.f;
    SubtitleFadeTimer = 0.f;
    bSubtitleFadingIn = false;
    bAllSubtitlesDone = false;
    TitleAnimTimer = 0.f;
    bTitleAnimDone = false;
    ButtonDelayTimer = 0.f;
    bButtonAppeared = false;
    ButtonFadeTimer = 0.f;
}

//  페이즈 진입

void UIntroSequenceWidget::EnterPhase(EIntroPhase Phase)
{
    CurrentPhase = Phase;
    PhaseTimer = 0.f;

    // 페이드인으로 새 페이즈 열기
    bFadingIn = true;
    bFadingOut = false;
    FadeTimer = 0.f;

    switch (Phase)
    {
    case EIntroPhase::Phase_Letter:
        // DimOverlay & 편지 & 자막은 TickLetterPhase에서 서서히 등장
        DimFadeTimer = 0.f;
        bDimFadeDone = false;
        LetterFadeTimer = 0.f;
        bLetterVisible = false;
        SubtitleIndex = 0;
        SubtitleHoldTimer = SubtitleLineInterval; // 첫 줄 즉시 표시
        bAllSubtitlesDone = false;
        break;

    case EIntroPhase::Phase_Character:
        OnCharacterPhaseBegin();
        break;

    case EIntroPhase::Phase_Title:
        OnTitlePhaseBegin();
        break;

    default: break;
    }
}

void UIntroSequenceWidget::BeginFadeTo(EIntroPhase Next)
{
    PendingPhase = Next;
    bFadingOut = true;
    bFadingIn = false;
    FadeTimer = 0.f;
}

//  페이드 틱

void UIntroSequenceWidget::TickFade(float Dt)
{
    FadeTimer += Dt;
    float T = FMath::Clamp(FadeTimer / FadeDuration, 0.f, 1.f);

    if (bFadingOut)
    {
        SetFadeAlpha(T);
        if (FadeTimer >= FadeDuration)
        {
            bFadingOut = false;
            FadeTimer = 0.f;
            EnterPhase(PendingPhase);   // ← 페이드 완료 후 다음 페이즈 진입
        }
    }
    else if (bFadingIn)
    {
        SetFadeAlpha(1.f - T);
        if (FadeTimer >= FadeDuration)
        {
            bFadingIn = false;
            FadeTimer = 0.f;
            SetFadeAlpha(0.f);
        }
    }
}

//  편지 페이즈 틱

void UIntroSequenceWidget::TickLetterPhase(float Dt)
{
    PhaseTimer += Dt;

    TickDimOverlay(Dt);   // DimOverlay 서서히 어둡게
    TickLetterFade(Dt);   // 편지 페이드인
    TickSubtitle(Dt);     // 자막 줄 전환

    // 종료 조건: 최소 시간 경과 AND 자막 완료
    bool bTimeUp = PhaseTimer >= LetterPhaseDuration;
    bool bSubsDone = bAllSubtitlesDone && (SubtitleHoldTimer >= SubtitleLineInterval);

    if (bTimeUp || bSubsDone)
    {
        PhaseTimer = 0.f;
        BeginFadeTo(EIntroPhase::Phase_Character);
    }
}

// DimOverlay를 서서히 DimOverlayTargetAlpha까지 올림
void UIntroSequenceWidget::TickDimOverlay(float Dt)
{
    if (bDimFadeDone || !DimOverlay) return;

    DimFadeTimer += Dt;
    float T = FMath::Clamp(DimFadeTimer / 1.5f, 0.f, 1.f);   // 1.5초에 걸쳐 등장
    float A = FMath::Lerp(0.f, DimOverlayTargetAlpha, T);
    DimOverlay->SetColorAndOpacity(FLinearColor(0.f, 0.f, 0.f, A));

    if (T >= 1.f) bDimFadeDone = true;
}

// 편지 이미지 페이드인
void UIntroSequenceWidget::TickLetterFade(float Dt)
{
    if (bLetterVisible || !LetterImage) return;

    LetterFadeTimer += Dt;
    float T = FMath::Clamp(LetterFadeTimer / LetterFadeInDuration, 0.f, 1.f);
    LetterImage->SetRenderOpacity(T);

    if (T >= 1.f)
    {
        bLetterVisible = true;

        // 편지 본문 텍스트 표시 (있을 경우)
        if (LetterBodyText)
            LetterBodyText->SetVisibility(ESlateVisibility::Visible);
    }
}

// 자막 줄 순차 표시
void UIntroSequenceWidget::TickSubtitle(float Dt)
{
    if (bAllSubtitlesDone || SubtitleLines.Num() == 0) return;

    // 페이드인 진행 중
    if (bSubtitleFadingIn)
    {
        SubtitleFadeTimer += Dt;
        float T = FMath::Clamp(SubtitleFadeTimer / SubtitleFadeDuration, 0.f, 1.f);
        if (SubtitleText) SubtitleText->SetRenderOpacity(T);

        if (T >= 1.f)
        {
            bSubtitleFadingIn = false;
            SubtitleFadeTimer = 0.f;
            SubtitleHoldTimer = 0.f;
        }
        return;
    }

    // 현재 줄 유지 시간 카운트
    SubtitleHoldTimer += Dt;
    if (SubtitleHoldTimer >= SubtitleLineInterval)
    {
        SubtitleHoldTimer = 0.f;
        PushNextSubtitle();
    }
}

void UIntroSequenceWidget::PushNextSubtitle()
{
    if (SubtitleIndex >= SubtitleLines.Num())
    {
        bAllSubtitlesDone = true;
        if (SubtitleText) SubtitleText->SetRenderOpacity(0.f);
        return;
    }

    if (SubtitleText)
    {
        SubtitleText->SetText(SubtitleLines[SubtitleIndex]);
        SubtitleText->SetRenderOpacity(0.f);
    }

    bSubtitleFadingIn = true;
    SubtitleFadeTimer = 0.f;
    ++SubtitleIndex;
}

//  캐릭터 페이즈 틱

void UIntroSequenceWidget::TickCharacterPhase(float Dt)
{
    PhaseTimer += Dt;

    /*
     * 이 페이즈에서 UI는 거의 할 일이 없습니다.
     * 실제 연출(카메라 백뷰 전환, 편지 집어넣기 몽타주)은
     * OnCharacterPhaseBegin 블루프린트 이벤트에서 처리합니다.
     *
     * 필요하다면 여기서 HUD를 숨기거나
     * 자막을 이어서 보여주는 등의 추가 UI 처리를 넣으세요.
     */

    if (PhaseTimer >= CharacterPhaseDuration)
    {
        PhaseTimer = 0.f;
        BeginFadeTo(EIntroPhase::Phase_Title);
    }
}

//  타이틀 페이즈 틱

void UIntroSequenceWidget::TickTitlePhase(float Dt)
{
    // 1단계: 타이틀 슬라이드업 + 페이드인
    if (!bTitleAnimDone)
    {
        TitleAnimTimer += Dt;
        float T = FMath::Clamp(TitleAnimTimer / TitleSlideDuration, 0.f, 1.f);

        // EaseOut 적용으로 자연스러운 감속
        float TEased = FMath::InterpEaseOut(0.f, 1.f, T, 2.f);

        if (TitleText)
        {
            TitleText->SetRenderOpacity(TEased);

            FWidgetTransform Transform;
            Transform.Translation = FVector2D(0.f, FMath::Lerp(TitleSlideOffset, 0.f, TEased));
            TitleText->SetRenderTransform(Transform);
        }

        if (T >= 1.f)
        {
            bTitleAnimDone = true;
            TitleAnimTimer = 0.f;
            ButtonDelayTimer = 0.f;
        }
        return;
    }

    // 2단계: 딜레이 후 버튼 등장
    if (!bButtonAppeared)
    {
        ButtonDelayTimer += Dt;
        if (ButtonDelayTimer >= ButtonAppearDelay)
        {
            bButtonAppeared = true;
            if (StartButton)
            {
                StartButton->SetVisibility(ESlateVisibility::Visible);
                StartButton->SetRenderOpacity(0.f);
            }
            ButtonFadeTimer = 0.f;
        }
        return;
    }

    // 3단계: 버튼 페이드인
    if (StartButton && StartButton->GetRenderOpacity() < 1.f)
    {
        ButtonFadeTimer += Dt;
        float A = FMath::Clamp(ButtonFadeTimer / 0.6f, 0.f, 1.f);
        StartButton->SetRenderOpacity(A);
    }
}

//  BlueprintNativeEvent 구현

void UIntroSequenceWidget::OnCharacterPhaseBegin_Implementation()
{
    /*
     * C++ 기본 구현:
     *   - 편지/자막 위젯 숨기기
     *   - DimOverlay 페이드아웃 (레벨이 다시 잘 보이도록)
     *
     * 블루프린트에서 이 이벤트를 오버라이드하여 추가로:
     *   - AnimInstance->Montage_Play(LetterInsertMontage)
     *   - PlayerController->SetViewTargetWithBlend(BackViewCamera, ...)
     * 등을 호출하세요.
     */

     // 편지·자막 숨기기
    if (LetterImage)    LetterImage->SetVisibility(ESlateVisibility::Collapsed);
    if (LetterBodyText) LetterBodyText->SetVisibility(ESlateVisibility::Collapsed);
    if (SubtitleText)   SubtitleText->SetVisibility(ESlateVisibility::Collapsed);

    // DimOverlay를 서서히 투명하게 → 레벨이 배경으로 잘 보이게
    if (DimOverlay)
        DimOverlay->SetColorAndOpacity(FLinearColor(0.f, 0.f, 0.f, 0.f));
}

void UIntroSequenceWidget::OnTitlePhaseBegin_Implementation()
{
    // 타이틀 텍스트 초기 상태 설정 (슬라이드 시작 위치)
    if (TitleText)
    {
        TitleText->SetVisibility(ESlateVisibility::Visible);
        TitleText->SetRenderOpacity(0.f);

        FWidgetTransform Transform;
        Transform.Translation = FVector2D(0.f, TitleSlideOffset);
        TitleText->SetRenderTransform(Transform);
    }

    TitleAnimTimer = 0.f;
    bTitleAnimDone = false;
    ButtonDelayTimer = 0.f;
    bButtonAppeared = false;
    ButtonFadeTimer = 0.f;
}

//  유틸리티

void UIntroSequenceWidget::SetFadeAlpha(float A)
{
    if (!FadeOverlay) return;
    FadeOverlay->SetColorAndOpacity(FLinearColor(0.f, 0.f, 0.f, FMath::Clamp(A, 0.f, 1.f)));
}

void UIntroSequenceWidget::SetWidgetAlpha(UWidget* W, float A)
{
    if (W) W->SetRenderOpacity(FMath::Clamp(A, 0.f, 1.f));
}

//  버튼 클릭

void UIntroSequenceWidget::HandleStartClicked()
{
    OnGameStartRequested.Broadcast();
}