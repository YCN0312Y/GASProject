// Copyright © 2026 YuChangNian. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "CommonUserWidget.h"
#include "GameplayTagContainer.h"
#include "YCNWidget_MainStack.generated.h"

class AYCNPlayerController;
class UCommonActivatableWidgetStack;
struct FGameplayTag;

UCLASS(Abstract, BlueprintType, meta = (DisableNativeTick))
class GASPROJECT_API UYCNWidget_MainStack : public UCommonUserWidget
{
	GENERATED_BODY()

private:
	UPROPERTY(Transient)
	TMap<FGameplayTag, UCommonActivatableWidgetStack*>StackList;

private:
	UFUNCTION(BlueprintCallable, Category = "YCN|MainStack")
	void AddStackList(UPARAM(meta = (Categories = "YCN.WidgetStack")) FGameplayTag InStackTag, UCommonActivatableWidgetStack* InWidgetStack);
public:
	UCommonActivatableWidgetStack* GetStackByTag(const FGameplayTag& InStackTag);
};
