// Copyright © 2026 YuChangNian. All Rights Reserved.

#include "AbilitySystem/ExecCalc/YCNExecCale_Damage.h"
#include "AbilitySystemComponent.h"
#include "AbilitySystem/YCNAttributeSet.h"
#include "AbilitySystem/DataAsset/YCNCharacterClassInfoDataAsset.h"
#include "FunctionLibrary/YCNAbilitySystemLibrary.h"
#include "Interface/YCNCombatInterface.h"
#include "YCNStructType.h"

struct YCNDamageStatics
{
	DECLARE_ATTRIBUTE_CAPTUREDEF(Armor);//防御力
	DECLARE_ATTRIBUTE_CAPTUREDEF(ArmorPenetration);//物理穿透
	DECLARE_ATTRIBUTE_CAPTUREDEF(BlockChance);//格挡率
	DECLARE_ATTRIBUTE_CAPTUREDEF(CriticalHitChance);//暴击率
	DECLARE_ATTRIBUTE_CAPTUREDEF(CriticalHitDamage);//暴击伤害
	DECLARE_ATTRIBUTE_CAPTUREDEF(CriticalHitResistance);//暴击抗性
	DECLARE_ATTRIBUTE_CAPTUREDEF(FireResistance);//火属性抗性
	DECLARE_ATTRIBUTE_CAPTUREDEF(LightningResistance);//雷属性抗性
	DECLARE_ATTRIBUTE_CAPTUREDEF(SpellResistance);//法术抗性
	DECLARE_ATTRIBUTE_CAPTUREDEF(PhysicalResistance);//物理抗性

	TMap<FGameplayTag, FGameplayEffectAttributeCaptureDefinition>TagsToCaptureDefs;

	YCNDamageStatics()
	{
		/* 目标 */
		DEFINE_ATTRIBUTE_CAPTUREDEF(UYCNAttributeSet, Armor, Target, false);//防御力
		DEFINE_ATTRIBUTE_CAPTUREDEF(UYCNAttributeSet, BlockChance, Target, false);//格挡率
		DEFINE_ATTRIBUTE_CAPTUREDEF(UYCNAttributeSet, CriticalHitResistance, Target, false);//暴击抗性
		DEFINE_ATTRIBUTE_CAPTUREDEF(UYCNAttributeSet, FireResistance, Target, false);//火焰抗性
		DEFINE_ATTRIBUTE_CAPTUREDEF(UYCNAttributeSet, LightningResistance, Target, false);//雷属性抗性
		DEFINE_ATTRIBUTE_CAPTUREDEF(UYCNAttributeSet, SpellResistance, Target, false);//法术抗性
		DEFINE_ATTRIBUTE_CAPTUREDEF(UYCNAttributeSet, PhysicalResistance, Target, false);//物理抗性

		/* 源 */
		DEFINE_ATTRIBUTE_CAPTUREDEF(UYCNAttributeSet, ArmorPenetration, Source, false);//物理穿透
		DEFINE_ATTRIBUTE_CAPTUREDEF(UYCNAttributeSet, CriticalHitChance, Source, false);//暴击率
		DEFINE_ATTRIBUTE_CAPTUREDEF(UYCNAttributeSet, CriticalHitDamage, Source, false);//暴击伤害

		TagsToCaptureDefs.Add(YCNGameplayTags::YCN_Attributes_Secondary_Armor, ArmorDef);
		TagsToCaptureDefs.Add(YCNGameplayTags::YCN_Attributes_Secondary_BlockChance, BlockChanceDef);
		TagsToCaptureDefs.Add(YCNGameplayTags::YCN_Attributes_Secondary_CriticalHitResistance, CriticalHitResistanceDef);

		TagsToCaptureDefs.Add(YCNGameplayTags::YCN_Resistance_Fire, FireResistanceDef);
		TagsToCaptureDefs.Add(YCNGameplayTags::YCN_Resistance_Lightning, LightningResistanceDef);
		TagsToCaptureDefs.Add(YCNGameplayTags::YCN_Resistance_Spell, SpellResistanceDef);
		TagsToCaptureDefs.Add(YCNGameplayTags::YCN_Resistance_Physical, PhysicalResistanceDef);

		TagsToCaptureDefs.Add(YCNGameplayTags::YCN_Attributes_Secondary_ArmorPenetration, ArmorPenetrationDef);
		TagsToCaptureDefs.Add(YCNGameplayTags::YCN_Attributes_Secondary_CriticalHitChance, CriticalHitChanceDef);
		TagsToCaptureDefs.Add(YCNGameplayTags::YCN_Attributes_Secondary_CriticalHitDamage, CriticalHitDamageDef);
	}
};

