// Copyright © 2026 YuChangNian. All Rights Reserved.

#include "AbilitySystem/DataAsset/YCNCharacterClassInfoDataAsset.h"

FCharacterClassDefaultInfo UYCNCharacterClassInfoDataAsset::GetCharacterDefaultInfo(ECharacterClass InCharacterClass)
{
	if (CharacterClassInformation.Contains(InCharacterClass))
	{
		return CharacterClassInformation.FindRef(InCharacterClass);
	}
	return FCharacterClassDefaultInfo();
}
