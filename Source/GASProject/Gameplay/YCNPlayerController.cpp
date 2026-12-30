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
    //鼠标右键按下
    if (InInputTag.MatchesTagExact(YCNGameplayTags::YCN_Input_RightMouseButton))
    {
        bAutoRunning = false;

        FollowTime = 0.f;
        return;
    }
    //鼠标左键按下
    if (InInputTag.MatchesTagExact(YCNGameplayTags::YCN_Input_LeftMouseButton))
    {
        //停止之前的自动寻路
        bAutoRunning = false;

        UYCNAbilitySystemComponent* ASC = GetYCNASC();

        if (IsValid(ASC))
        {
            //激活左键绑定的技能
            ASC->AbilityInputTagHeld(InInputTag);
        }
    }
}

void AYCNPlayerController::AbilityInputTagReleased(FGameplayTag InInputTag)
{
    //除了右键以外，其他按键交给ASC处理
    if (!InInputTag.MatchesTagExact(YCNGameplayTags::YCN_Input_RightMouseButton))
    {
        UYCNAbilitySystemComponent* ASC = GetYCNASC();

        if (IsValid(ASC))
        {
            ASC->AbilityInputTagReleased(InInputTag);
        }
        return;
    }

	//判断是否为短按
	const bool bShortPress = FollowTime <= ShortPressThreshpld;

	//重置按下时间
	FollowTime = 0.f;

	//长按松开后不进行自动寻路
	if (!bShortPress) return;

	APawn* ControlledPawn = GetPawn();

	FHitResult HitResult;

	//获取鼠标松开时的位置
	if (!ControlledPawn || !GetHitResultUnderCursor(ECC_Visibility, false, HitResult)) return;
	
	//查找导航路径
    UNavigationPath* NavPath = UNavigationSystemV1::FindPathToLocationSynchronously(this, ControlledPawn->GetActorLocation(), HitResult.ImpactPoint);

	//判断路径是否有效
	if (!IsValid(NavPath) || NavPath->PathPoints.Num() < 2) return;
	
	//清空之前的样条线路径
	Spline->ClearSplinePoints(false);

	//添加新的路径点
	for (const FVector& PointLocation : NavPath->PathPoints)
	{
        Spline->AddSplinePoint(PointLocation, ESplineCoordinateSpace::World, false);
	}

	//更新样条线
	Spline->UpdateSpline();
	//缓存最终目标位置
	CachedDestination = NavPath->PathPoints.Last();
	//开启自动寻路
	bAutoRunning = true;
}

void AYCNPlayerController::AbilityInputTagHeld(FGameplayTag InInputTag)
{
    //左键已经在Pressed中处理，避免长按时连续释放火球
    if (InInputTag.MatchesTagExact(YCNGameplayTags::YCN_Input_LeftMouseButton)) return;
    
    //其他技能按键正常交给ASC处理
    if (!InInputTag.MatchesTagExact(YCNGameplayTags::YCN_Input_RightMouseButton))
    {
        UYCNAbilitySystemComponent* ASC = GetYCNASC();

        if (IsValid(ASC))
        {
            ASC->AbilityInputTagHeld(InInputTag);
        }
        return;
    }

    //以下为右键持续移动逻辑
    if (!GetWorld()) return;

    FollowTime += GetWorld()->GetDeltaSeconds();

    APawn* ControlledPawn = GetPawn();

    FHitResult HitResult;

    if (ControlledPawn && GetHitResultUnderCursor(ECC_Visibility, false, HitResult))
    {
        //计算角色到鼠标位置的方向
        const FVector WorldDirection = (HitResult.ImpactPoint - ControlledPawn->GetActorLocation()).GetSafeNormal2D();
        //持续移动
        ControlledPawn->AddMovementInput(WorldDirection);
    }
}
