// Copyright © 2026 YuChangNian. All Rights Reserved.

#include "GASProject/Subsystem/YCNWidgetManagerSubsystem.h"

#include "Engine/AssetManager.h"
#include "GASProject/UI/Widget/YCNWidget_MainStack.h"
#include "GASProject/UI/Widget/YCNWidget_ActivatableWidgetBase.h"
#include "GASProject/UI/Widget/Message/YCNWidget_Message.h"
#include "Widgets/CommonActivatableWidgetContainer.h"
#include "GASProject/UI/WidgetController/YCNWidget_Controller.h"
#include "GASProject/UI/WidgetController/YCNWidgetController_Overlay.h"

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

void UYCNWidgetManagerSubsystem::PushSoftWidget(UPARAM(meta = (Categories = "YCN.WidgetStack")) FGameplayTag InStackTag, TSoftClassPtr<UYCNWidget_ActivatableWidgetBase> InPushWidget, UObject* InWidgetController)
{
	if (!IsValid(OwningMainStack) || InPushWidget.IsNull()) return;

	UAssetManager::GetStreamableManager().RequestAsyncLoad(
		InPushWidget.ToSoftObjectPath(),
		FStreamableDelegate::CreateWeakLambda(this, [this, InStackTag, InPushWidget, InWidgetController]()
		{
			UClass* LoadedWidgetClass = InPushWidget.Get();
			if (!LoadedWidgetClass) return;
			
			if (UCommonActivatableWidgetStack* Stack = OwningMainStack->GetStackByTag(InStackTag); IsValid(Stack))
			{
				Stack->AddWidget<UYCNWidget_ActivatableWidgetBase>(
					LoadedWidgetClass,
					[&InWidgetController](UYCNWidget_ActivatableWidgetBase& Widget)
					{
						Widget.SetWidgetController(InWidgetController);

						if (UYCNWidget_Controller* WidgetController = Cast<UYCNWidget_Controller>(InWidgetController))
						{
							WidgetController->BroadcastInitialValues();
						}
					});
			}
		}));
}

void UYCNWidgetManagerSubsystem::PushMessageWidget(UPARAM(meta = (Categories = "YCN.WidgetStack")) FGameplayTag InStackTag, 
	TSoftClassPtr<UYCNWidget_ActivatableWidgetBase>InPushWidget, TSoftObjectPtr<UTexture2D>InImage, const FText& InMessage, UObject* InWidgetController)
{
	if (!IsValid(OwningMainStack) || InPushWidget.IsNull()) return;

	UAssetManager::GetStreamableManager().RequestAsyncLoad(
		InPushWidget.ToSoftObjectPath(),
		FStreamableDelegate::CreateWeakLambda(this, [this, InStackTag, InPushWidget, InWidgetController, InImage, InMessage]()
			{
				UClass* LoadedWidgetClass = InPushWidget.Get();
				if (!LoadedWidgetClass) return;

				if (UCommonActivatableWidgetStack* Stack = OwningMainStack->GetStackByTag(InStackTag); IsValid(Stack))
				{
					UYCNWidget_Message* NewMessage = Stack->AddWidget<UYCNWidget_Message>(
						LoadedWidgetClass,
						[&InWidgetController, InImage, InMessage](UYCNWidget_Message& Widget)
						{
							Widget.SetWidgetController(InWidgetController);
							Widget.InitMessageData(InImage, InMessage);

							if (UYCNWidget_Controller* Controller = Cast<UYCNWidget_Controller>(InWidgetController))
							{
								Controller->BroadcastInitialValues();
							}
						});

					if (!NewMessage) return;

					const TArray<UCommonActivatableWidget*> Widgets = Stack->GetWidgetList();
					for (UCommonActivatableWidget* Widget : Widgets)
					{
						if (Widget != NewMessage && IsValid(Widget) && Widget->IsA<UYCNWidget_Message>())
						{
							Stack->RemoveWidget(*Widget);
						}
					}
				}
			}));
}