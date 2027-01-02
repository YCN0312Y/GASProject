
#include "GameplayTag/YCNGameplayTags.h"

namespace YCNGameplayTags
{
	UE_DEFINE_GAMEPLAY_TAG(YCN_WidgetStack_HUD, "YCN.WidgetStack.HUD");
	UE_DEFINE_GAMEPLAY_TAG(YCN_WidgetStack_Menu, "YCN.WidgetStack.Menu");
	UE_DEFINE_GAMEPLAY_TAG(YCN_WidgetStack_Modal, "YCN.WidgetStack.Modal");
	
	UE_DEFINE_GAMEPLAY_TAG(YCN_Widget_HUD, "YCN.Widget.HUD");
	UE_DEFINE_GAMEPLAY_TAG(YCN_Widget_Message, "YCN.Widget.Message");
	UE_DEFINE_GAMEPLAY_TAG(YCN_Widget_Damage, "YCN.Widget.Damage");

	//主要属性
	UE_DEFINE_GAMEPLAY_TAG(YCN_Attributes_Primary_Strength, "YCN.Attributes.Primary.Strength");
	UE_DEFINE_GAMEPLAY_TAG(YCN_Attributes_Primary_Intelligence, "YCN.Attributes.Primary.Intelligence");
	UE_DEFINE_GAMEPLAY_TAG(YCN_Attributes_Primary_Resilience, "YCN.Attributes.Primary.Resilience");
	UE_DEFINE_GAMEPLAY_TAG(YCN_Attributes_Primary_Vigor, "YCN.Attributes.Primary.Vigor");

	//次要属性
	UE_DEFINE_GAMEPLAY_TAG(YCN_Attributes_Secondary_Armor, "YCN.Attributes.Secondary.Armor");
	UE_DEFINE_GAMEPLAY_TAG(YCN_Attributes_Secondary_ArmorPenetration, "YCN.Attributes.Secondary.ArmorPenetration");
	UE_DEFINE_GAMEPLAY_TAG(YCN_Attributes_Secondary_BlockChance, "YCN.Attributes.Secondary.BlockChance");
	UE_DEFINE_GAMEPLAY_TAG(YCN_Attributes_Secondary_CriticalHitChance, "YCN.Attributes.Secondary.CriticalHitChance");
	UE_DEFINE_GAMEPLAY_TAG(YCN_Attributes_Secondary_CriticalHitDamage, "YCN.Attributes.Secondary.CriticalHitDamage");
	UE_DEFINE_GAMEPLAY_TAG(YCN_Attributes_Secondary_CriticalHitResistance, "YCN.Attributes.Secondary.CriticalHitResistance");
	UE_DEFINE_GAMEPLAY_TAG(YCN_Attributes_Secondary_HealthRegeneration, "YCN.Attributes.Secondary.HealthRegeneration");
	UE_DEFINE_GAMEPLAY_TAG(YCN_Attributes_Secondary_ManaRegeneration, "YCN.Attributes.Secondary.ManaRegeneration");
	UE_DEFINE_GAMEPLAY_TAG(YCN_Attributes_Secondary_MaxHealth, "YCN.Attributes.Secondary.MaxHealth");
	UE_DEFINE_GAMEPLAY_TAG(YCN_Attributes_Secondary_MaxMana, "YCN.Attributes.Secondary.MaxMana");
	UE_DEFINE_GAMEPLAY_TAG(YCN_Attributes_Secondary_TestAttribute, "YCN.Attributes.Secondary.TestAttribute");

	//输入
	UE_DEFINE_GAMEPLAY_TAG(YCN_Input_RightMouseButton, "YCN.Input.RightMouseButton");
	UE_DEFINE_GAMEPLAY_TAG(YCN_Input_LeftMouseButton, "YCN.Input.LeftMouseButton");
	UE_DEFINE_GAMEPLAY_TAG(YCN_Input_1, "YCN.Input.1");
	UE_DEFINE_GAMEPLAY_TAG(YCN_Input_2, "YCN.Input.2");
	UE_DEFINE_GAMEPLAY_TAG(YCN_Input_3, "YCN.Input.3");
	UE_DEFINE_GAMEPLAY_TAG(YCN_Input_4, "YCN.Input.4");

	//能力
	UE_DEFINE_GAMEPLAY_TAG(YCN_Ability_Attack, "YCN.Ability.Attack");

	//伤害
	UE_DEFINE_GAMEPLAY_TAG(YCN_Damage, "YCN.Damage");
	UE_DEFINE_GAMEPLAY_TAG(YCN_Damage_Fire, "YCN.Damage.Fire");
	UE_DEFINE_GAMEPLAY_TAG(YCN_Damage_Lightning, "YCN.Damage.Lightning");
	UE_DEFINE_GAMEPLAY_TAG(YCN_Damage_Spell, "YCN.Damage.Spell");
	UE_DEFINE_GAMEPLAY_TAG(YCN_Damage_Physical, "YCN.Damage.Physical");

	//抗性类型
	UE_DEFINE_GAMEPLAY_TAG(YCN_Resistance_Fire, "YCN.Resistance.Fire");
	UE_DEFINE_GAMEPLAY_TAG(YCN_Resistance_Lightning, "YCN.Resistance.Lightning");
	UE_DEFINE_GAMEPLAY_TAG(YCN_Resistance_Spell, "YCN.Resistance.Spell");
	UE_DEFINE_GAMEPLAY_TAG(YCN_Resistance_Physical, "YCN.Resistance.Physical");

	const TMap<FGameplayTag, FGameplayTag>& GetDamageAndResistanceTypes()
	{
		static const TMap<FGameplayTag, FGameplayTag> DamageAndResistanceTypes =
		{
			{ YCN_Damage_Fire,      YCN_Resistance_Fire },
			{ YCN_Damage_Lightning, YCN_Resistance_Lightning },
			{ YCN_Damage_Spell,     YCN_Resistance_Spell },
			{ YCN_Damage_Physical,  YCN_Resistance_Physical }
		};
		return DamageAndResistanceTypes;
	}

	//插槽
	UE_DEFINE_GAMEPLAY_TAG(YCN_CombatSocket_Weapon, "YCN.CombatSocket.Weapon");//武器
	UE_DEFINE_GAMEPLAY_TAG(YCN_CombatSocket_RightHand, "YCN.CombatSocket.RightHand");//右手
	UE_DEFINE_GAMEPLAY_TAG(YCN_CombatSocket_LeftHand, "YCN.CombatSocket.LeftHand");//左手

	//动画
	UE_DEFINE_GAMEPLAY_TAG(YCN_HitReact, "YCN.HitReact");//受击

	//蒙太奇
	UE_DEFINE_GAMEPLAY_TAG(YCN_Montage_Attack_1, "YCN.Montage.Attack.1");
	UE_DEFINE_GAMEPLAY_TAG(YCN_Montage_Attack_2, "YCN.Montage.Attack.2");
	UE_DEFINE_GAMEPLAY_TAG(YCN_Montage_Attack_3, "YCN.Montage.Attack.3");
	UE_DEFINE_GAMEPLAY_TAG(YCN_Montage_Attack_4, "YCN.Montage.Attack.4");
}