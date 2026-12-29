// Copyright © 2026 YuChangNian. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "YCNEnemyInterface.generated.h"

// This class does not need to be modified.
UINTERFACE(MinimalAPI)
class UYCNEnemyInterface : public UInterface
{
	GENERATED_BODY()
};

class GASPROJECT_API IYCNEnemyInterface
{
	GENERATED_BODY()

public:
	virtual void HighLightActor() = 0;
	virtual void UnHighLightActor() = 0;

	//设置攻击目标
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "YCNEnemyInterface")
	void SetAttackTarget(AActor* InAttackTarget);

	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "YCNEnemyInterface")
	AActor* GetAttackTarget()const;
};
