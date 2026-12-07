// Copyright © 2026 YuChangNian. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "YCNFunctionLibrary.generated.h"

struct FGameplayTag;

class UYCNWidget_ActivatableWidgetBase;
class UYCNWidget_Attributes;
class UYCNListData_Base;

UCLASS()
class GASPROJECT_API UYCNFunctionLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintPure, Category = "YCN|Function Library")
	static TSoftClassPtr<UYCNWidget_ActivatableWidgetBase>GetWidgetByTag(UPARAM(meta = (Categories = "YCN.Widget")) FGameplayTag InWidgetTag);

	UFUNCTION(BlueprintCallable, Category = "YCN|Function Library")
	static TSubclassOf<UYCNWidget_EntryBase>FindWidgetByData(const UYCNListData_Base* InData);
};
