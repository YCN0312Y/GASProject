// Copyright © 2026 YuChangNian. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameplayEffectExecutionCalculation.h"
#include "YCNExecCale_Damage.generated.h"

/**
 * 
 */
UCLASS()
class GASPROJECT_API UYCNExecCale_Damage : public UGameplayEffectExecutionCalculation
{
	GENERATED_BODY()
	
public:
	UYCNExecCale_Damage();

	virtual void Execute_Implementation(const FGameplayEffectCustomExecutionParameters& ExecutionParams, FGameplayEffectCustomExecutionOutput& OutExecutionOutput) const override;

private:
	//设置属性值
	float GetPropertyValues(const FGameplayEffectAttributeCaptureDefinition& InCaptureDef,
		const FAggregatorEvaluateParameters& EvaluateParameters,
		const FGameplayEffectCustomExecutionParameters& ExecutionParams)const;
};
