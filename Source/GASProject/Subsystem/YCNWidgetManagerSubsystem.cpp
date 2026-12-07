// Copyright © 2026 YuChangNian. All Rights Reserved.

#include "GASProject/Subsystem/YCNWidgetManagerSubsystem.h"

#include "Engine/AssetManager.h"
#include "GASProject/UI/Widget/YCNWidget_MainStack.h"
#include "GASProject/UI/Widget/YCNWidget_ActivatableWidgetBase.h"
#include "GASProject/UI/Widget/Message/YCNWidget_Message.h"
#include "Widgets/CommonActivatableWidgetContainer.h"
#include "GASProject/UI/WidgetData/YCNWidgetData_Base.h"
#include "GASProject/UI/WidgetData/YCNWidgetData_HUD.h"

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

void UYCNWidgetManagerSubsystem::PushSoftWidget(UPARAM(meta = (Categories = "YCN.WidgetStack")) FGameplayTag InStackTag, 
	TSoftClassPtr<UYCNWidget_ActivatableWidgetBase> InPushWidget, UObject* InWidgetData)
{
	if (!IsValid(OwningMainStack) || InPushWidget.IsNull()) return;

	UAssetManager::GetStreamableManager().RequestAsyncLoad(
		InPushWidget.ToSoftObjectPath(),
		FStreamableDelegate::CreateWeakLambda(this, [this, InStackTag, InPushWidget, InWidgetData]()
		{
			UClass* LoadedWidgetClass = InPushWidget.Get();
			if (!LoadedWidgetClass) return;
			
			if (UCommonActivatableWidgetStack* Stack = OwningMainStack->GetStackByTag(InStackTag); IsValid(Stack))
			{
				Stack->AddWidget<UYCNWidget_ActivatableWidgetBase>(
					LoadedWidgetClass,
					[&InWidgetData](UYCNWidget_ActivatableWidgetBase& Widget)
					{
						Widget.SetWidgetData(InWidgetData);

						if (UYCNWidgetData_Base* WidgetData = Cast<UYCNWidgetData_Base>(InWidgetData))
						{
							WidgetData->BroadcastInitialValues();
						}
					});
			}
		}));
}

void UYCNWidgetManagerSubsystem::PushMessageWidget(UPARAM(meta = (Categories = "YCN.WidgetStack")) FGameplayTag InStackTag, 
	TSoftClassPtr<UYCNWidget_ActivatableWidgetBase>InPushWidget, TSoftObjectPtr<UTexture2D>InImage, const FText& InMessage, UObject* InWidgetData)
{
	if (!IsValid(OwningMainStack) || InPushWidget.IsNull()) return;

	UAssetManager::GetStreamableManager().RequestAsyncLoad(
		InPushWidget.ToSoftObjectPath(),
		FStreamableDelegate::CreateWeakLambda(this, [this, InStackTag, InPushWidget, InWidgetData, InImage, InMessage]()
			{
				UClass* LoadedWidgetClass = InPushWidget.Get();
				if (!LoadedWidgetClass) return;

				if (UCommonActivatableWidgetStack* Stack = OwningMainStack->GetStackByTag(InStackTag); IsValid(Stack))
				{
					UYCNWidget_Message* NewMessage = Stack->AddWidget<UYCNWidget_Message>(
						LoadedWidgetClass,
						[&InWidgetData, InImage, InMessage](UYCNWidget_Message& Widget)
						{
							Widget.SetWidgetData(InWidgetData);
							Widget.InitMessageData(InImage, InMessage);

							if (UYCNWidgetData_Base* WidgetData = Cast<UYCNWidgetData_Base>(InWidgetData))
							{
								WidgetData->BroadcastInitialValues();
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