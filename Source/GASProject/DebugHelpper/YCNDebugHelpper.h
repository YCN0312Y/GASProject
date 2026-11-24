#pragma once

#include "CoreMinimal.h"

DEFINE_LOG_CATEGORY_STATIC(LogYCNGAS, Display, All);

namespace Debug
{
	inline void Print(const FString& InMessage)
	{
		if (GEngine)
		{
			GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::MakeRandomColor(), InMessage);
		}
	}
	inline void PrintLog(const FString& InMessage)
	{
		UE_LOG(LogYCNGAS, Warning, TEXT("%s"), *InMessage);
	}
}