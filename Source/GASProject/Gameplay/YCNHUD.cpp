// Copyright © 2026 YuChangNian. All Rights Reserved.

#include "GASProject/Gameplay/YCNHUD.h"
#include "YCNPlayerController.h"
#include "GASProject/FunctionLibrary/YCNFunctionLibrary.h"
#include "GASProject/Subsystem/YCNWidgetManagerSubsystem.h"
#include "GASProject/UI/Widget/YCNWidget_MainStack.h"
#include "GASProject/UI/WidgetData/YCNWidgetData_HUD.h"
#include "GASProject/GameplayTag/YCNGameplayTags.h"

#include "GASProject/DebugHelpper/YCNDebugHelpper.h"

void AYCNHUD::BeginPlay()
{
	Super::BeginPlay();
}

void AYCNHUD::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	if (UYCNWidgetManagerSubsystem* WidgetManager = UYCNWidgetManagerSubsystem::Get(this))
	{
		WidgetManager->ClearOwningMainStack(MainStackWidget);
	}

	if (IsValid(MainStackWidget))
	{
		MainStackWidget->RemoveFromParent();
	}
	MainStackWidget = nullptr;

	Super::EndPlay(EndPlayReason);
}

void AYCNHUD::InitPlayerUI(AYCNPlayerController* InPC, AYCNPlayerState* InPS, UAbilitySystemComponent* InASC, UAttributeSet* InAS)
{
	if (!MainStackClass || !WidgetData_HUDClass)
	{
		Debug::PrintLog(TEXT("MainStackClass或ControllerOverlayClass无效"));
		return;
	}
	AYCNPlayerController* YCNOwningPlayer = Cast<AYCNPlayerController>(GetOwningPlayerController());
	if (!IsValid(YCNOwningPlayer))
	{
		Debug::PrintLog(TEXT("YCNOwningPlayer无效"));
		return;
	}
	MainStackWidget = CreateWidget<UYCNWidget_MainStack>(GetWorld(), MainStackClass);
	if (MainStackWidget)
	{
		MainStackWidget->AddToViewport();
	}
	const FWidgetControllerParams Params(InPC, InPS, InASC, InAS);
	UYCNWidgetData_HUD* ValidedOverlay = GetControllerOverlay(Params);

	if (UYCNWidgetManagerSubsystem* WidgetManager = UYCNWidgetManagerSubsystem::Get(this))
	{
		WidgetManager->SetOwningMainStack(MainStackWidget);
		
		TSoftClassPtr<UYCNWidget_ActivatableWidgetBase> FoundWidget = UYCNFunctionLibrary::GetWidgetByTag(FGameplayTag(YCNGameplayTags::YCN_Widget_HUD));
		WidgetManager->PushSoftWidget(FGameplayTag(YCNGameplayTags::YCN_WidgetStack_HUD), FoundWidget, ValidedOverlay);
	}
}

UYCNWidgetData_HUD* AYCNHUD::GetControllerOverlay(const FWidgetControllerParams& WCParams)
{
	if (!IsValid(WidgetData_HUD))
	{
		WidgetData_HUD = NewObject<UYCNWidgetData_HUD>(this, WidgetData_HUDClass);
		WidgetData_HUD->SetWidgetControllerParams(WCParams);
		WidgetData_HUD->BindCallbacksToDependencies();
	}
	return WidgetData_HUD.Get();
}
