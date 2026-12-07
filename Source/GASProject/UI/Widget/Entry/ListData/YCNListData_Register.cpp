// Copyright © 2026 YuChangNian. All Rights Reserved.

#include "GASProject/UI/Widget/Entry/ListData/YCNListData_Register.h"
#include "GASProject/UI/Widget/Entry/ListData/YCNListData_Value.h"
#include "GASProject/UI/Widget/Entry/ListData/YCNListData_Text.h"

void UYCNListData_Register::InitRegisterData()
{
	InitAttributesList();
}

void UYCNListData_Register::InitAttributesList()
{
	//属性点
	UYCNListData_Value* AttritbutePoints = NewObject<UYCNListData_Value>(this);
	CreateValueData(AttritbutePoints, FName("AttritbutePoints"), FText::FromString(TEXT("属性点")), 2);
	RegisterDataList.Add(AttritbutePoints);

	//主要属性
	UYCNListData_Text* PrimaryAttributes = NewObject<UYCNListData_Text>(this);
	CreateTextData(PrimaryAttributes, FName("PrimaryAttributes"), FText::FromString(TEXT("主要属性")));
	RegisterDataList.Add(PrimaryAttributes);

	//力量
	UYCNListData_ModValue* Strength = NewObject<UYCNListData_ModValue>(this);
	CreateModValueData(Strength, FName("Strength"), FText::FromString(TEXT("力量")), 2);
	RegisterDataList.Add(Strength);

	//智力
	UYCNListData_ModValue* Intelligence = NewObject<UYCNListData_ModValue>(this);
	CreateModValueData(Intelligence, FName("Intelligence"), FText::FromString(TEXT("智力")), 2);
	RegisterDataList.Add(Intelligence);

	//耐力
	UYCNListData_ModValue* Resilience = NewObject<UYCNListData_ModValue>(this);
	CreateModValueData(Resilience, FName("Resilience"), FText::FromString(TEXT("耐力")), 2);
	RegisterDataList.Add(Resilience);

	//活力
	UYCNListData_ModValue* Vigor = NewObject<UYCNListData_ModValue>(this);
	CreateModValueData(Vigor, FName("Vigor"), FText::FromString(TEXT("活力")), 2);
	RegisterDataList.Add(Vigor);

	//次要属性
	UYCNListData_Text* SecondaryAttributes = NewObject<UYCNListData_Text>(this);
	CreateTextData(SecondaryAttributes, FName("SecondaryAttributes"), FText::FromString(TEXT("次要属性")));
	RegisterDataList.Add(SecondaryAttributes);

	//物理防御
	UYCNListData_Value* Armor = NewObject<UYCNListData_Value>(this);
	CreateValueData(Armor, FName("Armor"), FText::FromString(TEXT("物理防御")), 2);
	RegisterDataList.Add(Armor);

	//物理穿透
	UYCNListData_Value* ArmorPenetration = NewObject<UYCNListData_Value>(this);
	CreateValueData(ArmorPenetration, FName("ArmorPenetration"), FText::FromString(TEXT("物理穿透")), 2);
	RegisterDataList.Add(ArmorPenetration);

	//格挡率
	UYCNListData_Value* BlockChance = NewObject<UYCNListData_Value>(this);
	CreateValueData(BlockChance, FName("BlockChance"), FText::FromString(TEXT("格挡率")), 2);
	RegisterDataList.Add(BlockChance);

	//暴击率
	UYCNListData_Value* CriticalHitChance = NewObject<UYCNListData_Value>(this);
	CreateValueData(CriticalHitChance, FName("CriticalHitChance"), FText::FromString(TEXT("暴击率")), 2);
	RegisterDataList.Add(CriticalHitChance);

	//暴击伤害
	UYCNListData_Value* CriticalHitDamage = NewObject<UYCNListData_Value>(this);
	CreateValueData(CriticalHitDamage, FName("CriticalHitDamage"), FText::FromString(TEXT("暴击伤害")), 2);
	RegisterDataList.Add(CriticalHitDamage);

	//暴击抗性
	UYCNListData_Value* CriticalHitResistance = NewObject<UYCNListData_Value>(this);
	CreateValueData(CriticalHitResistance, FName("CriticalHitResistance"), FText::FromString(TEXT("暴击抗性")), 2);
	RegisterDataList.Add(CriticalHitResistance);

	//生命回复
	UYCNListData_Value* HealthRegeneration = NewObject<UYCNListData_Value>(this);
	CreateValueData(HealthRegeneration, FName("HealthRegeneration"), FText::FromString(TEXT("生命回复")), 2);
	RegisterDataList.Add(HealthRegeneration);

	//魔法回复
	UYCNListData_Value* ManaRegeneration = NewObject<UYCNListData_Value>(this);
	CreateValueData(ManaRegeneration, FName("ManaRegeneration"), FText::FromString(TEXT("魔法回复")), 2);
	RegisterDataList.Add(ManaRegeneration);

	//最大生命值
	UYCNListData_Value* MaxHealth = NewObject<UYCNListData_Value>(this);
	CreateValueData(MaxHealth, FName("MaxHealth"), FText::FromString(TEXT("最大生命值")), 2);
	RegisterDataList.Add(MaxHealth);

	//最大魔法值
	UYCNListData_Value* MaxMana = NewObject<UYCNListData_Value>(this);
	CreateValueData(MaxMana, FName("MaxMana"), FText::FromString(TEXT("最大魔法值")), 2);
	RegisterDataList.Add(MaxMana);

	//测试属性
	UYCNListData_Value* TestAttribute = NewObject<UYCNListData_Value>(this);
	CreateValueData(TestAttribute, FName("TestAttribute"), FText::FromString(TEXT("测试属性")), 2);
	RegisterDataList.Add(TestAttribute);
}

void UYCNListData_Register::CreateTextData(UYCNListData_Text* InData, const FName& InDataID, const FText& InDisplayText)
{
	InData->SetDataID(InDataID);
	InData->SetDataDisplayText(InDisplayText);
}

void UYCNListData_Register::CreateValueData(UYCNListData_Value* InData, const FName& InDataID, const FText& InDisplayText, int32 InDataDefaultValue)
{
	InData->SetDataID(InDataID);
	InData->SetDataDisplayText(InDisplayText);
	InData->SetDataDefaultValue(InDataDefaultValue);
}

void UYCNListData_Register::CreateModValueData(UYCNListData_ModValue* InData, const FName& InDataID, const FText& InDisplayText, int32 InDataDefaultValue)
{
	InData->SetDataID(InDataID);
	InData->SetDataDisplayText(InDisplayText);
	InData->SetDataDefaultValue(InDataDefaultValue);
}
