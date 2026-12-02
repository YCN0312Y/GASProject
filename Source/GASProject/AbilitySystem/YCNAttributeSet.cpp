// Copyright © 2026 YuChangNian. All Rights Reserved.

#include "GASProject/AbilitySystem/YCNAttributeSet.h"
#include "Net/UnrealNetwork.h"
#include "GameplayEffectExtension.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "GameFramework/Character.h"
#include "GASProject/DebugHelpper/YCNDebugHelpper.h"

UYCNAttributeSet::UYCNAttributeSet()
{
	InitHealth(50.f);
	InitMaxHealth(100.f);
	InitMana(10.f);
	InitMaxMana(50.f);
}

void UYCNAttributeSet::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME_CONDITION_NOTIFY(UYCNAttributeSet, Health, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UYCNAttributeSet, MaxHealth, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UYCNAttributeSet, Mana, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UYCNAttributeSet, MaxMana, COND_None, REPNOTIFY_Always);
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
	}
	if (Data.EvaluatedData.Attribute == GetManaAttribute())
	{
		SetMana(FMath::Clamp(GetMana(), 0, GetMaxMana()));
	}
	Debug::Print(FString::Printf(TEXT("%f"), GetHealth()));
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

void UYCNAttributeSet::OnRep_Health(const FGameplayAttributeData& OldHealth)
{

}

void UYCNAttributeSet::OnRep_MaxHealth(const FGameplayAttributeData& OldHealth)
{

}

void UYCNAttributeSet::OnRep_Mana(const FGameplayAttributeData& OldHealth)
{

}

void UYCNAttributeSet::OnRep_MaxMana(const FGameplayAttributeData& OldHealth)
{

}


