
#pragma once

#include "NativeGameplayTags.h"

namespace YCNGameplayTags
{
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(YCN_WidgetStack_HUD);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(YCN_WidgetStack_Menu);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(YCN_WidgetStack_Modal);

	UE_DECLARE_GAMEPLAY_TAG_EXTERN(YCN_Widget_HUD);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(YCN_Widget_Message);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(YCN_Widget_Damage);

	//主要属性
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(YCN_Attributes_Primary_Strength);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(YCN_Attributes_Primary_Intelligence);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(YCN_Attributes_Primary_Resilience);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(YCN_Attributes_Primary_Vigor);

	//次要属性
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(YCN_Attributes_Secondary_Armor);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(YCN_Attributes_Secondary_ArmorPenetration);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(YCN_Attributes_Secondary_BlockChance);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(YCN_Attributes_Secondary_CriticalHitChance);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(YCN_Attributes_Secondary_CriticalHitDamage);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(YCN_Attributes_Secondary_CriticalHitResistance);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(YCN_Attributes_Secondary_HealthRegeneration);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(YCN_Attributes_Secondary_ManaRegeneration);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(YCN_Attributes_Secondary_MaxHealth);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(YCN_Attributes_Secondary_MaxMana);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(YCN_Attributes_Secondary_TestAttribute);

	//输入
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(YCN_Input_RightMouseButton);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(YCN_Input_LeftMouseButton);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(YCN_Input_1);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(YCN_Input_2);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(YCN_Input_3);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(YCN_Input_4);

	//技能
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(YCN_Ability_Attack);

	//伤害类型
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(YCN_Damage);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(YCN_Damage_Fire);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(YCN_Damage_Lightning);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(YCN_Damage_Spell);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(YCN_Damage_Physical);

	//抗性类型
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(YCN_Resistance_Fire);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(YCN_Resistance_Lightning);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(YCN_Resistance_Spell);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(YCN_Resistance_Physical);

	//所有伤害和抗性类型
	const TMap<FGameplayTag, FGameplayTag>& GetDamageAndResistanceTypes();

	//动画
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(YCN_HitReact);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(YCN_Montage_Attack_Weapon);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(YCN_Montage_Attack_RightHand);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(YCN_Montage_Attack_LeftHand);

}
