// Copyright © 2026 YuChangNian. All Rights Reserved.

#include "AbilitySystem/YCNAttributeSet.h"
#include "Net/UnrealNetwork.h"
#include "GameplayEffectExtension.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "GameplayTag/YCNGameplayTags.h"
#include "Interface/YCNCombatInterface.h"
#include "Kismet/GameplayStatics.h"
#include "Gameplay/YCNPlayerController.h"
#include "AbilitySystem/Components/YCNAbilitySystemComponent.h"
#include "FunctionLibrary/YCNAbilitySystemLibrary.h"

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

	/* 抗性属性 */
	TagsToAttributes.Add(YCNGameplayTags::YCN_Resistance_Fire, GetFireResistanceAttribute());
	TagsToAttributes.Add(YCNGameplayTags::YCN_Resistance_Lightning, GetLightningResistanceAttribute());
	TagsToAttributes.Add(YCNGameplayTags::YCN_Resistance_Spell, GetSpellResistanceAttribute());
	TagsToAttributes.Add(YCNGameplayTags::YCN_Resistance_Physical, GetPhysicalResistanceAttribute());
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

	/* 抗性属性 */
	DOREPLIFETIME_CONDITION_NOTIFY(UYCNAttributeSet, FireResistance, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UYCNAttributeSet, LightningResistance, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UYCNAttributeSet, SpellResistance, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UYCNAttributeSet, PhysicalResistance, COND_None, REPNOTIFY_Always);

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
	if (!Data.Target.AbilityActorInfo.IsValid() || !Data.Target.AbilityActorInfo->AvatarActor.IsValid())return;

	FString ActorName = Data.Target.AbilityActorInfo->AvatarActor->GetName();

	if (Data.EvaluatedData.Attribute == GetHealthAttribute())
	{
		SetHealth(FMath::Clamp(GetHealth(), 0, GetMaxHealth()));
		Debug::PrintLog(FString::Printf(TEXT("%s的Health：%f"), *ActorName, GetHealth()));
	}
	if (Data.EvaluatedData.Attribute == GetManaAttribute())
	{
		SetMana(FMath::Clamp(GetMana(), 0, GetMaxMana()));
		Debug::PrintLog(FString::Printf(TEXT("%s的Mana：%f"), *ActorName, GetMana()));
	}
	if (Data.EvaluatedData.Attribute == GetIncomingDamageAttribute())
	{
		const float LocalIncomingDamage = GetIncomingDamage();

		Debug::Print(FString::Printf(TEXT("攻击伤害：%f"), LocalIncomingDamage), FColor::Green);
		SetIncomingDamage(0.f);
		if (LocalIncomingDamage > 0.f)
		{
			const float NewHealth = GetHealth() - LocalIncomingDamage;
			SetHealth(FMath::Clamp(NewHealth, 0, GetMaxHealth()));

			Debug::Print(FString::Printf(TEXT("%s当前生命值Health：%f"), *ActorName, GetHealth()), FColor::Red);

			const bool bIsDead = NewHealth <= 0.f;//生命值小于等于0就是死亡
			if (bIsDead)
			{
				IYCNCombatInterface* CombatInterface = Cast<IYCNCombatInterface>(EffectProperties.TargetAvatarActor);
				if (CombatInterface)
				{
					CombatInterface->Death();
				}
			}
			else
			{
				FGameplayTagContainer TagContainer;
				TagContainer.AddTag(YCNGameplayTags::YCN_HitReact);
				EffectProperties.TargetASC->TryActivateAbilitiesByTag(TagContainer);
			}

			const bool bIsBlockedHit = UYCNAbilitySystemLibrary::IsBlockedHit(EffectProperties.EffectContextHandle);
			const bool bIsCriticalHit = UYCNAbilitySystemLibrary::IsCriticalHit(EffectProperties.EffectContextHandle);

			Debug::Print(FString::Printf(TEXT("%s"), bIsBlockedHit ? TEXT("敌人抵挡住了") : TEXT("敌人没抵挡住")));
			Debug::Print(FString::Printf(TEXT("%s"), bIsCriticalHit ? TEXT("暴击了") : TEXT("没暴击")));

			ShowFloatingText(EffectProperties, LocalIncomingDamage, bIsBlockedHit, bIsCriticalHit);
		}
	}
}

void UYCNAttributeSet::ShowFloatingText(const FEffectProperties& InProps, float InDamageValue, bool bBlockedHit, bool bCriticalHit) const
{
	if (InProps.GetSourceCharacter() != InProps.GetTargetCharacter())
	{
		if (AYCNPlayerController* YCNPC = Cast<AYCNPlayerController>(InProps.GetSourceCharacter()->Controller))
		{
			YCNPC->ShowDamageNumber(InDamageValue, InProps.GetTargetCharacter(), bBlockedHit, bCriticalHit);
			return;
		}
		if (AYCNPlayerController* YCNPC = Cast<AYCNPlayerController>(InProps.GetTargetCharacter()->Controller))
		{
			YCNPC->ShowDamageNumber(InDamageValue, InProps.GetTargetCharacter(), bBlockedHit, bCriticalHit);
		}
	}
}

//设置源和目标的效果属性
void UYCNAttributeSet::SetEffectProperties(const FGameplayEffectModCallbackData& Data, FEffectProperties& InProps)const
{
	InProps.EffectContextHandle = Data.EffectSpec.GetContext();
	InProps.SourceASC = InProps.EffectContextHandle.GetOriginalInstigatorAbilitySystemComponent();

	//来源的ASC、角色能力信息和实物表现角色有效
	if (IsValid(InProps.SourceASC) && InProps.SourceASC->AbilityActorInfo.IsValid() && InProps.SourceASC->AbilityActorInfo->AvatarActor.IsValid())
	{
		InProps.SourceAvatarActor = InProps.SourceASC->AbilityActorInfo->AvatarActor.Get();
		InProps.SourceController = InProps.SourceASC->AbilityActorInfo->PlayerController.Get();

		if (!IsValid(InProps.SourceController) && IsValid(InProps.SourceAvatarActor))
		{
			if (const APawn* Pawn = Cast<APawn>(InProps.SourceAvatarActor))
			{
				//兼容AIController
				InProps.SourceController = Pawn->GetController();
			}
		}
	}
	InProps.TargetASC = &Data.Target;

	if (Data.Target.AbilityActorInfo.IsValid() && Data.Target.AbilityActorInfo->AvatarActor.IsValid())
	{
		InProps.TargetAvatarActor = Data.Target.AbilityActorInfo->AvatarActor.Get();
		InProps.TargetController = Data.Target.AbilityActorInfo->PlayerController.Get();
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

void UYCNAttributeSet::OnRep_FireResistance(const FGameplayAttributeData& OldValue)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UYCNAttributeSet, FireResistance, OldValue);
}

void UYCNAttributeSet::OnRep_LightningResistance(const FGameplayAttributeData& OldValue)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UYCNAttributeSet, LightningResistance, OldValue);
}

void UYCNAttributeSet::OnRep_SpellResistance(const FGameplayAttributeData& OldValue)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UYCNAttributeSet, SpellResistance, OldValue);
}

void UYCNAttributeSet::OnRep_PhysicalResistance(const FGameplayAttributeData& OldValue)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UYCNAttributeSet, PhysicalResistance, OldValue);
}

void UYCNAttributeSet::OnRep_Health(const FGameplayAttributeData& OldValue)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UYCNAttributeSet, Health, OldValue);
}

void UYCNAttributeSet::OnRep_Mana(const FGameplayAttributeData& OldValue)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UYCNAttributeSet, Mana, OldValue);
}
