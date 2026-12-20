// Copyright © 2026 YuChangNian. All Rights Reserved.

#include "AbilitySystem/YCNAttributeSet.h"
#include "Net/UnrealNetwork.h"
#include "GameplayEffectExtension.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "GameFramework/Character.h"
#include "YCNDebugHelpper.h"
#include "GameplayTag/YCNGameplayTags.h"

UYCNAttributeSet::UYCNAttributeSet()
{
	/* 主要属性 */
	TagsToAttributes.Add(YCNGameplayTags::YCN_Attributes_Primary_Strength, GetStrengthAttribute());
	TagsToAttributes.Add(YCNGameplayTags::YCN_Attributes_Primary_Intelligence, GetIntelligenceAttribute());
	TagsToAttributes.Add(YCNGameplayTags::YCN_Attributes_Primary_Resilience, GetResilienceAttribute());
	TagsToAttributes.Add(YCNGameplayTags::YCN_Attributes_Primary_Vigor, GetVigorAttribute());

	/* 次要属性 */
	TagsToAttributes.Add(YCNGameplayTags::YCN_Attributes_Secondary_Armor, GetArmorAttribute());
	TagsToAttributes.Add(YCNGameplayTags::YCN_Attributes_Secondary_ArmorPenetration, GetArmorPenetrationAttribute());
	TagsToAttributes.Add(YCNGameplayTags::YCN_Attributes_Secondary_BlockChance, GetBlockChanceAttribute());
	TagsToAttributes.Add(YCNGameplayTags::YCN_Attributes_Secondary_CriticalHitChance, GetCriticalHitChanceAttribute());
	TagsToAttributes.Add(YCNGameplayTags::YCN_Attributes_Secondary_CriticalHitDamage, GetCriticalHitDamageAttribute());
	TagsToAttributes.Add(YCNGameplayTags::YCN_Attributes_Secondary_CriticalHitResistance, GetCriticalHitResistanceAttribute());
	TagsToAttributes.Add(YCNGameplayTags::YCN_Attributes_Secondary_HealthRegeneration, GetHealthRegenerationAttribute());
	TagsToAttributes.Add(YCNGameplayTags::YCN_Attributes_Secondary_ManaRegeneration, GetManaRegenerationAttribute());
	TagsToAttributes.Add(YCNGameplayTags::YCN_Attributes_Secondary_MaxHealth, GetMaxHealthAttribute());
	TagsToAttributes.Add(YCNGameplayTags::YCN_Attributes_Secondary_MaxMana, GetMaxManaAttribute());
	TagsToAttributes.Add(YCNGameplayTags::YCN_Attributes_Secondary_TestAttribute, GetTestAttributeAttribute());
}

void UYCNAttributeSet::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	/* 主要属性 */
	DOREPLIFETIME_CONDITION_NOTIFY(UYCNAttributeSet, Strength, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UYCNAttributeSet, Intelligence, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UYCNAttributeSet, Resilience, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UYCNAttributeSet, Vigor, COND_None, REPNOTIFY_Always);

	/* 次要属性 */
	DOREPLIFETIME_CONDITION_NOTIFY(UYCNAttributeSet, Armor, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UYCNAttributeSet, ArmorPenetration, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UYCNAttributeSet, BlockChance, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UYCNAttributeSet, CriticalHitChance, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UYCNAttributeSet, CriticalHitDamage, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UYCNAttributeSet, CriticalHitResistance, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UYCNAttributeSet, HealthRegeneration, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UYCNAttributeSet, ManaRegeneration, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UYCNAttributeSet, MaxHealth, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UYCNAttributeSet, MaxMana, COND_None, REPNOTIFY_Always);

	DOREPLIFETIME_CONDITION_NOTIFY(UYCNAttributeSet, TestAttribute, COND_None, REPNOTIFY_Always);

	/* 核心属性 */
	DOREPLIFETIME_CONDITION_NOTIFY(UYCNAttributeSet, Health, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UYCNAttributeSet, Mana, COND_None, REPNOTIFY_Always);
}

void UYCNAttributeSet::PreAttributeChange(const FGameplayAttribute& Attribute, float& NewValue)
{
	Super::PreAttributeChange(Attribute, NewValue);

	if (Attribute == GetHealthAttribute())
	{
		NewValue = FMath::Clamp(NewValue, 0, GetMaxHealth());
	}
	if (Attribute == GetManaAttribute())
	{
		NewValue = FMath::Clamp(NewValue, 0, GetMaxMana());
	}
}

void UYCNAttributeSet::PostGameplayEffectExecute(const FGameplayEffectModCallbackData& Data)
{
	Super::PostGameplayEffectExecute(Data);

	SetEffectProperties(Data, EffectProperties);

	if (Data.EvaluatedData.Attribute == GetHealthAttribute())
	{
		SetHealth(FMath::Clamp(GetHealth(), 0, GetMaxHealth()));
		Debug::Print(FString::Printf(TEXT("Health：%f"), GetHealth()));
	}
	if (Data.EvaluatedData.Attribute == GetManaAttribute())
	{
		SetMana(FMath::Clamp(GetMana(), 0, GetMaxMana()));
		Debug::Print(FString::Printf(TEXT("Mana：%f"), GetMana()));
	}
	if (Data.EvaluatedData.Attribute == GetIncomingDamageAttribute())
	{
		const float LocalIncomingDamage = GetIncomingDamage();
		Debug::Print(FString::Printf(TEXT("LocalIncomingDamage：%f"), LocalIncomingDamage));
		SetIncomingDamage(0.f);
		if (LocalIncomingDamage > 0.f)
		{
			const float NewHealth = GetHealth() - LocalIncomingDamage;
			SetHealth(FMath::Clamp(NewHealth, 0, GetMaxHealth()));
			Debug::Print(FString::Printf(TEXT("Health：%f"), GetHealth()));

			const bool bFatal = NewHealth <= 0.f;
		}
	}
}

