#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "InputActionValue.h"
#include "MainCharacter.generated.h"

UCLASS()
class NBCTP_API AMainCharacter : public ACharacter
{
    GENERATED_BODY()

public:
    AMainCharacter();

public:
    UFUNCTION(BlueprintCallable, Category = "Movement")
    void SetMovementSpeed(float NewSpeed);

    UFUNCTION(BlueprintCallable, Category = "Movement")
    void ResetMovementSpeed();

    void Interact();

    UFUNCTION()
    void ToggleCrouch();

    bool bIsCrouching = false;

    UPROPERTY(EditAnywhere, Category = "Interaction")
    float TraceDistance = 300.f;


protected:
    virtual void BeginPlay() override;
    virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
    class UInputMappingContext* DefaultContext;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
    class UInputAction* MoveAction;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
    class UInputAction* LookAction;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
    class UInputAction* CrouchAction;

    //test/
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
    class UInputAction* InteractAction;

protected:
    UPROPERTY(VisibleAnywhere, Category = "Camera")
    class USpringArmComponent* SpringArmComp;

    UPROPERTY(VisibleAnywhere, Category = "Camera")
    class UCameraComponent* CameraComp;

    void Move(const FInputActionValue& Value);
    void Look(const FInputActionValue& Value);

private:
    float DefaultWalkSpeed = 600.f;
};
