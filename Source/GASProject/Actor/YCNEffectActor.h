// Copyright © 2026 YuChangNian. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "GameplayEffectTypes.h"
#include "YCNEffectActor.generated.h"

class UGameplayEffect;
class UAbilitySystemComponent;

UENUM(BlueprintType)
enum class EEffectApplicationPolicy : uint8
{
	ApplyOnOverlap		UMETA(DisplayName = "重叠时应用"),
	ApplyOnEndOverlap	UMETA(DisplayName = "结束重叠时应用"),
	DoNotApply			UMETA(DisplayName = "不应用"),
};

UENUM(BlueprintType)
enum class EEffectRemovalPolicy : uint8
{
	RemoveOnOverlap		UMETA(DisplayName = "重叠时移除"),
	RemoveOnEndOverlap	UMETA(DisplayName = "结束重叠时移除"),
	DoNotRemove			UMETA(DisplayName = "不移除"),
};

UCLASS()
class GASPROJECT_API AYCNEffectActor : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AYCNEffectActor();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

protected:
	//游戏效果类
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "YCN|Effects")
	TSubclassOf<UGameplayEffect>GameplayEffectClass;

	//效果应用策略
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "YCN|Effects")
	EEffectApplicationPolicy EffectApplicationPolicy = EEffectApplicationPolicy::DoNotApply;

	//效果移除策略
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "YCN|Effects")
	EEffectRemovalPolicy EffectRemovalPolicy = EEffectRemovalPolicy::DoNotRemove;

	UPROPERTY(Transient)
	TMap<FActiveGameplayEffectHandle, UAbilitySystemComponent*>ActiveEffectHandles;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "YCN|Effects")
	float ActorLevel = 1.f;

	//是否对目标施加效果
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "YCN|Effects")
	bool bApplyEffectToEnemy = false;
	//应用就销毁
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "YCN|Effects")
	bool bApplyEffectDestroy = true;
protected:
	//应用效果到目标
	UFUNCTION(BlueprintCallable, Category = "YCN|Effects")
	void ApplyEffectToTarget(AActor* TargetActor, TSubclassOf<UGameplayEffect>InGameplayEffectClass);

	//将目标的效果移除
	UFUNCTION(BlueprintCallable, Category = "YCN|Effects")
	void RemoveEffectsFromTarget(AActor* TargetActor, int32 InLevel);

	//重叠
	UFUNCTION(BlueprintCallable, Category = "YCN|Effects")
	void OnOverlap(AActor* TargetActor);

	//结束重叠
	UFUNCTION(BlueprintCallable, Category = "YCN|Effects")
	void OnEndOverlap(AActor* TargetActor, int32 InLevel = 1);
};
