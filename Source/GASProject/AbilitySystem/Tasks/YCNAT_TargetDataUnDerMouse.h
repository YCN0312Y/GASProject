// Copyright © 2026 YuChangNian. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Abilities/Tasks/AbilityTask.h"
#include "YCNAT_TargetDataUnDerMouse.generated.h"

class UGameplayAbility;

UCLASS()
class GASPROJECT_API UYCNAT_TargetDataUnDerMouse : public UAbilityTask
{
	GENERATED_BODY()
	
private:
	virtual void Activate()override;

public:
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnMouseTargetDataDelegate, const FGameplayAbilityTargetDataHandle&, Data);

	UPROPERTY(BlueprintAssignable)
	FOnMouseTargetDataDelegate ValueData;

private:
	//发送鼠标数据
	void SendMouseCursorData();

	void HandleAbilityTargetDataSetDelegate(const FGameplayAbilityTargetDataHandle& DataHandle, FGameplayTag ActivationTag);
public:
	UFUNCTION(BlueprintCallable, Category = "YCN|Ability Task", meta = (DisplayName = "TargetDataUnDerMouse", HidePin = "OwningAbility", DefaultToSelf = "OwningAbility", BlueprintInternalUseOnly = "true"))
	static UYCNAT_TargetDataUnDerMouse* CreateTargetDataUnderMouse(UGameplayAbility* OwningAbility);
};
