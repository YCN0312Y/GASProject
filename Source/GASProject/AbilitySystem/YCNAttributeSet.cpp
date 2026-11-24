// Copyright © 2026 YuChangNian. All Rights Reserved.

#include "GASProject/AbilitySystem/YCNAttributeSet.h"
#include "Net/UnrealNetwork.h"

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
