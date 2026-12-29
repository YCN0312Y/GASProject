// Copyright © 2026 YuChangNian. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "YCNAIController.generated.h"

class UBlackboardComponent;
class UBehaviorTreeComponent;

/**
 * 
 */
UCLASS()
class GASPROJECT_API AYCNAIController : public AAIController
{
	GENERATED_BODY()
	
public:
	AYCNAIController();

protected:
	//行为树组件
	UPROPERTY(VisibleDefaultsOnly)
	TObjectPtr<UBehaviorTreeComponent>BehaviorTree;
};
