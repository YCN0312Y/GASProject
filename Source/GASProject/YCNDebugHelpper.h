#pragma once

#include "CoreMinimal.h"
#include "Engine/Engine.h"

DECLARE_LOG_CATEGORY_EXTERN(LogYCNGAS, Display, All);

namespace Debug
{
    inline void Print(const FString& InMessage)
    {
        if (GEngine)
        {
            GEngine->AddOnScreenDebugMessage(
                -1,
                5.0f,
                FColor::MakeRandomColor(),
                InMessage
            );
        }
    }

    inline void PrintLog(
        const FString& InMessage,
        ELogVerbosity::Type Verbosity = ELogVerbosity::Warning)
    {
        switch (Verbosity)
        {
        case ELogVerbosity::Warning:
            UE_LOG(LogYCNGAS, Warning, TEXT("%s"), *InMessage);
            break;

        case ELogVerbosity::Error:
            UE_LOG(LogYCNGAS, Error, TEXT("%s"), *InMessage);
            break;
        }
    }
}