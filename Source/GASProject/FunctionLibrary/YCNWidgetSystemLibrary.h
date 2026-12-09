// Copyright © 2026 YuChangNian. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "YCNWidgetSystemLibrary.generated.h"

struct FGameplayTag;

class UYCNWidget_ActivatableWidgetBase;
class UYCNWidget_Attributes;
class UYCNListData_Base;
class UYCNWidgetData_HUD;
class UYCNWidgetData_AttributeMenu;

UCLASS()
class GASPROJECT_API UYCNWidgetSystemLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:
	//根据标签获取控件
	UFUNCTION(BlueprintPure, Category = "YCN|YCNWidgetSystemLibrary")
	static TSoftClassPtr<UYCNWidget_ActivatableWidgetBase>GetWidgetByTag(UPARAM(meta = (Categories = "YCN.Widget")) FGameplayTag InWidgetTag);

	//根据数据查询控件
	UFUNCTION(BlueprintCallable, Category = "YCN|YCNWidgetSystemLibrary")
	static TSubclassOf<UYCNWidget_EntryBase>FindWidgetByData(const UYCNListData_Base* InData);

	UFUNCTION(BlueprintPure, Category = "YCN|YCNWidgetSystemLibrary", meta = (WorldContext = "WorldContextObject"))
	static UYCNWidgetData_HUD* GetHUDWidgetData(const UObject* WorldContextObject);

	UFUNCTION(BlueprintPure, Category = "YCN|YCNWidgetSystemLibrary", meta = (WorldContext = "WorldContextObject"))
	static UYCNWidgetData_AttributeMenu* GetAttributeMenuWidgetData(const UObject* WorldContextObject);
};
