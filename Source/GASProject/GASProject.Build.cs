// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class GASProject : ModuleRules
{
	public GASProject(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

        //指定当前模块的预编译头文件
        PrivatePCHHeaderFile = "GASProject.h";

        //添加当前模块的头文件搜索路径
        PrivateIncludePaths.Add(ModuleDirectory);

        PublicDependencyModuleNames.AddRange(new string[] { 
			"Core", 
			"CoreUObject", 
			"Engine", 
			"InputCore",
            "EnhancedInput",
            "GameplayAbilities",
			"CommonUI",
			"UMG",
            "NavigationSystem",
            "Niagara",
        });

		PrivateDependencyModuleNames.AddRange(new string[] {
			"GameplayTags",
			"GameplayTasks",
			"Slate",
			"SlateCore",
        });

		// Uncomment if you are using Slate UI
		// PrivateDependencyModuleNames.AddRange(new string[] { "Slate", "SlateCore" });
		
		// Uncomment if you are using online features
		// PrivateDependencyModuleNames.Add("OnlineSubsystem");

		// To include OnlineSubsystemSteam, add it to the plugins section in your uproject file with the Enabled attribute set to true
	}
}
