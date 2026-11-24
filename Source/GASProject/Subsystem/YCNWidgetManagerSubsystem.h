// Copyright © 2026 YuChangNian. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "YCNWidgetManagerSubsystem.generated.h"

class UYCNWidget_ActivatableWidgetBase;
class UYCNWidget_MainStack;
class UCommonActivatableWidgetStack;

struct FGameplayTag;
/**
 * 
 */
UCLASS()
class GASPROJECT_API UYCNWidgetManagerSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	static UYCNWidgetManagerSubsystem* Get(const UObject* WorldContextObject);
	
private:
	UPROPERTY()
	TObjectPtr<UYCNWidget_MainStack>OwningMainStack;
	
public:
	//设置持有的主堆栈
	UFUNCTION(BlueprintCallable, Category = "YCN|Widget Manager Subsystem")
	void SetOwningMainStack(UYCNWidget_MainStack* InMainStack);
	
	//清除持有的主堆栈
	void ClearOwningMainStack(const UYCNWidget_MainStack* InMainStack);

	//推送控件
	UFUNCTION(BlueprintCallable, Category = "YCN|Widget Manager Subsystem")
	void PushSoftWidget(FGameplayTag InStackTag, TSoftClassPtr<UYCNWidget_ActivatableWidgetBase>InPushWidget, UObject* InWidgetController = nullptr);
};
