// Copyright © 2026 YuChangNian. All Rights Reserved.

#include "GASProject/FunctionLibrary/YCNFunctionLibrary.h"
#include "GASProject/Settings/YCNDeveloperSettings.h"
#include "GASProject/UI/Widget/Entry/ListData/YCNListData_Base.h"

TSoftClassPtr<UYCNWidget_ActivatableWidgetBase> UYCNFunctionLibrary::GetWidgetByTag(FGameplayTag InWidgetTag)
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

TSubclassOf<UYCNWidget_EntryBase> UYCNFunctionLibrary::FindWidgetByData(const UYCNListData_Base* InData)
{
	if (!IsValid(InData)) return nullptr;
	
	const UYCNDeveloperSettings* Settings = GetDefault<UYCNDeveloperSettings>();
	return Settings->ListDataWidgetList.FindRef(InData->GetClass());
}