void UYCNAttributeSet::SetEffectProperties(const FGameplayEffectModCallbackData& InData, FEffectProperties& InProps)const
{
	InProps.EffectContextHandle = InData.EffectSpec.GetContext();
	InProps.SourceASC = InProps.EffectContextHandle.GetOriginalInstigatorAbilitySystemComponent();

	if (IsValid(InProps.SourceASC) && InProps.SourceASC->AbilityActorInfo.IsValid() && InProps.SourceASC->AbilityActorInfo->AvatarActor.IsValid())
	{
		InProps.SourceAvatarActor = InProps.SourceASC->AbilityActorInfo->AvatarActor.Get();
		InProps.SourceController = InProps.SourceASC->AbilityActorInfo->PlayerController.Get();

		if (!IsValid(InProps.SourceController) && IsValid(InProps.SourceAvatarActor))
		{
			if (const APawn* Pawn = Cast<APawn>(InProps.SourceController))
			{
				InProps.SourceController = Pawn->GetController();
			}
		}
		if (IsValid(InProps.SourceController))
		{
			ACharacter* SourceCharacter = Cast<ACharacter>(InProps.SourceController->GetPawn());
		}
	}
	if (InData.Target.AbilityActorInfo.IsValid() && InData.Target.AbilityActorInfo->AvatarActor.IsValid())
	{
		InProps.TargetAvatarActor = InData.Target.AbilityActorInfo->AvatarActor.Get();
		InProps.TargetController = InData.Target.AbilityActorInfo->PlayerController.Get();
		InProps.TargetCharacter = Cast<ACharacter>(InProps.TargetAvatarActor);
		InProps.TargetASC = UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(InProps.TargetAvatarActor);
	}
}

void UYCNAttributeSet::OnRep_Strength(const FGameplayAttributeData& OldValue)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UYCNAttributeSet, Strength, OldValue);
}

void UYCNAttributeSet::OnRep_Intelligence(const FGameplayAttributeData& OldValue)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UYCNAttributeSet, Intelligence, OldValue);
}

void UYCNAttributeSet::OnRep_Resilience(const FGameplayAttributeData& OldValue)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UYCNAttributeSet, Resilience, OldValue);
}

void UYCNAttributeSet::OnRep_Vigor(const FGameplayAttributeData& OldValue)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UYCNAttributeSet, Vigor, OldValue);
}

void UYCNAttributeSet::OnRep_Armor(const FGameplayAttributeData& OldValue)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UYCNAttributeSet, Armor, OldValue);
}

void UYCNAttributeSet::OnRep_ArmorPenetration(const FGameplayAttributeData& OldValue)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UYCNAttributeSet, ArmorPenetration, OldValue);
}

void UYCNAttributeSet::OnRep_BlockChance(const FGameplayAttributeData& OldValue)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UYCNAttributeSet, BlockChance, OldValue);
}

void UYCNAttributeSet::OnRep_CriticalHitChance(const FGameplayAttributeData& OldValue)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UYCNAttributeSet, CriticalHitChance, OldValue);
}

void UYCNAttributeSet::OnRep_CriticalHitDamage(const FGameplayAttributeData& OldValue)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UYCNAttributeSet, CriticalHitDamage, OldValue);
}

void UYCNAttributeSet::OnRep_CriticalHitResistance(const FGameplayAttributeData& OldValue)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UYCNAttributeSet, CriticalHitResistance, OldValue);
}

void UYCNAttributeSet::OnRep_HealthRegeneration(const FGameplayAttributeData& OldValue)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UYCNAttributeSet, HealthRegeneration, OldValue);
}

void UYCNAttributeSet::OnRep_ManaRegeneration(const FGameplayAttributeData& OldValue)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UYCNAttributeSet, ManaRegeneration, OldValue);
}

void UYCNAttributeSet::OnRep_MaxHealth(const FGameplayAttributeData& OldValue)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UYCNAttributeSet, MaxHealth, OldValue);
}

void UYCNAttributeSet::OnRep_MaxMana(const FGameplayAttributeData& OldValue)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UYCNAttributeSet, MaxMana, OldValue);
}

void UYCNAttributeSet::OnRep_TestAttribute(const FGameplayAttributeData& OldValue)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UYCNAttributeSet, TestAttribute, OldValue);
}

void UYCNAttributeSet::OnRep_Health(const FGameplayAttributeData& OldValue)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UYCNAttributeSet, Health, OldValue);
}

void UYCNAttributeSet::OnRep_Mana(const FGameplayAttributeData& OldValue)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UYCNAttributeSet, Mana, OldValue);
}
