// Copyright © 2026 YuChangNian. All Rights Reserved.

#include "UI/Widget/Entry/ListData/YCNListData_Register.h"
#include "UI/Widget/Entry/ListData/YCNListData_Value.h"
#include "UI/Widget/Entry/ListData/YCNListData_Text.h"
#include "GameplayTag/YCNGameplayTags.h"

void UYCNListData_Register::InitRegisterData()
{
	InitAttributesList();
}

UYCNListData_Base* UYCNListData_Register::FindDataByTag(const FGameplayTag& InTag) const
{
	if (const TObjectPtr<UYCNListData_Base>* Found = TagToDataMap.Find(InTag))
	{
		return Found->Get();
	}
	return nullptr;
}

void UYCNListData_Register::InitAttributesList()
{
	//属性点
	CreateValueData(FName("AttributePoints"), FGameplayTag(), FText::FromString(TEXT("属性点")));

	//主要属性
	CreateTextData(FName("PrimaryAttributes"), FText::FromString(TEXT("主要属性")));
	CreateModValueData(FName("Strength"), YCNGameplayTags::YCN_Attributes_Primary_Strength, FText::FromString(TEXT("力量")));
	CreateModValueData(FName("Intelligence"), YCNGameplayTags::YCN_Attributes_Primary_Intelligence, FText::FromString(TEXT("智力")));
	CreateModValueData(FName("Resilience"), YCNGameplayTags::YCN_Attributes_Primary_Resilience, FText::FromString(TEXT("耐力")));
	CreateModValueData(FName("Vigor"), YCNGameplayTags::YCN_Attributes_Primary_Vigor, FText::FromString(TEXT("活力")));

	//次要属性
	CreateTextData(FName("SecondaryAttributes"), FText::FromString(TEXT("次要属性")));
	CreateValueData(FName("Armor"), YCNGameplayTags::YCN_Attributes_Secondary_Armor, FText::FromString(TEXT("防御力")));
	CreateValueData(FName("ArmorPenetration"), YCNGameplayTags::YCN_Attributes_Secondary_ArmorPenetration, FText::FromString(TEXT("物理穿透")));
	CreateValueData(FName("BlockChance"), YCNGameplayTags::YCN_Attributes_Secondary_BlockChance, FText::FromString(TEXT("格挡率")));
	CreateValueData(FName("CriticalHitChance"), YCNGameplayTags::YCN_Attributes_Secondary_CriticalHitChance, FText::FromString(TEXT("暴击率")));
	CreateValueData(FName("CriticalHitDamage"), YCNGameplayTags::YCN_Attributes_Secondary_CriticalHitDamage, FText::FromString(TEXT("暴击伤害")));
	CreateValueData(FName("CriticalHitResistance"), YCNGameplayTags::YCN_Attributes_Secondary_CriticalHitResistance, FText::FromString(TEXT("暴击抗性")));
	CreateValueData(FName("HealthRegeneration"), YCNGameplayTags::YCN_Attributes_Secondary_HealthRegeneration, FText::FromString(TEXT("生命回复")));
	CreateValueData(FName("ManaRegeneration"), YCNGameplayTags::YCN_Attributes_Secondary_ManaRegeneration, FText::FromString(TEXT("法力回复")));
	CreateValueData(FName("MaxHealth"), YCNGameplayTags::YCN_Attributes_Secondary_MaxHealth, FText::FromString(TEXT("最大生命值")));
	CreateValueData(FName("MaxMana"), YCNGameplayTags::YCN_Attributes_Secondary_MaxMana, FText::FromString(TEXT("最大魔法值")));

	CreateValueData(FName("FireResistance"), YCNGameplayTags::YCN_Resistance_Fire, FText::FromString(TEXT("火属性抗性")));
	CreateValueData(FName("LightningResistance"), YCNGameplayTags::YCN_Resistance_Lightning, FText::FromString(TEXT("雷属性抗性")));
	CreateValueData(FName("SpellResistance"), YCNGameplayTags::YCN_Resistance_Spell, FText::FromString(TEXT("法术抗性")));
	CreateValueData(FName("PhysicalResistance"), YCNGameplayTags::YCN_Resistance_Physical, FText::FromString(TEXT("物理抗性")));
}

void UYCNListData_Register::Create(UYCNListData_Base* InData, const FName& InDataID, const FText& InDisplayText, const FGameplayTag& InAttributeTag)
{
	InData->SetDataID(InDataID);
	InData->SetDataDisplayText(InDisplayText);

	RegisterDataList.Add(InData);
	if (InAttributeTag.IsValid())
	{
		InData->SetDataTag(InAttributeTag);
		TagToDataMap.Add(InAttributeTag, InData);
	}
}

void UYCNListData_Register::CreateTextData(const FName& InDataID, const FText& InDisplayText)
{
	UYCNListData_Text* NewData = NewObject<UYCNListData_Text>(this);
	Create(NewData, InDataID, InDisplayText);
}

void UYCNListData_Register::CreateValueData(const FName& InDataID, const FGameplayTag& InAttributeTag, const FText& InDisplayText)
{
	UYCNListData_Value* NewData = NewObject<UYCNListData_Value>(this);
	Create(NewData, InDataID, InDisplayText, InAttributeTag);
}

void UYCNListData_Register::CreateModValueData(const FName& InDataID, const FGameplayTag& InAttributeTag, const FText& InDisplayText)
{
	UYCNListData_ModValue* NewData = NewObject<UYCNListData_ModValue>(this);
	Create(NewData, InDataID, InDisplayText, InAttributeTag);
}