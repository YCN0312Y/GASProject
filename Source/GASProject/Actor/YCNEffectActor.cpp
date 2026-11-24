// Copyright © 2026 YuChangNian. All Rights Reserved.

#include "GASProject/Actor/YCNEffectActor.h"
#include "AbilitySystemInterface.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "GASProject/Components/YCNAbilitySystemComponent.h"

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
	UAbilitySystemComponent* TargetASC = UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(TargetActor);
	if (!IsValid(TargetASC) || !InGameplayEffectClass)return;

	FGameplayEffectContextHandle GEContextHandle = TargetASC->MakeEffectContext();
	GEContextHandle.AddSourceObject(this);
	FGameplayEffectSpecHandle GESpecHandle =  TargetASC->MakeOutgoingSpec(InGameplayEffectClass,1.f,GEContextHandle);
	TargetASC->ApplyGameplayEffectSpecToSelf(*GESpecHandle.Data.Get());
}