static const YCNDamageStatics& DamageStatics()
{
	static YCNDamageStatics DamageStatics;

	return DamageStatics;
}

UYCNExecCale_Damage::UYCNExecCale_Damage()
{
	RelevantAttributesToCapture.Add(DamageStatics().ArmorDef);
	RelevantAttributesToCapture.Add(DamageStatics().ArmorPenetrationDef);
	RelevantAttributesToCapture.Add(DamageStatics().BlockChanceDef);
	RelevantAttributesToCapture.Add(DamageStatics().CriticalHitChanceDef);
	RelevantAttributesToCapture.Add(DamageStatics().CriticalHitDamageDef);
	RelevantAttributesToCapture.Add(DamageStatics().CriticalHitResistanceDef);

	/* 抗性 */
	RelevantAttributesToCapture.Add(DamageStatics().FireResistanceDef);
	RelevantAttributesToCapture.Add(DamageStatics().LightningResistanceDef);
	RelevantAttributesToCapture.Add(DamageStatics().SpellResistanceDef);
	RelevantAttributesToCapture.Add(DamageStatics().PhysicalResistanceDef);
}

void UYCNExecCale_Damage::Execute_Implementation(const FGameplayEffectCustomExecutionParameters& ExecutionParams,
	FGameplayEffectCustomExecutionOutput& OutExecutionOutput) const
{
	//能力系统组件
	UAbilitySystemComponent* SourceASC = ExecutionParams.GetSourceAbilitySystemComponent();
	UAbilitySystemComponent* TargetASC = ExecutionParams.GetTargetAbilitySystemComponent();

	//角色
	AActor* SourceAvatar = SourceASC ? SourceASC->GetAvatarActor() : nullptr;
	AActor* TargetAvatar = TargetASC ? TargetASC->GetAvatarActor() : nullptr;
	
	//战斗接口
	IYCNCombatInterface* SourceCombatInterface = Cast<IYCNCombatInterface>(SourceAvatar);
	IYCNCombatInterface* TargetCombatInterface = Cast<IYCNCombatInterface>(TargetAvatar);

	const FGameplayEffectSpec& Spec = ExecutionParams.GetOwningSpec();

	//角色的标签集
	const FGameplayTagContainer* SourceTags = Spec.CapturedSourceTags.GetAggregatedTags();
	const FGameplayTagContainer* TargetTags = Spec.CapturedTargetTags.GetAggregatedTags();

	FAggregatorEvaluateParameters EvaluateParameters;
	EvaluateParameters.SourceTags = SourceTags;
	EvaluateParameters.TargetTags = TargetTags;

	float DamageValue = 0.f;
	for (const TTuple<FGameplayTag, FGameplayTag>& DRTypeTag : YCNGameplayTags::GetDamageAndResistanceTypes())
	{
		const FGameplayTag DamageTypeTag = DRTypeTag.Key;
		const FGameplayTag ResistanceTypeTag = DRTypeTag.Value;

		if (!DamageStatics().TagsToCaptureDefs.Contains(ResistanceTypeTag))
		{
			Debug::PrintLog(FString::Printf(TEXT("TagsToCaptureDefs中没有 [%s] 改标签"), *ResistanceTypeTag.ToString()), ELogVerbosity::Error);
			return;
		}
		FGameplayEffectAttributeCaptureDefinition CaptureDef = DamageStatics().TagsToCaptureDefs[ResistanceTypeTag];

		//根据对应的属性伤害获取伤害值
		float DamageTypeValue = Spec.GetSetByCallerMagnitude(DamageTypeTag);
		if (DamageTypeValue > 0)
		{
			Debug::Print(FString::Printf(TEXT("第一次%s：%f"), *DamageTypeTag.ToString(), DamageTypeValue), FColor::Green);
		}
		//抗性值
		float ResistanceValue = 0.f;
		ExecutionParams.AttemptCalculateCapturedAttributeMagnitude(CaptureDef, EvaluateParameters, ResistanceValue);
		ResistanceValue = FMath::Clamp(ResistanceValue, 0.f, 100.f);

		DamageTypeValue *= (100.f - ResistanceValue) / 100.f;

		if (DamageTypeValue > 0 && ResistanceValue > 0)
		{
			Debug::Print(FString::Printf(TEXT("%s：%f"), *ResistanceTypeTag.ToString(), ResistanceValue), FColor::Green);
			Debug::Print(FString::Printf(TEXT("%s：%f"), *DamageTypeTag.ToString(), DamageTypeValue), FColor::Green);
		}

		DamageValue += DamageTypeValue;
	}

	//目标格挡概率
	float TargetBlockChance = GetPropertyValues(DamageStatics().BlockChanceDef, EvaluateParameters, ExecutionParams);

	//格挡时伤害减半
	const bool bBlacked = FMath::RandRange(1, 100) < TargetBlockChance;
	DamageValue = bBlacked ? DamageValue / 2 : DamageValue;

	FGameplayEffectContextHandle EffectContextHandle = Spec.GetContext();
	UYCNAbilitySystemLibrary::SetIsBlockedHit(EffectContextHandle, bBlacked);

	//目标护甲
	float TargetArmor = GetPropertyValues(DamageStatics().ArmorDef, EvaluateParameters, ExecutionParams);
	//源物理穿透
	float SourceArmorPenetration = GetPropertyValues(DamageStatics().ArmorPenetrationDef, EvaluateParameters, ExecutionParams);

	//角色职业信息数据资产
	const UYCNCharacterClassInfoDataAsset* CharacterClassInfo = UYCNAbilitySystemLibrary::GetCharacterClassInfoData(SourceAvatar);
	if (!IsValid(CharacterClassInfo))return;

	//物理穿透曲线表中系数
	const FRealCurve* ArmorPenetrationCurve = CharacterClassInfo->DamageCalculationCoefficients->FindCurve(FName("ArmorPenetrationValue"), FString());
	if (!ArmorPenetrationCurve)return;
	const float ArmorPenetrationValue = ArmorPenetrationCurve->Eval(SourceCombatInterface->GetActorLevel());

	//防御力曲线表中系数
	const FRealCurve* ArmorCurve = CharacterClassInfo->DamageCalculationCoefficients->FindCurve(FName("ArmorValue"), FString());
	if (!ArmorCurve)return;
	const float ArmorValue = ArmorCurve->Eval(TargetCombatInterface->GetActorLevel());

	//加上源的物理穿透和目标的防御力的伤害
	float EffectiveArmor = TargetArmor * (100 - SourceArmorPenetration * ArmorPenetrationValue) / 100.f;
	DamageValue *= (100 - EffectiveArmor * ArmorValue) / 100.f;

	//源暴击率
	float SourceCriticalHitChance = GetPropertyValues(DamageStatics().CriticalHitChanceDef, EvaluateParameters, ExecutionParams);
	//源暴击伤害
	float SourceCriticalHitDamage = GetPropertyValues(DamageStatics().CriticalHitDamageDef, EvaluateParameters, ExecutionParams);
	//源暴击抗性
	float SourceCriticalHitResistance = GetPropertyValues(DamageStatics().CriticalHitResistanceDef, EvaluateParameters, ExecutionParams);

	//防御力曲线表中系数
	const FRealCurve* CriticalHitResistanceCurve = CharacterClassInfo->DamageCalculationCoefficients->FindCurve(FName("CriticalHitResistanceValue"), FString());
	if (!CriticalHitResistanceCurve)return;
	const float CriticalHitResistanceValue = CriticalHitResistanceCurve->Eval(TargetCombatInterface->GetActorLevel());

	//目标的暴击抗性会降级暴击率
	const float EffectiveCriticalHitChance = SourceCriticalHitChance - SourceCriticalHitResistance * CriticalHitResistanceValue;

	//判断是否触发暴击
	const bool bCriticalHit = FMath::RandRange(1, 100) <= EffectiveCriticalHitChance;
	UYCNAbilitySystemLibrary::SetIsCriticalHit(EffectContextHandle, bCriticalHit);

	//加上暴击后的伤害
	DamageValue = bCriticalHit ? 2.f * DamageValue + SourceCriticalHitDamage : DamageValue;

	const FGameplayModifierEvaluatedData EvaluatedData(UYCNAttributeSet::GetIncomingDamageAttribute(), EGameplayModOp::Additive, DamageValue);
	OutExecutionOutput.AddOutputModifier(EvaluatedData);
}

float UYCNExecCale_Damage::GetPropertyValues(
	const FGameplayEffectAttributeCaptureDefinition& InCaptureDef, 
	const FAggregatorEvaluateParameters& EvaluateParameters, 
	const FGameplayEffectCustomExecutionParameters& ExecutionParams)const
{
	float PropertyValue = 0.f;
	ExecutionParams.AttemptCalculateCapturedAttributeMagnitude(InCaptureDef, EvaluateParameters, PropertyValue);
	PropertyValue = FMath::Max<float>(PropertyValue, 0.f);

	return PropertyValue;
}


