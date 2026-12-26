#pragma once

#include "GameplayEffectTypes.h"
#include "YCNStructType.generated.h"

USTRUCT(BlueprintType)
struct FYCNGameplayEffectContext : public FGameplayEffectContext
{
	GENERATED_BODY()

	virtual UScriptStruct* GetScriptStruct()const
	{
		return StaticStruct();
	}
	virtual bool NetSerialize(FArchive& Ar, class UPackageMap* Map, bool& bOutSuccess)override;

	virtual FYCNGameplayEffectContext* Duplicate() const
	{
		FYCNGameplayEffectContext* NewContext = new FYCNGameplayEffectContext();
		*NewContext = *this;
		if (GetHitResult())
		{
			NewContext->AddHitResult(*GetHitResult(), true);
		}
		return NewContext;
	}

	void SetIsBlackedHit(bool bInIsBlackedHit) { bIsBlackedHit = bInIsBlackedHit; }
	void SetIsCriticalHit(bool bInIsCriticalHit) { bIsCriticalHit = bInIsCriticalHit; }

	bool IsBlackedHit()const { return bIsBlackedHit; }
	bool IsCriticalHit()const { return bIsCriticalHit; }
protected:
	//是否被格挡
	UPROPERTY()
	bool bIsBlackedHit = false;
	//是否触发暴击
	UPROPERTY()
	bool bIsCriticalHit = false;
};

template<>
struct TStructOpsTypeTraits<FYCNGameplayEffectContext> : public TStructOpsTypeTraitsBase2<FYCNGameplayEffectContext>
{
	enum
	{
		WithNetSerializer = true,
		WithCopy = true
	};
};