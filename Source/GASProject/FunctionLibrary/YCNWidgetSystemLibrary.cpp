// Copyright © 2026 YuChangNian. All Rights Reserved.

#include "FunctionLibrary/YCNWidgetSystemLibrary.h"
#include "Settings/YCNDeveloperSettings.h"
#include "UI/Widget/Entry/ListData/YCNListData_Base.h"
#include "Kismet/GameplayStatics.h"
#include "Gameplay/YCNHUD.h"
#include "Gameplay/YCNPlayerState.h"
#include "Gameplay/YCNPlayerController.h"
#include "UI/WidgetData/YCNWidgetData_HUD.h"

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
	return Settings->ListDataWidgetList.FindRef(InData->GetClass());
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
