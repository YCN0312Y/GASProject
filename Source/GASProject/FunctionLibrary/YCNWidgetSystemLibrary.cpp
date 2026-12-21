// Copyright © 2026 YuChangNian. All Rights Reserved.

#include "FunctionLibrary/YCNWidgetSystemLibrary.h"
#include "Settings/YCNDeveloperSettings.h"
#include "UI/Widget/Entry/ListData/YCNListData_Base.h"
#include "Kismet/GameplayStatics.h"
#include "Gameplay/YCNHUD.h"
#include "Gameplay/YCNPlayerState.h"
#include "Gameplay/YCNPlayerController.h"
#include "UI/WidgetData/YCNWidgetData_HUD.h"
#include "UI/Widget/Entry/YCNWidget_EntryBase.h"

TSoftClassPtr<UYCNWidget_ActivatableWidgetBase> UYCNWidgetSystemLibrary::GetWidgetByTag(UPARAM(meta = (Categories = "YCN.Widget")) FGameplayTag InWidgetTag)
{
	const UYCNDeveloperSettings* Settings = GetDefault<UYCNDeveloperSettings>();
	if (!IsValid(Settings))return nullptr;

	if (Settings->HUDWidgetSoftReference.Contains(InWidgetTag))
	{
		return Settings->HUDWidgetSoftReference.FindRef(InWidgetTag);
	}
	if (Settings->MenuWidgetSoftReference.Contains(InWidgetTag))
	{
		return Settings->MenuWidgetSoftReference.FindRef(InWidgetTag);
	}
	if (Settings->ModalWidgetSoftReference.Contains(InWidgetTag))
	{
		return Settings->ModalWidgetSoftReference.FindRef(InWidgetTag);
	}
	return nullptr;
}

TSubclassOf<UYCNWidget_EntryBase> UYCNWidgetSystemLibrary::FindWidgetByData(const UYCNListData_Base* InData)
{
	if (!IsValid(InData)) return nullptr;
	
	const UYCNDeveloperSettings* Settings = GetDefault<UYCNDeveloperSettings>();

	//根据数据类型查找对应的控件软引用
	const TSoftClassPtr<UYCNWidget_EntryBase>* FoundWidget = Settings->ListDataWidgetList.Find(InData->GetClass());

	//未找到对应配置，或者没有配置控件类
	if (!FoundWidget || FoundWidget->IsNull()) return nullptr;

	//同步加载并返回控件类
	return FoundWidget->LoadSynchronous();
}

UYCNWidgetData_HUD* UYCNWidgetSystemLibrary::GetHUDWidgetData(const UObject* WorldContextObject)
{
	if (AYCNPlayerController* YCNPC = Cast<AYCNPlayerController>(UGameplayStatics::GetPlayerController(WorldContextObject, 0)))
	{
		if (AYCNHUD* YCNHUD = Cast<AYCNHUD>(YCNPC->GetHUD()))
		{
			AYCNPlayerState* YCNPS = YCNPC->GetPlayerState<AYCNPlayerState>();
			if (YCNPS)
			{
				//HUD参数
				const FWidgetDataParams HUDParam(YCNPC, YCNPS, YCNPS->GetAbilitySystemComponent(), YCNPS->GetAttributeSet());

				return YCNHUD->GetWidgetDataHUD(HUDParam);
			}
		}
	}

	return nullptr;
}

UYCNWidgetData_AttributeMenu* UYCNWidgetSystemLibrary::GetAttributeMenuWidgetData(const UObject* WorldContextObject)
{
	if (AYCNPlayerController* YCNPC = Cast<AYCNPlayerController>(UGameplayStatics::GetPlayerController(WorldContextObject, 0)))
	{
		if (AYCNHUD* YCNHUD = Cast<AYCNHUD>(YCNPC->GetHUD()))
		{
			AYCNPlayerState* YCNPS = YCNPC->GetPlayerState<AYCNPlayerState>();
			if (YCNPS)
			{
				//HUD参数
				const FWidgetDataParams HUDParam(YCNPC, YCNPS, YCNPS->GetAbilitySystemComponent(), YCNPS->GetAttributeSet());

				return YCNHUD->GetWidgetDataAttributeMenu(HUDParam);
			}
		}
	}

	return nullptr;
}
