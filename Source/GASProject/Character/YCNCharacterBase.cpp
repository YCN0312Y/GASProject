// Copyright © 2026 YuChangNian. All Rights Reserved.

#include "GASProject/Character/YCNCharacterBase.h"
#include "Components/SkeletalMeshComponent.h"
#include "AbilitySystemComponent.h"

AYCNCharacterBase::AYCNCharacterBase()
{
	PrimaryActorTick.bCanEverTick = false;

	Weapon = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("Weapon"));
	Weapon->SetupAttachment(GetMesh(), FName("WeaponSocket"));
	Weapon->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}

UAbilitySystemComponent* AYCNCharacterBase::GetAbilitySystemComponent() const
{
	return AbilitySystemComponent;
}

void AYCNCharacterBase::BeginPlay()
{
	Super::BeginPlay();
	
}

void AYCNCharacterBase::InitPrimaryAttributes() const
{
	if (!IsValid(GetAbilitySystemComponent()) || !DefaultPrimaryAttributes)return;

	FGameplayEffectContextHandle GEContextHandle = GetAbilitySystemComponent()->MakeEffectContext();
	FGameplayEffectSpecHandle GESpecHandle = GetAbilitySystemComponent()->MakeOutgoingSpec(DefaultPrimaryAttributes, 1.f, GEContextHandle);
	GetAbilitySystemComponent()->ApplyGameplayEffectSpecToTarget(*GESpecHandle.Data.Get(), GetAbilitySystemComponent());
}
