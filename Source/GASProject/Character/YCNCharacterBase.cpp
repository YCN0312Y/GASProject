// Copyright © 2026 YuChangNian. All Rights Reserved.

#include "Character/YCNCharacterBase.h"
#include "Components/SkeletalMeshComponent.h"
#include "AbilitySystemComponent.h"
#include "AbilitySystem/Components/YCNAbilitySystemComponent.h"
#include "GASProject.h"
#include "Components/CapsuleComponent.h"
#include "Animation/AnimMontage.h"
#include "Materials/MaterialInstance.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "NiagaraSystem.h"
#include "Kismet/GameplayStatics.h"
#include "Sound/SoundBase.h"

AYCNCharacterBase::AYCNCharacterBase()
{
	PrimaryActorTick.bCanEverTick = false;

	GetCapsuleComponent()->SetCollisionResponseToChannel(ECC_Projectile, ECR_Ignore);
	GetCapsuleComponent()->SetCollisionResponseToChannel(ECC_Camera, ECR_Ignore);
	GetMesh()->SetCollisionResponseToChannel(ECC_Projectile, ECR_Overlap);
	GetMesh()->SetCollisionResponseToChannel(ECC_Camera, ECR_Ignore);
	GetMesh()->SetGenerateOverlapEvents(true);

	Weapon = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("Weapon"));
	Weapon->SetupAttachment(GetMesh(), FName("WeaponSocket"));
	Weapon->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}

void AYCNCharacterBase::BeginPlay()
{
	Super::BeginPlay();
}

UAbilitySystemComponent* AYCNCharacterBase::GetAbilitySystemComponent() const
{
	return AbilitySystemComponent;
}

FVector AYCNCharacterBase::GetCombatSocketLocation_Implementation(const FGameplayTag& MontageTag)
{
	if (MontageTag.MatchesTagExact(YCNGameplayTags::YCN_CombatSocket_Weapon) && IsValid(Weapon))
	{
		return Weapon->GetSocketLocation(WeaponTipSocketName);
	}
	if (MontageTag.MatchesTagExact(YCNGameplayTags::YCN_CombatSocket_LeftHand))
	{
		return GetMesh()->GetSocketLocation(LeftHandTipSocketName);
	}
	if (MontageTag.MatchesTagExact(YCNGameplayTags::YCN_CombatSocket_RightHand))
	{
		return GetMesh()->GetSocketLocation(RightHandTipSocketName);
	}
	return FVector();
}

UAnimMontage* AYCNCharacterBase::GetHitReactAnimMontage_Implementation()
{
	return IsValid(Montage_HitReact) ? Montage_HitReact.Get() : nullptr;
}

void AYCNCharacterBase::Death()
{
	Multicast_Death();
}

bool AYCNCharacterBase::IsDeath_Implementation() const
{
	return bDeath;
}

AActor* AYCNCharacterBase::GetAvatar_Implementation()
{
	return this;
}

TArray<FTaggedMontage> AYCNCharacterBase::GetAttackMontages_Implementation()
{
	return AttackMontages;
}

UNiagaraSystem* AYCNCharacterBase::GetImpactEffect_Implementation() const
{
	return ImpactEffect.Get();
}

FTaggedMontage AYCNCharacterBase::GetTaggedMontageByTag_Implementation(const FGameplayTag& MontageTag)
{
	for (FTaggedMontage TaggedMontage : AttackMontages)
	{
		if (TaggedMontage.MontageTag.MatchesTagExact(MontageTag))
		{
			return TaggedMontage;
		}
	}
	return FTaggedMontage();
}

void AYCNCharacterBase::Multicast_Death_Implementation()
{
	if (IsValid(DeathSound))
	{
		UGameplayStatics::PlaySoundAtLocation(this, DeathSound, GetActorLocation(), GetActorRotation());
	}

	GetMesh()->SetSimulatePhysics(true);
	GetMesh()->SetEnableGravity(true);
	GetMesh()->SetCollisionEnabled(ECollisionEnabled::PhysicsOnly);
	GetMesh()->SetCollisionResponseToChannel(ECC_WorldStatic, ECR_Block);

	GetCapsuleComponent()->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	Dissolve();
	bDeath = true;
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

void AYCNCharacterBase::AddCharacterAbilities()
{
	if (!HasAuthority() || !IsValid(AbilitySystemComponent))return;

	UYCNAbilitySystemComponent* YCNASC = CastChecked<UYCNAbilitySystemComponent>(AbilitySystemComponent);
	YCNASC->AddCharacterAbilities(StartupAbilities);
}

void AYCNCharacterBase::Dissolve()
{
	if (IsValid(MI_CharacterDissolve))
	{
		UMaterialInstanceDynamic* DynamicCharacter = UMaterialInstanceDynamic::Create(MI_CharacterDissolve, this);
		if (!IsValid(DynamicCharacter))return;
		GetMesh()->SetMaterial(0, DynamicCharacter);

		StartDissolveMeshTimeline(DynamicCharacter);
	}
	if (IsValid(MI_WeaponDissolve))
	{
		UMaterialInstanceDynamic* DynamicWeapon = UMaterialInstanceDynamic::Create(MI_WeaponDissolve, this);
		if (!IsValid(DynamicWeapon))return;
		Weapon->SetMaterial(0, DynamicWeapon);

		StartDissolveWeaponTimeline(DynamicWeapon);
	}
}
