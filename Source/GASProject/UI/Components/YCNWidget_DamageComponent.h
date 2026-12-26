// Copyright © 2026 YuChangNian. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Components/WidgetComponent.h"
#include "YCNWidget_DamageComponent.generated.h"

UCLASS()
class GASPROJECT_API UYCNWidget_DamageComponent : public UWidgetComponent
{
	GENERATED_BODY()
	
public:
	//设置伤害文本
	UFUNCTION(BlueprintImplementableEvent, BlueprintCallable, Category = "YCN")
	void SetDamageText(float Value, bool bBlockedHit, bool bCriticalHit);
};
