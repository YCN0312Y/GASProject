// Copyright © 2026 YuChangNian. All Rights Reserved.

#include "Gameplay/YCNPlayerState.h"
#include "AbilitySystem/Components/YCNAbilitySystemComponent.h"
#include "AbilitySystem/YCNAttributeSet.h"
#include "Net/UnrealNetwork.h"

AYCNPlayerState::AYCNPlayerState()
{
	NetUpdateFrequency = 100.f;

	AbilitySystemComponent = CreateDefaultSubobject<UYCNAbilitySystemComponent>(TEXT("AbilitySystemComponent"));
	AbilitySystemComponent->SetIsReplicated(true);
	AbilitySystemComponent->SetReplicationMode(EGameplayEffectReplicationMode::Mixed);

	AttributeSet = CreateDefaultSubobject<UYCNAttributeSet>(TEXT("AttributeSet"));
}

UAbilitySystemComponent* AYCNPlayerState::GetAbilitySystemComponent() const
{
	return AbilitySystemComponent;
}

void AYCNPlayerState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(AYCNPlayerState, Level);
}

void AYCNPlayerState::OnRep_Level(int32 OldLevel)
{

}
