// Copyright © 2026 YuChangNian. All Rights Reserved.

#include "GASProject/Subsystem/YCNWidgetManagerSubsystem.h"

#include "Engine/AssetManager.h"
#include "GASProject/UI/Widget/YCNWidget_MainStack.h"
#include "GASProject/UI/Widget/YCNWidget_ActivatableWidgetBase.h"
#include "Widgets/CommonActivatableWidgetContainer.h"
#include "GASProject/UI/WidgetController/YCNWidget_Controller.h"

UYCNWidgetManagerSubsystem* UYCNWidgetManagerSubsystem::Get(const UObject* WorldContextObject)
{
	if (!GEngine)return nullptr;

	const UWorld* World = GEngine->GetWorldFromContextObject(WorldContextObject, EGetWorldErrorMode::ReturnNull);
	if (World)
	{
		return World->GetGameInstance()->GetSubsystem<UYCNWidgetManagerSubsystem>();
	}
	return nullptr;
}

void UYCNWidgetManagerSubsystem::SetOwningMainStack(UYCNWidget_MainStack* InMainStack)
{
	if(InMainStack)
	{
		OwningMainStack = InMainStack;
	}
}

void UYCNWidgetManagerSubsystem::ClearOwningMainStack(const UYCNWidget_MainStack* InMainStack)
{
	if (OwningMainStack.Get() == InMainStack)
	{
		OwningMainStack = nullptr;
	}
}

void UYCNWidgetManagerSubsystem::PushSoftWidget(FGameplayTag InStackTag, TSoftClassPtr<UYCNWidget_ActivatableWidgetBase> InPushWidget,UObject* InWidgetController)
{
	if (!IsValid(OwningMainStack) || InPushWidget.IsNull()) return;

	const TWeakObjectPtr<UYCNWidget_MainStack> RequestedMainStack(OwningMainStack.Get());
	const TWeakObjectPtr<UObject> WeakWidgetController(InWidgetController);

	UAssetManager::GetStreamableManager().RequestAsyncLoad(
		InPushWidget.ToSoftObjectPath(),
		FStreamableDelegate::CreateWeakLambda(this, [this, RequestedMainStack, InStackTag, InPushWidget,WeakWidgetController]()
		{
			UYCNWidget_MainStack* MainStack = RequestedMainStack.Get();
			UClass* LoadedWidgetClass = InPushWidget.Get();
			if (!MainStack || MainStack != OwningMainStack.Get() || !LoadedWidgetClass) return;
			
			if (UCommonActivatableWidgetStack* Stack = MainStack->GetStackByTag(InStackTag); IsValid(Stack))
			{
				Stack->AddWidget<UYCNWidget_ActivatableWidgetBase>(
					LoadedWidgetClass,
					[&WeakWidgetController](UYCNWidget_ActivatableWidgetBase& Widget)
					{
						UObject* Controller = WeakWidgetController.Get();
						Widget.SetWidgetController(Controller);

						if (UYCNWidget_Controller* WidgetController = Cast<UYCNWidget_Controller>(Controller))
						{
							WidgetController->BroadcastInitialValues();
						}
					});
			}
		}));
}
