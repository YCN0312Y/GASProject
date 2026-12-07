// Copyright © 2026 YuChangNian. All Rights Reserved.

#include "GASProject/AbilitySystem/MMC/MMC_MaxHealth.h"
#include "GameplayEffectAttributeCaptureDefinition.h"
#include "GASProject/AbilitySystem/YCNAttributeSet.h"
#include "GASProject/Interface/YCNCombatInterface.h"

#include "GASProject/DebugHelpper/YCNDebugHelpper.h"

UMMC_MaxHealth::UMMC_MaxHealth()
{
	VigorDef.AttributeToCapture = UYCNAttributeSet::GetVigorAttribute();
	VigorDef.AttributeSource = EGameplayEffectAttributeCaptureSource::Target;
	VigorDef.bSnapshot = false;

	RelevantAttributesToCapture.Add(VigorDef);
}

float UMMC_MaxHealth::CalculateBaseMagnitude_Implementation(const FGameplayEffectSpec& Spec) const
{
	const FGameplayTagContainer* SourceTag = Spec.CapturedSourceTags.GetAggregatedTags();
	const FGameplayTagContainer* TargetTag = Spec.CapturedTargetTags.GetAggregatedTags();

	FAggregatorEvaluateParameters EvaluateParameters;
	EvaluateParameters.SourceTags = SourceTag;
	EvaluateParameters.TargetTags = TargetTag;

	float Vigor = 0.f;
	GetCapturedAttributeMagnitude(VigorDef, Spec, EvaluateParameters, Vigor);
	Vigor = FMath::Max<float>(Vigor, 0.f);

	IYCNCombatInterface* CombatInterface = Cast<IYCNCombatInterface>(Spec.GetContext().GetSourceObject());
	const int32 PlayerLevel = CombatInterface->GetActorLevel();

	return 700 + 2.5 * Vigor + 10.f * PlayerLevel;
}
