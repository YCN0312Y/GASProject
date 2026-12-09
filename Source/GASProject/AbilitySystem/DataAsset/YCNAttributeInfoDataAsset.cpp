// Copyright © 2026 YuChangNian. All Rights Reserved.

#include "GASProject/AbilitySystem/DataAsset/YCNAttributeInfoDataAsset.h"

#include "GASProject/DebugHelpper/YCNDebugHelpper.h"

FYCNAttributeInfoEntry UYCNAttributeInfoDataAsset::FindAttributeInfoForTag(const FGameplayTag& InAttributeTag, bool bLogNotFound)
{
	const FYCNAttributeInfoEntry* FoundInfo = AttributeInfo.FindByPredicate(
		[&InAttributeTag](const FYCNAttributeInfoEntry& Info)
		{
			return Info.AttributeTag.MatchesTagExact(InAttributeTag);
		});

	if (FoundInfo) return *FoundInfo;
	
	if (bLogNotFound)
	{
		FString ErrorMessage = FString::Printf(TEXT("在 AttributeInfo 中找不到 AttributeTag[% s] 的信息"), *InAttributeTag.ToString(), *GetNameSafe(this));
		Debug::PrintLog(ErrorMessage, ELogVerbosity::Error);
	}

	return FYCNAttributeInfoEntry();
}
