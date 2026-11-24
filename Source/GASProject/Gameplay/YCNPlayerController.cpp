// Copyright © 2026 YuChangNian. All Rights Reserved.

#include "GASProject/Gameplay/YCNPlayerController.h"
#include "EnhancedInputSubsystems.h"
#include "EnhancedInputComponent.h"
#include "GameplayTagContainer.h"
#include "InputMappingContext.h"
#include "InputActionValue.h"
#include "GASProject/Interface/YCNEnemyInterface.h"

AYCNPlayerController::AYCNPlayerController()
{
	
}

void AYCNPlayerController::BeginPlay()
{
	Super::BeginPlay();

    if (!IsLocalController()) return;
    
    ULocalPlayer* LocalPlayer = GetLocalPlayer();
    if (LocalPlayer && IsValid(YCNContext))
    {
        if (UEnhancedInputLocalPlayerSubsystem* Subsystem = LocalPlayer->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>())
        {
            Subsystem->AddMappingContext(YCNContext, 0);
        }
    }
    SetShowMouseCursor(true);
    DefaultMouseCursor = EMouseCursor::Default;

    FInputModeGameAndUI InputModeData;
    InputModeData.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
    InputModeData.SetHideCursorDuringCapture(false);
    SetInputMode(InputModeData);

}

void AYCNPlayerController::SetupInputComponent()
{
    Super::SetupInputComponent();

    UEnhancedInputComponent* EnhancedInputComponent = CastChecked<UEnhancedInputComponent>(InputComponent);

    EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &AYCNPlayerController::Move);
}

void AYCNPlayerController::PlayerTick(float DeltaTime)
{
    Super::PlayerTick(DeltaTime);

    CursorTrack();
}

void AYCNPlayerController::CursorTrack()
{
    FHitResult CursorHit;
    GetHitResultUnderCursor(ECC_Visibility, false, CursorHit);
    if (!CursorHit.bBlockingHit)return;

    LastActor = ThisActor;
    ThisActor = CursorHit.GetActor();

    if (!LastActor)
    {
        if (ThisActor)
        {
            //上一个Actor无效，当前Actor有效
            ThisActor->HighLightActor();
        }
        //上一个Actor无效，当前Actor无效
    }
    else
    {
        if (ThisActor)
        {
            //上一个Actor有效，当前Actor有效
            if (LastActor != ThisActor)
            {
                //上一个Actor != 当前Actor
                LastActor->UnHighLightActor();
                ThisActor->HighLightActor();
            }
        }
        else
        {
            //上一个Actor有效，当前Actor无效
            LastActor->UnHighLightActor();
        }
    }
}

FGameplayTag AYCNPlayerController::GetStackTagByID(const FName& InStackID)const
{
    return StackTagList.FindRef(InStackID);
}

FGameplayTag AYCNPlayerController::GetWidgetTagByID(const FName& InStackID)const
{
    return WidgetTagList.FindRef(InStackID);
}

void AYCNPlayerController::Move(const FInputActionValue& InValue)
{
    const FVector2D Value = InValue.Get<FVector2D>();

    FVector ViewLocation;
    FRotator ViewRotation;
    GetPlayerViewPoint(ViewLocation, ViewRotation);
    const FRotator YawRotation(0.f, ViewRotation.Yaw, 0.f);

    const FVector ForwardDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);
    const FVector RightDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);

    if (APawn* ControllerPawn = GetPawn<APawn>())
    {
        ControllerPawn->AddMovementInput(ForwardDirection, Value.Y);
        ControllerPawn->AddMovementInput(RightDirection, Value.X);
    }
}
