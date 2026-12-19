// Copyright © 2026 YuChangNian. All Rights Reserved.

#include "GASProject/Input/DataAsset/YCNInputConfigDataAsset.h"

#include "GASProject/DebugHelpper/YCNDebugHelpper.h"

const UInputAction* UYCNInputConfigDataAsset::FindAbilityInputActionForTag(UPARAM(meta = (Categories = "YCN.Input")) const FGameplayTag& InInputTag) const
{
    const FYCNInputAction* FoundAction = AbilityInputActions.FindByPredicate(
        [&InInputTag](const FYCNInputAction& Entry)
        {
            return Entry.InputTag.MatchesTagExact(InInputTag);
        });

    if (!FoundAction)
    {
        FString Message = FString::Printf(TEXT("标签为：%s的FoundAction无效"), *InInputTag.ToString());
        Debug::PrintLog(Message, ELogVerbosity::Error);
    }
    return FoundAction ? FoundAction->InputAction : nullptr;
}
