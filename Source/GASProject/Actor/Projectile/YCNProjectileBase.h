// Copyright © 2026 YuChangNian. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "GameplayEffectTypes.h"
#include "YCNProjectileBase.generated.h"

class USphereComponent;
class UProjectileMovementComponent;
class UNiagaraSystem;
class USoundBase;
class UAudioComponent;

UCLASS()
class GASPROJECT_API AYCNProjectileBase : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AYCNProjectileBase();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	virtual void Destroyed() override;

protected:
	/* 组件 */
	//碰撞
	UPROPERTY(VisibleAnywhere)
	TObjectPtr<USphereComponent>Sphere;
	//投射物移动组件
	UPROPERTY(VisibleAnywhere)
	TObjectPtr<UProjectileMovementComponent>ProjectileMovement;
	//发射物音效组件
	UPROPERTY(VisibleAnywhere)
	TObjectPtr<UAudioComponent>ProjectileSoundComponent;

	//击中效果
	UPROPERTY(EditDefaultsOnly, Category = "YCN|Effect")
	TObjectPtr<UNiagaraSystem>ImpactEffect;
	//击中音效
	UPROPERTY(EditDefaultsOnly, Category = "YCN|Effect")
	TObjectPtr<USoundBase>ImpactSound;
	//发射物音效
	UPROPERTY(EditDefaultsOnly, Category = "YCN|Effect")
	TObjectPtr<USoundBase>ProjectileSound;

	//是否已击中
	bool bHit = false;

	//持续时间
	UPROPERTY(EditDefaultsOnly, Category = "YCN|Effect")
	float LifeSpan = 15.f;

public:
	//伤害效果规范句柄
	UPROPERTY(BlueprintReadWrite, Category = "YCN|Projectile", meta = (ExposeOnSpawn = "true"))
	FGameplayEffectSpecHandle DamageEffectHandle;

private:
	UFUNCTION()
	void OnSphereOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

public:
	//获取投射物移动组件
	UProjectileMovementComponent* GetProjectileMovement() { return ProjectileMovement; }
};
