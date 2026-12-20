// Copyright © 2026 YuChangNian. All Rights Reserved.

#include "FunctionLibrary/YCNAbilitySystemLibrary.h"
#include "Kismet/GameplayStatics.h"
#include "Gameplay/YCNGameModeBase.h"
#include "AbilitySystem/Components/YCNAbilitySystemComponent.h"

void UYCNAbilitySystemLibrary::ApplyGESpecToSelf(TSubclassOf<UGameplayEffect> InGE, float Level, UAbilitySystemComponent* InASC)
{
	if (!IsValid(InASC) || !InGE) return;

	FGameplayEffectContextHandle ContextHandle = InASC->MakeEffectContext();
	ContextHandle.AddSourceObject(InASC->GetAvatarActor());

	const FGameplayEffectSpecHandle SpecHandle = InASC->MakeOutgoingSpec(InGE, Level, ContextHandle);
	if (SpecHandle.IsValid())
	{
		InASC->ApplyGameplayEffectSpecToSelf(*SpecHandle.Data.Get());
	}
}

void UYCNAbilitySystemLibrary::InitEnemyDefaultAttributes(const UObject* WorldContextObject, UAbilitySystemComponent* InASC, ECharacterClass InCharacterClass, float Level)
{
	if (!IsValid(InASC)) return;

	const AYCNGameModeBase* YCNGM = Cast<AYCNGameModeBase>(UGameplayStatics::GetGameMode(WorldContextObject));
	if (!IsValid(YCNGM) || !IsValid(YCNGM->CharacterClassInfo)) return;

	const FCharacterClassDefaultInfo ClassDefaultInfo = YCNGM->CharacterClassInfo->GetCharacterDefaultInfo(InCharacterClass);

	ApplyGESpecToSelf(ClassDefaultInfo.PrimaryAttributes, Level, InASC);//主要
	ApplyGESpecToSelf(YCNGM->CharacterClassInfo->SecondaryAttributes, Level, InASC);//次要
	ApplyGESpecToSelf(YCNGM->CharacterClassInfo->CoreAttributes, Level, InASC);//核心
}
