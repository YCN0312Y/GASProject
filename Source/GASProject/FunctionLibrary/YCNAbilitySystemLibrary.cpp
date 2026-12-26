// Copyright © 2026 YuChangNian. All Rights Reserved.

#include "FunctionLibrary/YCNAbilitySystemLibrary.h"
#include "Kismet/GameplayStatics.h"
#include "Gameplay/YCNGameModeBase.h"
#include "AbilitySystem/Components/YCNAbilitySystemComponent.h"
#include "YCNStructType.h"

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
	if (!IsValid(InASC) || !GetCharacterClassInfoData(WorldContextObject)) return;

	const FCharacterClassDefaultInfo ClassDefaultInfo = GetCharacterClassInfoData(WorldContextObject)->GetCharacterDefaultInfo(InCharacterClass);

	ApplyGESpecToSelf(ClassDefaultInfo.PrimaryAttributes, Level, InASC);//主要
	ApplyGESpecToSelf(GetCharacterClassInfoData(WorldContextObject)->SecondaryAttributes, Level, InASC);//次要
	ApplyGESpecToSelf(GetCharacterClassInfoData(WorldContextObject)->CoreAttributes, Level, InASC);//核心
}

//游戏给对应Actor的ASC的能力列表添加能力
void UYCNAbilitySystemLibrary::GiveStartupAbilities(const UObject* WorldContextObject, UAbilitySystemComponent* InASC)
{
	if (!IsValid(InASC) || !GetCharacterClassInfoData(WorldContextObject)) return;

	//遍历数据资产中的能力列表
	for (TSubclassOf<UGameplayAbility>AbilityClass : GetCharacterClassInfoData(WorldContextObject)->Abilities)
	{
		FGameplayAbilitySpec AbilitySpec = FGameplayAbilitySpec(AbilityClass, 1);
		InASC->GiveAbility(AbilitySpec);
	}
}

UYCNCharacterClassInfoDataAsset* UYCNAbilitySystemLibrary::GetCharacterClassInfoData(const UObject* WorldContextObject)
{
	const AYCNGameModeBase* YCNGM = Cast<AYCNGameModeBase>(UGameplayStatics::GetGameMode(WorldContextObject));
	if (!IsValid(YCNGM) || !IsValid(YCNGM->CharacterClassInfo)) return nullptr;

	return YCNGM->CharacterClassInfo;
}

bool UYCNAbilitySystemLibrary::IsBlockedHit(const FGameplayEffectContextHandle& InEffectContextHandle)
{
	if (const FYCNGameplayEffectContext* YCNEffectContext = static_cast<const FYCNGameplayEffectContext*>(InEffectContextHandle.Get()))
	{
		return YCNEffectContext->IsBlackedHit();
	}
	return false;
}

bool UYCNAbilitySystemLibrary::IsCriticalHit(const FGameplayEffectContextHandle& InEffectContextHandle)
{
	if (const FYCNGameplayEffectContext* YCNEffectContext = static_cast<const FYCNGameplayEffectContext*>(InEffectContextHandle.Get()))
	{
		return YCNEffectContext->IsCriticalHit();
	}
	return false;
}

void UYCNAbilitySystemLibrary::SetIsBlockedHit(FGameplayEffectContextHandle& InEffectContextHandle, bool bInIsBlockedHit)
{
	if (FYCNGameplayEffectContext* YCNEffectContext = static_cast<FYCNGameplayEffectContext*>(InEffectContextHandle.Get()))
	{
		YCNEffectContext->SetIsBlackedHit(bInIsBlockedHit);
	}
}

void UYCNAbilitySystemLibrary::SetIsCriticalHit(FGameplayEffectContextHandle& InEffectContextHandle, bool bInIsCriticalHit)
{
	if (FYCNGameplayEffectContext* YCNEffectContext = static_cast<FYCNGameplayEffectContext*>(InEffectContextHandle.Get()))
	{
		YCNEffectContext->SetIsCriticalHit(bInIsCriticalHit);
	}
}
