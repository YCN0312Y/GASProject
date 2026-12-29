// Copyright © 2026 YuChangNian. All Rights Reserved.

#include "Actor/YCNEffectActor.h"
#include "AbilitySystemInterface.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "AbilitySystem/Components/YCNAbilitySystemComponent.h"

// Sets default values
AYCNEffectActor::AYCNEffectActor()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;

	SetRootComponent(CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot")));

}

// Called when the game starts or when spawned
void AYCNEffectActor::BeginPlay()
{
	Super::BeginPlay();

}

void AYCNEffectActor::ApplyEffectToTarget(AActor* TargetActor, TSubclassOf<UGameplayEffect> InGameplayEffectClass)
{
	if (TargetActor->ActorHasTag(FName("Enemy")) && !bApplyEffectToEnemy)return;//是敌人且不让用GA就返回

	UAbilitySystemComponent* TargetASC = UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(TargetActor);
	if (!IsValid(TargetASC) || !InGameplayEffectClass)return;

	FGameplayEffectContextHandle GEContextHandle = TargetASC->MakeEffectContext();
	GEContextHandle.AddSourceObject(this);
	FGameplayEffectSpecHandle GESpecHandle = TargetASC->MakeOutgoingSpec(InGameplayEffectClass, ActorLevel, GEContextHandle);
	if (GESpecHandle.IsValid())
	{
		FActiveGameplayEffectHandle ActiveEffectHandle =TargetASC->ApplyGameplayEffectSpecToSelf(*GESpecHandle.Data.Get());

		const bool bIsInfinite = GESpecHandle.Data.Get()->Def.Get()->DurationPolicy == EGameplayEffectDurationType::Infinite;
		if (bIsInfinite && EffectRemovalPolicy == EEffectRemovalPolicy::RemoveOnEndOverlap)
		{
			ActiveEffectHandles.Add(ActiveEffectHandle, TargetASC);
		}
		else if (!bIsInfinite && bApplyEffectDestroy)
		{
			//效果应用时销毁
			Destroy();
		}
	}

}

void AYCNEffectActor::RemoveEffectsFromTarget(AActor* TargetActor, int32 InLevel)
{
	UAbilitySystemComponent* TargetASC = UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(TargetActor);
	if (!IsValid(TargetASC))return;

	TArray<FActiveGameplayEffectHandle>HandlesToRemove;
	for (TTuple<FActiveGameplayEffectHandle, UAbilitySystemComponent*>HandlePair : ActiveEffectHandles)
	{
		if (HandlePair.Value == TargetASC)
		{
			TargetASC->RemoveActiveGameplayEffect(HandlePair.Key, InLevel);
			HandlesToRemove.Add(HandlePair.Key);
		}
	}
	for (FActiveGameplayEffectHandle& Handle : HandlesToRemove)
	{
		if (ActiveEffectHandles.FindAndRemoveChecked(Handle))
		{
			ActiveEffectHandles.Remove(Handle);
		}
	}
}

void AYCNEffectActor::OnOverlap(AActor* TargetActor)
{
	if (TargetActor->ActorHasTag(FName("Enemy")) && !bApplyEffectToEnemy)return;//是敌人且不让用GA就返回

	if (EffectApplicationPolicy == EEffectApplicationPolicy::ApplyOnOverlap)
	{
		ApplyEffectToTarget(TargetActor, GameplayEffectClass);
	}
}

void AYCNEffectActor::OnEndOverlap(AActor* TargetActor, int32 InLevel)
{
	if (TargetActor->ActorHasTag(FName("Enemy")) && !bApplyEffectToEnemy)return;//是敌人且不让用GA就返回

	if (EffectApplicationPolicy == EEffectApplicationPolicy::ApplyOnEndOverlap)
	{
		ApplyEffectToTarget(TargetActor, GameplayEffectClass);
	}
	if (EffectRemovalPolicy == EEffectRemovalPolicy::RemoveOnEndOverlap)
	{
		RemoveEffectsFromTarget(TargetActor, InLevel);
	}
}
