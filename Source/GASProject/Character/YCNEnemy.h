// Copyright © 2026 YuChangNian. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Character/YCNCharacterBase.h"
#include "Interface/YCNEnemyInterface.h"
#include "UI/WidgetData/YCNWidgetData_HUD.h"
#include "AbilitySystem/DataAsset/YCNCharacterClassInfoDataAsset.h"
#include "YCNEnemy.generated.h"

class UWidgetComponent;
class UBehaviorTree;
class AYCNAIController;

UCLASS()
class GASPROJECT_API AYCNEnemy : public AYCNCharacterBase, public IYCNEnemyInterface
{
	GENERATED_BODY()

public:
	AYCNEnemy();

protected:
	virtual void BeginPlay() override;

	virtual void PossessedBy(AController* NewController) override;

	virtual void InitAbilityActorInfo()override;

	//初始化默认属性集
	virtual void InitializeDefaultAttributes()const override;

	//死亡
	virtual void Death()override;

	virtual void Multicast_Death_Implementation() override;

public:
	/* Begin IYCNEnemy Interface */
	//高亮Actor
	virtual void HighLightActor()override;
	//取消高亮
	virtual void UnHighLightActor()override;
	//设置攻击目标
	virtual void SetAttackTarget_Implementation(AActor* InAttackTarget)override;
	//获取攻击目标
	virtual AActor* GetAttackTarget_Implementation()const override;

	/* Begin IYCNCombat Interface */
	//获取等级
	virtual int32 GetActorLevel()override;

private:
	//敌人等级
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "YCN", meta = (AllowPrivateAccess = "true"))
	int32 Level = 1;

protected:
	//生命条
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<UWidgetComponent> HealthBar;
	//行为树
	UPROPERTY(EditDefaultsOnly, Category = "YCN|AI")
	TObjectPtr<UBehaviorTree>BehaviorTree;
	//AI控制器
	UPROPERTY()
	TObjectPtr<AYCNAIController>YCNAIController;

	//角色职业
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "YCN")
	ECharacterClass CharacterClass = ECharacterClass::Warrior;

	//是否受击了
	UPROPERTY(BlueprintReadOnly, Category = "YCN|Animation")
	bool bHitReacting = false;
	//基础行走速度
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "YCN")
	float BaseWalkSpeed = 200.f;
	//生命周期
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "YCN")
	float LifeSpan = 5.f;
	//攻击目标
	UPROPERTY(BlueprintReadOnly, Category = "YCN|Combat")
	TObjectPtr<AActor>AttackTarget;
public:
	//生命值
	UPROPERTY(BlueprintAssignable)
	FOnAttributeChangedDelegate OnHealthChanged;
	UPROPERTY(BlueprintAssignable)
	FOnAttributeChangedDelegate OnMaxHealthChanged;

public:
	void HitReactTagChanged(const FGameplayTag CallbackTag, int32 NewCount);
};
