// Copyright © 2026 YuChangNian. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "AbilitySystemInterface.h"
#include "Interface/YCNCombatInterface.h"
#include "YCNCharacterBase.generated.h"

class USkeletalMeshComponent;
class UAbilitySystemComponent;
class UAttributeSet;
class UGameplayEffect;
class UGameplayAbility;
class UAnimMontage;
class UMaterialInstance;
class UMaterialInstanceDynamic;
class UNiagaraSystem;
class USoundBase;

UCLASS(Abstract, PrioritizeCategories = (YCN))
class GASPROJECT_API AYCNCharacterBase : public ACharacter, public IAbilitySystemInterface, public IYCNCombatInterface
{
	GENERATED_BODY()

public:
	AYCNCharacterBase();

	virtual void BeginPlay() override;

	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;
	//获取战斗插槽位置
	virtual FVector GetCombatSocketLocation_Implementation(const FGameplayTag& MontageTag)override;
	//获取受击动画蒙太奇
	virtual UAnimMontage* GetHitReactAnimMontage_Implementation()override;
	//死亡
	virtual void Death()override;
	//是否已死亡
	virtual bool IsDeath_Implementation()const override;
	//获取实体
	virtual AActor* GetAvatar_Implementation() override;
	//获取攻击蒙太奇
	TArray<FTaggedMontage>GetAttackMontages_Implementation() override;
	//获取击中特效
	UNiagaraSystem* GetImpactEffect_Implementation()const override;

	FTaggedMontage GetTaggedMontageByTag_Implementation(const FGameplayTag& MontageTag)override;
protected:
	//武器
	UPROPERTY(VisibleDefaultsOnly, BlueprintReadOnly)
	TObjectPtr<USkeletalMeshComponent>Weapon;

	//发射法力插槽名称
	UPROPERTY(EditDefaultsOnly, Category = "YCN|Weapon")
	FName WeaponTipSocketName;
	//左手插槽
	UPROPERTY(EditDefaultsOnly, Category = "YCN|Weapon")
	FName LeftHandTipSocketName;
	//右手插槽
	UPROPERTY(EditDefaultsOnly, Category = "YCN|Weapon")
	FName RightHandTipSocketName;

	//能力系统组件
	UPROPERTY()
	TObjectPtr<UAbilitySystemComponent>AbilitySystemComponent;

	//属性集
	UPROPERTY()
	TObjectPtr<UAttributeSet>AttributeSet;

	//默认主要属性集
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "YCN|GAS|AttributeSet")
	TSubclassOf<UGameplayEffect>DefaultPrimaryAttributes;

	//默认次要属性集
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "YCN|GAS|AttributeSet")
	TSubclassOf<UGameplayEffect>DefaultSecondaryAttributes;

	//默认核心属性集
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "YCN|GAS|AttributeSet")
	TSubclassOf<UGameplayEffect>DefaultCoreAttributes;

	//开始时拥有的能力
	UPROPERTY(EditDefaultsOnly, Category = "YCN|GAS|Abilities")
	TArray<TSubclassOf<UGameplayAbility>>StartupAbilities;

	//受击动画蒙太奇
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "YCN|Animation")
	TObjectPtr<UAnimMontage>Montage_HitReact;
	//攻击蒙太奇列表
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "YCN|Animation")
	TArray<FTaggedMontage>AttackMontages;

	//死亡材质效果
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "YCN|Materila")
	TObjectPtr<UMaterialInstance>MI_CharacterDissolve;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "YCN|Materila")
	TObjectPtr<UMaterialInstance>MI_WeaponDissolve;

	//死亡
	bool bDeath = false;

	//击中特效
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "YCN|Effect")
	TObjectPtr<UNiagaraSystem>ImpactEffect;
	//击中声效
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "YCN|Effect")
	TObjectPtr<USoundBase>DeathSound;

protected:
	/* RPC */
	//死亡多播
	UFUNCTION(NetMulticast, Reliable)
	virtual void Multicast_Death();

	//初始化角色能力信息
	virtual void InitAbilityActorInfo() {};

	//初始化默认属性集
	virtual void InitializeDefaultAttributes()const;

	//初始化属性集
	void InitAttributes(TSubclassOf<UGameplayEffect> InAttributes, float InLevel)const;

	//添加能力
	void AddCharacterAbilities();

	//溶解网格
	void Dissolve();

	//开始溶解
	UFUNCTION(BlueprintImplementableEvent)
	void StartDissolveMeshTimeline(UMaterialInstanceDynamic* MeshMI);
	UFUNCTION(BlueprintImplementableEvent)
	void StartDissolveWeaponTimeline(UMaterialInstanceDynamic* WeaponMI);

public:
	UAttributeSet* GetAttributeSet() const { return AttributeSet; }
};
