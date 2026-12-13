// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class PhysicsDemo : ModuleRules
{
	public PhysicsDemo(ReadOnlyTargetRules Target) : base(Target)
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
			"PhysicsDemo",
			"PhysicsDemo/Variant_Platforming",
			"PhysicsDemo/Variant_Platforming/Animation",
			"PhysicsDemo/Variant_Combat",
			"PhysicsDemo/Variant_Combat/AI",
			"PhysicsDemo/Variant_Combat/Animation",
			"PhysicsDemo/Variant_Combat/Gameplay",
			"PhysicsDemo/Variant_Combat/Interfaces",
			"PhysicsDemo/Variant_Combat/UI",
			"PhysicsDemo/Variant_SideScrolling",
			"PhysicsDemo/Variant_SideScrolling/AI",
			"PhysicsDemo/Variant_SideScrolling/Gameplay",
			"PhysicsDemo/Variant_SideScrolling/Interfaces",
			"PhysicsDemo/Variant_SideScrolling/UI"
		});

		// Uncomment if you are using Slate UI
		// PrivateDependencyModuleNames.AddRange(new string[] { "Slate", "SlateCore" });

		// Uncomment if you are using online features
		// PrivateDependencyModuleNames.Add("OnlineSubsystem");

		// To include OnlineSubsystemSteam, add it to the plugins section in your uproject file with the Enabled attribute set to true
	}
}
