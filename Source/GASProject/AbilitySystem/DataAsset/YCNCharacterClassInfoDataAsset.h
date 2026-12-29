// Copyright © 2026 YuChangNian. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "YCNCharacterClassInfoDataAsset.generated.h"

class UGameplayEffect;
class UGameplayAbility;
class UCurveTable;

//角色职业
UENUM(BlueprintType)
enum class ECharacterClass : uint8
{
	None	UMETA(DisplayName = "None"),
	Mage	UMETA(DisplayName = "法师"),
	Warrior	UMETA(DisplayName = "战士"),
	Ranger	UMETA(DisplayName = "射手")
};

//角色默认信息
USTRUCT(BlueprintType)
struct FCharacterClassDefaultInfo
{
	GENERATED_BODY()

	//主要属性
	UPROPERTY(EditDefaultsOnly, Category = "YCN Class Default")
	TSubclassOf<UGameplayEffect>PrimaryAttributes;

	//所拥有的能力
	UPROPERTY(EditDefaultsOnly, Category = "YCN Class Default")
	TArray<TSubclassOf<UGameplayAbility>>StartupAbilities;
};

UCLASS()
class GASPROJECT_API UYCNCharacterClassInfoDataAsset : public UDataAsset
{
	GENERATED_BODY()
	
public:
	//角色职业信息容器
	UPROPERTY(EditDefaultsOnly, Category = "Character Class Default")
	TMap<ECharacterClass, FCharacterClassDefaultInfo>CharacterClassInformation;

	//次要属性
	UPROPERTY(EditDefaultsOnly, Category = "Attribute")
	TSubclassOf<UGameplayEffect>SecondaryAttributes;
	//核心属性
	UPROPERTY(EditDefaultsOnly, Category = "Attribute")
	TSubclassOf<UGameplayEffect>CoreAttributes;
	//能力列表
	UPROPERTY(EditDefaultsOnly, Category = "GameplayAbility")
	TArray<TSubclassOf<UGameplayAbility>>Abilities;

	UPROPERTY(EditDefaultsOnly, Category = "Damage")
	TObjectPtr<UCurveTable>DamageCalculationCoefficients;
public:
	//根据角色职业获取角色默认信息
	FCharacterClassDefaultInfo GetCharacterDefaultInfo(ECharacterClass InCharacterClass);
};
