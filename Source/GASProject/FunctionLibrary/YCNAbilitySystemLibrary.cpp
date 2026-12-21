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

//初始化敌人默认属性
void UYCNAbilitySystemLibrary::InitDefaultAttributes(const UObject* WorldContextObject, UAbilitySystemComponent* InASC, ECharacterClass InCharacterClass, float Level)
{
	if (!IsValid(InASC)) return;

	const AYCNGameModeBase* YCNGM = Cast<AYCNGameModeBase>(UGameplayStatics::GetGameMode(WorldContextObject));
	if (!IsValid(YCNGM) || !IsValid(YCNGM->CharacterClassInfo)) return;

	const FCharacterClassDefaultInfo ClassDefaultInfo = YCNGM->CharacterClassInfo->GetCharacterDefaultInfo(InCharacterClass);

	ApplyGESpecToSelf(ClassDefaultInfo.PrimaryAttributes, Level, InASC);//主要
	ApplyGESpecToSelf(YCNGM->CharacterClassInfo->SecondaryAttributes, Level, InASC);//次要
	ApplyGESpecToSelf(YCNGM->CharacterClassInfo->CoreAttributes, Level, InASC);//核心
}

//游戏给对应Actor的ASC的能力列表添加能力
void UYCNAbilitySystemLibrary::GiveStartupAbilities(const UObject* WorldContextObject, UAbilitySystemComponent* InASC)
{
	if (!IsValid(InASC)) return;

	const AYCNGameModeBase* YCNGM = Cast<AYCNGameModeBase>(UGameplayStatics::GetGameMode(WorldContextObject));
	if (!IsValid(YCNGM) || !IsValid(YCNGM->CharacterClassInfo)) return;

	//遍历数据资产中的能力列表
	for (TSubclassOf<UGameplayAbility>AbilityClass : YCNGM->CharacterClassInfo->Abilities)
	{
		FGameplayAbilitySpec AbilitySpec = FGameplayAbilitySpec(AbilityClass, 1);
		InASC->GiveAbility(AbilitySpec);
	}
}
