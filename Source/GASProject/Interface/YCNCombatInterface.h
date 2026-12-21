// Copyright © 2026 YuChangNian. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "YCNCombatInterface.generated.h"

class UAnimMontage;

UINTERFACE(MinimalAPI, BlueprintType)
class UYCNCombatInterface : public UInterface
{
	GENERATED_BODY()
};

class GASPROJECT_API IYCNCombatInterface
{
	GENERATED_BODY()

public:
	virtual int32 GetActorLevel() { return 0; }

	virtual FVector GetCombatSocketLocation() { return FVector(); }

	UFUNCTION(BlueprintCallable, BlueprintImplementableEvent, Category = "YCNC|CombatInterface")
	void UpdateFacingTarget(const FVector& Target);

	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "YCNC|CombatInterface")
	UAnimMontage* GetHitReactAnimMontage();

	virtual void Death() = 0;
};
