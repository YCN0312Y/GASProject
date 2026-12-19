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

	TWeakObjectPtr<UObject>WeakWidgetData = InWidgetData;

	UAssetManager::GetStreamableManager().RequestAsyncLoad(
		InPushWidget.ToSoftObjectPath(),
		FStreamableDelegate::CreateWeakLambda(this, [this, InStackTag, InPushWidget, WeakWidgetData]()
		{
			if (!IsValid(OwningMainStack))return;

			UClass* LoadedWidgetClass = InPushWidget.Get();
			if (!LoadedWidgetClass) return;
			
			if (UCommonActivatableWidgetStack* Stack = OwningMainStack->GetStackByTag(InStackTag); IsValid(Stack))
			{
				UObject* ValidWidgetData = WeakWidgetData.Get();

				Stack->AddWidget<UYCNWidget_ActivatableWidgetBase>(
					LoadedWidgetClass,
					[&ValidWidgetData](UYCNWidget_ActivatableWidgetBase& Widget)
					{
						Widget.SetWidgetData(ValidWidgetData);

						if (UYCNWidgetData_Base* WidgetData = Cast<UYCNWidgetData_Base>(ValidWidgetData))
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
	if (!IsValid(OwningMainStack) || InPushWidget.IsNull() || InImage.IsNull()) return;

	TArray<FSoftObjectPath> AssetsToLoad;
	AssetsToLoad.Add(InPushWidget.ToSoftObjectPath());
	AssetsToLoad.Add(InImage.ToSoftObjectPath());

	TWeakObjectPtr<UObject> WeakWidgetData = InWidgetData;

	UAssetManager::GetStreamableManager().RequestAsyncLoad(
		AssetsToLoad,
		FStreamableDelegate::CreateWeakLambda(this, [this, InStackTag, InPushWidget, WeakWidgetData, InImage, InMessage]()
			{
				if (!IsValid(OwningMainStack)) return;

				UClass* LoadedWidgetClass = InPushWidget.Get();
				if (!LoadedWidgetClass || !LoadedWidgetClass->IsChildOf<UYCNWidget_Message>()) return;

				if (UCommonActivatableWidgetStack* Stack = OwningMainStack->GetStackByTag(InStackTag); IsValid(Stack))
				{
					UObject* ValidWidgetData = WeakWidgetData.Get();

					UYCNWidget_Message* NewMessage = Stack->AddWidget<UYCNWidget_Message>(
						LoadedWidgetClass,
						[ValidWidgetData, &InImage, &InMessage](UYCNWidget_Message& Widget)
						{
							if (ValidWidgetData)
							{
								Widget.SetWidgetData(ValidWidgetData);
							}

							Widget.InitMessageData(InImage, InMessage);

							if (UYCNWidgetData_Base* WidgetData = Cast<UYCNWidgetData_Base>(ValidWidgetData))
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
			}),
		FStreamableManager::AsyncLoadHighPriority
	);
}