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

void AYCNCharacterBase::InitAttributes(TSubclassOf<UGameplayEffect> InAttributes, float InLevel)const
{
	if (!IsValid(GetAbilitySystemComponent()) || !InAttributes)return;

	FGameplayEffectContextHandle GEContextHandle = GetAbilitySystemComponent()->MakeEffectContext();
	GEContextHandle.AddSourceObject(this);
	FGameplayEffectSpecHandle GESpecHandle = GetAbilitySystemComponent()->MakeOutgoingSpec(InAttributes, InLevel, GEContextHandle);
	GetAbilitySystemComponent()->ApplyGameplayEffectSpecToTarget(*GESpecHandle.Data.Get(), GetAbilitySystemComponent());
}

void AYCNCharacterBase::InitializeDefaultAttributes()const
{
	InitAttributes(DefaultPrimaryAttributes, 1.f);
	InitAttributes(DefaultSecondaryAttributes, 1.f);
	InitAttributes(DefaultCoreAttributes, 1.f);
}
