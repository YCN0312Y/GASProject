// Copyright © 2026 YuChangNian. All Rights Reserved.

#include "Gameplay/YCNPlayerController.h"
#include "EnhancedInputSubsystems.h"
#include "InputMappingContext.h"
#include "GameplayTagContainer.h"
#include "Interface/YCNEnemyInterface.h"
#include "Input/DataAsset/YCNInputConfigDataAsset.h"
#include "Input/Components/YCNInputComponent.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "AbilitySystem/Components/YCNAbilitySystemComponent.h"
#include "GameplayTag/YCNGameplayTags.h"
#include "Components/SplineComponent.h"
#include "NavigationSystem.h"
#include "NavigationPath.h"
#include "UI/Components/YCNWidget_DamageComponent.h"
#include "GameFramework/Character.h"

#include "YCNDebugHelpper.h"

AYCNPlayerController::AYCNPlayerController()
{
    Spline = CreateDefaultSubobject<USplineComponent>(TEXT("Spline"));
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
}

void AYCNPlayerController::SetupInputComponent()
{
    Super::SetupInputComponent();

    UYCNInputComponent* YCNInputComponent = CastChecked<UYCNInputComponent>(InputComponent);

    YCNInputComponent->BindAbilityActions(InputConfig, this, 
        &AYCNPlayerController::AbilityInputTagPressed, 
        &AYCNPlayerController::AbilityInputTagReleased, 
        &AYCNPlayerController::AbilityInputTagHeld);
}

void AYCNPlayerController::PlayerTick(float DeltaTime)
{
    Super::PlayerTick(DeltaTime);

    CursorTrack();
    Move();
}

void AYCNPlayerController::CursorTrack()
{
    GetHitResultUnderCursor(ECC_Visibility, false, CursorHit);
    if (!CursorHit.bBlockingHit)return;

    LastActor = ThisActor;
    ThisActor = CursorHit.GetActor();

    if (LastActor != ThisActor)
    {
        if (LastActor) LastActor->UnHighLightActor();
        if (ThisActor) ThisActor->HighLightActor();
    }
}

void AYCNPlayerController::Move()
{
    if (!bAutoRunning)return;

    if (APawn* ControlledPawn = GetPawn())
    {
        const FVector LocationOnSpline = Spline->FindLocationClosestToWorldLocation(ControlledPawn->GetActorLocation(), ESplineCoordinateSpace::World);
        const FVector Direction = Spline->FindDirectionClosestToWorldLocation(LocationOnSpline, ESplineCoordinateSpace::World);
        ControlledPawn->AddMovementInput(Direction);

        const float DistanceToDestination = (LocationOnSpline - CachedDestination).Length();
        if (DistanceToDestination <= AutoRunAcceptanceRedius)
        {
            bAutoRunning = false;
        }
    }
}

void AYCNPlayerController::ShowDamageNumber_Implementation(float InDamageValue, ACharacter* InTargetActor, bool bBlockedHit, bool bCriticalHit)
{
	if (!IsValid(InTargetActor) || !DamageComponentClass) return;

	// 创建伤害飘字组件
	UYCNWidget_DamageComponent* DamageComponent = NewObject<UYCNWidget_DamageComponent>(InTargetActor, DamageComponentClass);
	if (!IsValid(DamageComponent)) return;
	DamageComponent->RegisterComponent();
	DamageComponent->AttachToComponent(InTargetActor->GetRootComponent(), FAttachmentTransformRules::KeepRelativeTransform);
	DamageComponent->DetachFromComponent(FDetachmentTransformRules::KeepWorldTransform);
	DamageComponent->SetDamageText(InDamageValue, bBlockedHit, bCriticalHit);
}

UYCNAbilitySystemComponent* AYCNPlayerController::GetYCNASC()
{
    if (!IsValid(YCNAbilitySystemComponent))
    {
        YCNAbilitySystemComponent = Cast<UYCNAbilitySystemComponent>(UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(GetPawn<APawn>()));
    }
    return YCNAbilitySystemComponent;
}

void AYCNPlayerController::AbilityInputTagPressed(FGameplayTag InInputTag)
{
    if (InInputTag.MatchesTagExact(YCNGameplayTags::YCN_Input_LeftMouseButton))
    {
        bTargeting = ThisActor ? true : false;
        bAutoRunning = false;
    }
}

void AYCNPlayerController::AbilityInputTagReleased(FGameplayTag InInputTag)
{
    if (!IsValid(GetYCNASC()))return;

    if (!InInputTag.MatchesTagExact(YCNGameplayTags::YCN_Input_LeftMouseButton))
    {
        GetYCNASC()->AbilityInputTagReleased(InInputTag);
        return;
    }
    if (bTargeting)
    {
        GetYCNASC()->AbilityInputTagReleased(InInputTag);
    }
    else
    {
        if (FollowTime <= ShortPressThreshpld)
        {
            if (const APawn* ControlledPawn = GetPawn())
            {
                const FVector ControlledPawnLocation = ControlledPawn->GetActorLocation();
                if (UNavigationPath* NavPath = UNavigationSystemV1::FindPathToLocationSynchronously(this, ControlledPawnLocation, CachedDestination))
                {
                    Spline->ClearSplinePoints();
                    for (const FVector& PointLocation : NavPath->PathPoints)
                    {
                        Spline->AddSplinePoint(PointLocation, ESplineCoordinateSpace::World);
                    }
                    CachedDestination = NavPath->PathPoints[NavPath->PathPoints.Num() - 1];
                    bAutoRunning = true;
                }
            }
        }
        FollowTime = 0.f;
        bTargeting = false;
    }
}

void AYCNPlayerController::AbilityInputTagHeld(FGameplayTag InInputTag)
{
	if (!IsValid(GetYCNASC()) || !GetWorld())return;

	if (!InInputTag.MatchesTagExact(YCNGameplayTags::YCN_Input_LeftMouseButton))
	{
		GetYCNASC()->AbilityInputTagHeld(InInputTag);
		return;
	}
	if (bTargeting)
	{
		GetYCNASC()->AbilityInputTagHeld(InInputTag);
	}
	else
	{
		FollowTime += GetWorld()->GetDeltaSeconds();

		FHitResult HitResult;
		if (GetHitResultUnderCursor(ECC_Visibility, false, HitResult))
		{
			CachedDestination = HitResult.ImpactPoint;
		}
		if (APawn* ControlledPawn = GetPawn())
		{
			const FVector WorldDirection = (CachedDestination - ControlledPawn->GetActorLocation()).GetSafeNormal();
			ControlledPawn->AddMovementInput(WorldDirection);
		}
	}
}
