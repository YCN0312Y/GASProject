// Copyright © 2026 YuChangNian. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "YCNGameModeBase.generated.h"

class UYCNCharacterClassInfoDataAsset;

UCLASS()
class GASPROJECT_API AYCNGameModeBase : public AGameModeBase
{
	GENERATED_BODY()
	
public:
	//角色默认信息
	UPROPERTY(EditDefaultsOnly, Category = "YCN")
	TObjectPtr<UYCNCharacterClassInfoDataAsset>CharacterClassInfo;
};
