// Copyright © 2026 YuChangNian. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DeveloperSettings.h"
#include "GameplayTagContainer.h"
#include "YCNDeveloperSettings.generated.h"

class UYCNWidget_ActivatableWidgetBase;
class UYCNWidget_MainStack;

UCLASS(Config = Game, defaultconfig, meta = (DisplayName = "YCN GAS Settings"))
class GASPROJECT_API UYCNDeveloperSettings : public UDeveloperSettings
{
	GENERATED_BODY()
public:
	//HUD控件软引用
	UPROPERTY(Config, EditAnywhere, Category = "Widget", meta = (ForceInlineRow, Categories = "YCN.Widget"))
	TMap<FGameplayTag, TSoftClassPtr<UYCNWidget_ActivatableWidgetBase>>HUDWidgetSoftReference;

	//Menu控件软引用
	UPROPERTY(Config, EditAnywhere, Category = "Widget", meta = (ForceInlineRow, Categories = "YCN.Widget"))
	TMap<FGameplayTag, TSoftClassPtr<UYCNWidget_ActivatableWidgetBase>>MenuWidgetSoftReference;

	//Modal控件软引用
	UPROPERTY(Config, EditAnywhere, Category = "Widget", meta = (ForceInlineRow, Categories = "YCN.Widget"))
	TMap<FGameplayTag, TSoftClassPtr<UYCNWidget_ActivatableWidgetBase>>ModalWidgetSoftReference;
};
