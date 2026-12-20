// Copyright © 2026 YuChangNian. All Rights Reserved.

#include "Gameplay/YCNHUD.h"
#include "YCNPlayerController.h"
#include "FunctionLibrary/YCNWidgetSystemLibrary.h"
#include "Subsystem/YCNWidgetManagerSubsystem.h"
#include "UI/Widget/YCNWidget_MainStack.h"
#include "UI/WidgetData/YCNWidgetData_HUD.h"
#include "UI/WidgetData/YCNWidgetData_AttributeMenu.h"
#include "GameplayTag/YCNGameplayTags.h"

#include "YCNDebugHelpper.h"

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
	const FWidgetDataParams Params(InPC, InPS, InASC, InAS);
	UYCNWidgetData_HUD* ValidedOverlay = GetWidgetDataHUD(Params);

	if (UYCNWidgetManagerSubsystem* WidgetManager = UYCNWidgetManagerSubsystem::Get(this))
	{
		WidgetManager->SetOwningMainStack(MainStackWidget);
		
		TSoftClassPtr<UYCNWidget_ActivatableWidgetBase> FoundWidget = UYCNWidgetSystemLibrary::GetWidgetByTag(FGameplayTag(YCNGameplayTags::YCN_Widget_HUD));
		WidgetManager->PushSoftWidget(FGameplayTag(YCNGameplayTags::YCN_WidgetStack_HUD), FoundWidget, ValidedOverlay);
	}
}

UYCNWidgetData_HUD* AYCNHUD::GetWidgetDataHUD(const FWidgetDataParams& WDParams)
{
	if (!IsValid(WidgetData_HUD))
	{
		WidgetData_HUD = NewObject<UYCNWidgetData_HUD>(this, WidgetData_HUDClass);
		WidgetData_HUD->SetWidgetDataParams(WDParams);
		WidgetData_HUD->BindCallbacksToDependencies();
	}
	return WidgetData_HUD.Get();
}

UYCNWidgetData_AttributeMenu* AYCNHUD::GetWidgetDataAttributeMenu(const FWidgetDataParams& WDParams)
{
	if (!IsValid(WidgetData_AttributeMenu))
	{
		WidgetData_AttributeMenu = NewObject<UYCNWidgetData_AttributeMenu>(this, WidgetData_AttributeMenuClass);
		WidgetData_AttributeMenu->SetWidgetDataParams(WDParams);
		WidgetData_AttributeMenu->BindCallbacksToDependencies();
	}
	return WidgetData_AttributeMenu.Get();
}
