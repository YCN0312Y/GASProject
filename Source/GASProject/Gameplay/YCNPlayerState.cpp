// Copyright © 2026 YuChangNian. All Rights Reserved.

#include "GASProject/Gameplay/YCNPlayerState.h"
#include "GASProject/Components/YCNAbilitySystemComponent.h"
#include "GASProject/AbilitySystem/YCNAttributeSet.h"

AYCNPlayerState::AYCNPlayerState()
{
	NetUpdateFrequency = 100.f;

	AbilitySystemComponent = CreateDefaultSubobject<UYCNAbilitySystemComponent>(TEXT("AbilitySystemComponent"));
	AbilitySystemComponent->SetIsReplicated(true);
	AbilitySystemComponent->SetReplicationMode(EGameplayEffectReplicationMode::Minimal);

	AttributeSet = CreateDefaultSubobject<UYCNAttributeSet>(TEXT("AttributeSet"));
}

UAbilitySystemComponent* AYCNPlayerState::GetAbilitySystemComponent() const
{
	return AbilitySystemComponent;
}
