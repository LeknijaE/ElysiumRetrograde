// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class ElysiumRetrograde : ModuleRules
{
	public ElysiumRetrograde(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[] {
			"Core",
			"CoreUObject",
			"Engine",
			"InputCore",
			"EnhancedInput",
			"AIModule",
			"StateTreeModule",
			"GameplayStateTreeModule",
			"UMG",
			"Slate"
		});

		PrivateDependencyModuleNames.AddRange(new string[] { });

		PublicIncludePaths.AddRange(new string[] {
			"ElysiumRetrograde",
			"ElysiumRetrograde/Variant_Platforming",
			"ElysiumRetrograde/Variant_Platforming/Animation",
			"ElysiumRetrograde/Variant_Combat",
			"ElysiumRetrograde/Variant_Combat/AI",
			"ElysiumRetrograde/Variant_Combat/Animation",
			"ElysiumRetrograde/Variant_Combat/Gameplay",
			"ElysiumRetrograde/Variant_Combat/Interfaces",
			"ElysiumRetrograde/Variant_Combat/UI",
			"ElysiumRetrograde/Variant_SideScrolling",
			"ElysiumRetrograde/Variant_SideScrolling/AI",
			"ElysiumRetrograde/Variant_SideScrolling/Gameplay",
			"ElysiumRetrograde/Variant_SideScrolling/Interfaces",
			"ElysiumRetrograde/Variant_SideScrolling/UI"
		});

		// Uncomment if you are using Slate UI
		// PrivateDependencyModuleNames.AddRange(new string[] { "Slate", "SlateCore" });

		// Uncomment if you are using online features
		// PrivateDependencyModuleNames.Add("OnlineSubsystem");

		// To include OnlineSubsystemSteam, add it to the plugins section in your uproject file with the Enabled attribute set to true
	}
}
