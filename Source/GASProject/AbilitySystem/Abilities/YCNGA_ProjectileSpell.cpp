// Copyright © 2026 YuChangNian. All Rights Reserved.

#include "AbilitySystem/Abilities/YCNGA_ProjectileSpell.h"
#include "Actor/Projectile/YCNProjectileBase.h"
#include "Interface/YCNCombatInterface.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "AbilitySystemComponent.h"
#include "GameplayTag/YCNGameplayTags.h"

void UYCNGA_ProjectileSpell::ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, 
	const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData)
{
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);

}

void UYCNGA_ProjectileSpell::SpawnProjectile(const FVector& ProjectileTargetLocation)
{
	if (!GetAvatarActorFromActorInfo() || !GetAvatarActorFromActorInfo()->HasAuthority() || !GetWorld() || !ProjectileClass)return;

	if (GetOwningActorFromActorInfo() && GetAvatarActorFromActorInfo())
	{
		IYCNCombatInterface* CombatInterface = Cast<IYCNCombatInterface>(GetAvatarActorFromActorInfo());
		if (!CombatInterface)return;

		const FVector SocketLocation = CombatInterface->GetCombatSocketLocation();
		FRotator Rotation = (ProjectileTargetLocation - SocketLocation).Rotation();
		Rotation.Pitch = 0.f;

		FTransform SpawnTransform;
		SpawnTransform.SetLocation(SocketLocation);
		SpawnTransform.SetRotation(Rotation.Quaternion());

		if (APawn* pawn = Cast<APawn>(GetAvatarActorFromActorInfo()))
		{
			AYCNProjectileBase* Projectile = GetWorld()->SpawnActorDeferred<AYCNProjectileBase>(
				ProjectileClass, SpawnTransform, GetOwningActorFromActorInfo(),
				pawn, ESpawnActorCollisionHandlingMethod::AlwaysSpawn);
			if (!Projectile)return;

			const UAbilitySystemComponent* SourceASC = UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(GetAvatarActorFromActorInfo());
			if (!IsValid(SourceASC))return;
			
			Projectile->DamageEffectHandle = SourceASC->MakeOutgoingSpec(DamageEffectClass, GetAbilityLevel(), SourceASC->MakeEffectContext());

			for (TTuple<FGameplayTag, FScalableFloat>& Pair : DamageTypes)
			{
				const float ScaleDamage = Pair.Value.GetValueAtLevel(GetAbilityLevel());
				UAbilitySystemBlueprintLibrary::AssignTagSetByCallerMagnitude(Projectile->DamageEffectHandle, Pair.Key, ScaleDamage);
			}

			Projectile->FinishSpawning(SpawnTransform);
		}
	}
}
