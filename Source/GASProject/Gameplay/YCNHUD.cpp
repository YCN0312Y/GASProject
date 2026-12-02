// Copyright © 2026 YuChangNian. All Rights Reserved.

#include "GASProject/Gameplay/YCNHUD.h"
#include "YCNPlayerController.h"
#include "GASProject/FunctionLibrary/YCNFunctionLibrary.h"
#include "GASProject/Subsystem/YCNWidgetManagerSubsystem.h"
#include "GASProject/UI/Widget/YCNWidget_MainStack.h"
#include "GASProject/UI/WidgetController/YCNWidgetController_Overlay.h"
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
	if (!MainStackClass || !ControllerOverlayClass)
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
	UYCNWidgetController_Overlay* ValidedOverlay = GetControllerOverlay(Params);

	if (UYCNWidgetManagerSubsystem* WidgetManager = UYCNWidgetManagerSubsystem::Get(this))
	{
		WidgetManager->SetOwningMainStack(MainStackWidget);
		
		TSoftClassPtr<UYCNWidget_ActivatableWidgetBase> FoundWidget = UYCNFunctionLibrary::GetWidgetByTag(FGameplayTag(YCNGameplayTags::YCN_Widget_HUD));
		WidgetManager->PushSoftWidget(FGameplayTag(YCNGameplayTags::YCN_WidgetStack_HUD), FoundWidget, ValidedOverlay);
	}
}

UYCNWidgetController_Overlay* AYCNHUD::GetControllerOverlay(const FWidgetControllerParams& WCParams)
{
	if (!IsValid(ControllerOverlay))
	{
		ControllerOverlay = NewObject<UYCNWidgetController_Overlay>(this, ControllerOverlayClass);
		ControllerOverlay->SetWidgetControllerParams(WCParams);
		ControllerOverlay->BindCallbacksToDependencies();
	}
	return ControllerOverlay.Get();
}
