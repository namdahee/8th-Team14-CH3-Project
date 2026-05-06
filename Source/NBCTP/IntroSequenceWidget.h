#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "IntroSequenceWidget.generated.h"

// ─────────────────────────────────────────────
//  인트로 단계
// ─────────────────────────────────────────────
UENUM(BlueprintType)
enum class EIntroPhase : uint8
{
    Phase_Idle      UMETA(DisplayName = "대기"),
    Phase_Letter    UMETA(DisplayName = "편지 & 자막"),
    Phase_Character UMETA(DisplayName = "캐릭터 컷씬"),
    Phase_Title     UMETA(DisplayName = "타이틀 & 시작 버튼"),
};

// ─────────────────────────────────────────────
//  델리게이트
// ─────────────────────────────────────────────
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnIntroGameStartRequested);

/**
 * UIntroSequenceWidget
 *
 * 레이어 구조 (ZOrder 낮은 순):
 *   ① 기존 레벨 렌더링  ← 배경으로 그대로 보임
 *   ② DimOverlay       ← 반투명 검정, 편지 여백 처리
 *   ③ LetterImage      ← 편지 (화면 중앙)
 *   ④ SubtitleText     ← 자막 (화면 하단)
 *   ⑤ TitleText        ← 타이틀 (Phase_Title)
 *   ⑥ StartButton      ← 시작 버튼
 *   ⑦ FadeOverlay      ← 최상단, 페이즈 전환용 검정 패널
 *
 * 사용법:
 *   AIntroGameMode::BeginPlay()에서
 *   CreateWidget → AddToViewport → StartIntroSequence() 순서로 호출.
 */
UCLASS()
class NBCTP_API UIntroSequenceWidget : public UUserWidget // YOURGAME 변경 !!
{
    GENERATED_BODY()

public:
    virtual void NativeConstruct() override;
    virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;

    // ── 외부 호출 ─────────────────────────────────────────────

    /** 인트로 시퀀스를 시작합니다. */
    UFUNCTION(BlueprintCallable, Category = "Intro")
    void StartIntroSequence();

    /** 현재 단계를 건너뜁니다 (ESC 처리 등). */
    UFUNCTION(BlueprintCallable, Category = "Intro")
    void SkipCurrentPhase();

    UFUNCTION(BlueprintPure, Category = "Intro")
    EIntroPhase GetCurrentPhase() const { return CurrentPhase; }

    // ── 델리게이트 ────────────────────────────────────────────

    /** 시작 버튼 클릭 시 발동 → GameMode에서 레벨 전환 */
    UPROPERTY(BlueprintAssignable, Category = "Intro")
    FOnIntroGameStartRequested OnGameStartRequested;

    // ────────────────────────────────────────────────────────
    //  UMG 위젯 바인딩  (이름이 반드시 아래와 일치해야 합니다)
    // ────────────────────────────────────────────────────────

    /**
     * [필수] 반투명 검정 오버레이.
     * 편지 주변 여백(기존 레벨)이 너무 밝으면 편지가 안 보이므로
     * 이 패널로 적당히 어둡게 깔아줍니다.
     * UMG Color: (0,0,0)  /  Opacity는 DimOverlayTargetAlpha 값으로 자동 설정됩니다.
     * ZOrder: DimOverlay → LetterImage → SubtitleText → TitleText → StartButton → FadeOverlay 순
     */
    UPROPERTY(meta = (BindWidget))
    class UImage* DimOverlay;

    /** [필수] 편지 이미지 (화면 중앙 배치 권장) */
    UPROPERTY(meta = (BindWidget))
    class UImage* LetterImage;

    /** [선택] 편지 본문 텍스트 (이미지 위에 겹쳐서 배치) */
    UPROPERTY(meta = (BindWidgetOptional))
    class UTextBlock* LetterBodyText;

    /** [필수] 화면 하단 자막 */
    UPROPERTY(meta = (BindWidget))
    class UTextBlock* SubtitleText;

    /** [필수] 게임 타이틀 텍스트 */
    UPROPERTY(meta = (BindWidget))
    class UTextBlock* TitleText;

    /** [필수] 게임 시작 버튼 */
    UPROPERTY(meta = (BindWidget))
    class UButton* StartButton;

    /** [선택] 시작 버튼 내부 텍스트 */
    UPROPERTY(meta = (BindWidgetOptional))
    class UTextBlock* StartButtonText;

    /**
     * [필수] 페이드 전환용 전체화면 검정 패널.
     * UMG ZOrder 최상단 배치. Color (0,0,0), SizeBox로 화면 꽉 채우기.
     */
    UPROPERTY(meta = (BindWidget))
    class UImage* FadeOverlay;

    // ── 편집 파라미터 ─────────────────────────────────────────

    /** 자막 줄 목록 (Details 패널에서 편집) */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Intro|Subtitle")
    TArray<FText> SubtitleLines;

    /** 자막 한 줄 표시 시간 (초) */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Intro|Subtitle", meta = (ClampMin = "0.5"))
    float SubtitleLineInterval = 3.0f;

