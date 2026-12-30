// Copyright © 2026 YuChangNian. All Rights Reserved.

#include "AbilitySystem/Abilities/YCNGA_Damage.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "AbilitySystemComponent.h"
#include "Interface/YCNCombatInterface.h"

FTaggedMontage UYCNGA_Damage::RandomTagToMontage(const TArray<FTaggedMontage>& TaggedMontage)const
{
	if (TaggedMontage.Num() > 0)
	{
		const int32 MontageIndex = FMath::RandRange(0, TaggedMontage.Num() - 1);

		return TaggedMontage[MontageIndex];
	}
	return FTaggedMontage();
}

void UYCNGA_Damage::CauseDamage(AActor* TargetActor)
{
	if (!IsValid(TargetActor))return;

	FGameplayEffectSpecHandle SpecHandle = MakeOutgoingGameplayEffectSpec(DamageEffectClass, 1.f);
	for (TTuple<FGameplayTag, FScalableFloat>Pair : DamageTypes)
	{
		const float DamageValue = Pair.Value.GetValueAtLevel(GetAbilityLevel());
		UAbilitySystemBlueprintLibrary::AssignTagSetByCallerMagnitude(SpecHandle, Pair.Key, DamageValue);
	}

	if (!SpecHandle.Data.Get())return;
	UAbilitySystemComponent* ASC = UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(TargetActor);
	GetAbilitySystemComponentFromActorInfo()->ApplyGameplayEffectSpecToTarget(*SpecHandle.Data.Get(), ASC);
}
