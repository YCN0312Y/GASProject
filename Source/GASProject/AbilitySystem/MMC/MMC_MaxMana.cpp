// Copyright © 2026 YuChangNian. All Rights Reserved.

#include "GASProject/AbilitySystem/MMC/MMC_MaxMana.h"
#include "GameplayEffectAttributeCaptureDefinition.h"
#include "GASProject/AbilitySystem/YCNAttributeSet.h"
#include "GASProject/Interface/YCNCombatInterface.h"

#include "GASProject/DebugHelpper/YCNDebugHelpper.h"
UMMC_MaxMana::UMMC_MaxMana()
{
	IntelligenceDef.AttributeToCapture = UYCNAttributeSet::GetIntelligenceAttribute();
	IntelligenceDef.AttributeSource = EGameplayEffectAttributeCaptureSource::Target;
	IntelligenceDef.bSnapshot = false;
}

float UMMC_MaxMana::CalculateBaseMagnitude_Implementation(const FGameplayEffectSpec& Spec) const
{
	const FGameplayTagContainer* SourceTag = Spec.CapturedSourceTags.GetAggregatedTags();
	const FGameplayTagContainer* TargetTag = Spec.CapturedTargetTags.GetAggregatedTags();

	FAggregatorEvaluateParameters EvaluateParameters;
	EvaluateParameters.SourceTags = SourceTag;
	EvaluateParameters.TargetTags = TargetTag;

	float Vigor = 0.f;
	GetCapturedAttributeMagnitude(IntelligenceDef, Spec, EvaluateParameters, Vigor);
	Vigor = FMath::Max<float>(Vigor, 0.f);

	IYCNCombatInterface* CombatInterface = Cast<IYCNCombatInterface>(Spec.GetContext().GetSourceObject());
	const int32 PlayerLevel = CombatInterface->GetActorLevel();

	return 50.f + 2.5 * Vigor + 15.f * PlayerLevel;
}