    /** 자막 페이드인 시간 (초) */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Intro|Subtitle", meta = (ClampMin = "0.1"))
    float SubtitleFadeDuration = 0.5f;

    /** 편지 페이즈 최소 지속 시간 (초) */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Intro|Timing", meta = (ClampMin = "1.0"))
    float LetterPhaseDuration = 12.0f;

    /**
     * 캐릭터 컷씬 페이즈 지속 시간 (초).
     * 재생할 애니메이션 몽타주 길이와 맞추세요.
     */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Intro|Timing", meta = (ClampMin = "1.0"))
    float CharacterPhaseDuration = 4.0f;

    /** 페이드 인/아웃 시간 (초) */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Intro|Timing", meta = (ClampMin = "0.1"))
    float FadeDuration = 0.8f;

    /**
     * DimOverlay의 목표 알파값.
     * 0.0 = 완전 투명 (레벨만 보임)
     * 1.0 = 완전 불투명 (기존 방식과 동일)
     * 0.65~0.75 권장 – 레벨이 배경으로 살짝 보이면서 편지가 잘 보이는 수준
     */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Intro|Visuals",
        meta = (ClampMin = "0.0", ClampMax = "1.0"))
    float DimOverlayTargetAlpha = 0.70f;

    /** 편지 등장 페이드인 시간 (초) */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Intro|Visuals", meta = (ClampMin = "0.1"))
    float LetterFadeInDuration = 1.0f;

    /** 게임 타이틀 */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Intro|Title")
    FText GameTitleText = FText::FromString(TEXT("GAME TITLE"));

    /** 시작 버튼 레이블 */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Intro|Title")
    FText StartButtonLabel = FText::FromString(TEXT("Start Game"));

    /** 타이틀 슬라이드업 시작 Y 오프셋 (픽셀) */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Intro|Title", meta = (ClampMin = "10.0"))
    float TitleSlideOffset = 80.f;

    /** 타이틀 슬라이드업 애니메이션 시간 (초) */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Intro|Title", meta = (ClampMin = "0.1"))
    float TitleSlideDuration = 1.5f;

    /** 타이틀 완료 후 버튼 등장까지 딜레이 (초) */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Intro|Title", meta = (ClampMin = "0.0"))
    float ButtonAppearDelay = 0.5f;

protected:
    // ── 블루프린트 이벤트 ─────────────────────────────────────

    /**
     * 캐릭터 페이즈 시작 시 호출됩니다.
     * 블루프린트에서 오버라이드하여 애니메이션 몽타주 재생,
     * 카메라 전환(백뷰) 등을 구현하세요.
     */
    UFUNCTION(BlueprintNativeEvent, Category = "Intro|Events")
    void OnCharacterPhaseBegin();
    virtual void OnCharacterPhaseBegin_Implementation();

    /** 타이틀 페이즈 시작 시 호출 */
    UFUNCTION(BlueprintNativeEvent, Category = "Intro|Events")
    void OnTitlePhaseBegin();
    virtual void OnTitlePhaseBegin_Implementation();

private:
    // ── 상태 변수 ─────────────────────────────────────────────
    EIntroPhase CurrentPhase = EIntroPhase::Phase_Idle;
    EIntroPhase PendingPhase = EIntroPhase::Phase_Idle;
    float       PhaseTimer = 0.f;
    bool        bStarted = false;

    // 페이드 전환
    float FadeTimer = 0.f;
    bool  bFadingOut = false;
    bool  bFadingIn = false;

    // DimOverlay 서서히 등장
    float DimFadeTimer = 0.f;
    bool  bDimFadeDone = false;

    // 편지 페이드인
    float LetterFadeTimer = 0.f;
    bool  bLetterVisible = false;

    // 자막
    int32 SubtitleIndex = 0;
    float SubtitleHoldTimer = 0.f;   // 현재 줄 표시 누적 시간
    float SubtitleFadeTimer = 0.f;   // 페이드인 진행 시간
    bool  bSubtitleFadingIn = false;
    bool  bAllSubtitlesDone = false;

    // 타이틀
    float TitleAnimTimer = 0.f;
    bool  bTitleAnimDone = false;
    float ButtonDelayTimer = 0.f;
    bool  bButtonAppeared = false;
    float ButtonFadeTimer = 0.f;

    // ── 내부 함수 ─────────────────────────────────────────────
    void  InitHide();
    void  BeginFadeTo(EIntroPhase Next);
    void  EnterPhase(EIntroPhase Phase);
    void  SetFadeAlpha(float A);
    void  SetWidgetAlpha(class UWidget* W, float A);

    void  TickFade(float Dt);
    void  TickLetterPhase(float Dt);
    void  TickDimOverlay(float Dt);
    void  TickLetterFade(float Dt);
    void  TickSubtitle(float Dt);
    void  TickCharacterPhase(float Dt);
    void  TickTitlePhase(float Dt);

    void  PushNextSubtitle();

    UFUNCTION()
    void  HandleStartClicked();
};