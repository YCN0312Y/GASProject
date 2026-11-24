// Copyright © 2026 YuChangNian. All Rights Reserved.

#include "GASProject/Character/YCNCharacterBase.h"
#include "Components/SkeletalMeshComponent.h"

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
