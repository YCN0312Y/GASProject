// Copyright © 2026 YuChangNian. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "YCNEffectActor.generated.h"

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
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "YCN|Effects")
	TSubclassOf<UGameplayEffect>GameplayEffectClass;

protected:
	UFUNCTION(BlueprintCallable, Category = "YCN|Effects")
	void ApplyEffectToTarget(AActor* TargetActor, TSubclassOf<UGameplayEffect>InGameplayEffectClass);
};
