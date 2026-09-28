// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class Sundown4Real : ModuleRules
{
	public Sundown4Real(ReadOnlyTargetRules Target) : base(Target)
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
			"NetCore",
			"StructUtils",
			"GameplayTags",
			"Slate"
		});

		PrivateDependencyModuleNames.AddRange(
			new string[]
			{
				"CoreUObject",
				"Engine",
				"Slate",
				"SlateCore",
				"EnhancedInput",
				"UMG",
				"InputCore"
				// ... add private dependencies that you statically link with here ...	
			}
		);

		PublicIncludePaths.AddRange(new string[] {
			"Sundown4Real",
			"Sundown4Real/Variant_Horror",
			"Sundown4Real/Variant_Horror/UI",
			"Sundown4Real/Variant_Shooter",
			"Sundown4Real/Variant_Shooter/AI",
			"Sundown4Real/Variant_Shooter/UI",
			"Sundown4Real/Variant_Shooter/Weapons"
		});

		// Uncomment if you are using Slate UI
		// PrivateDependencyModuleNames.AddRange(new string[] { "Slate", "SlateCore" });

		// Uncomment if you are using online features
		// PrivateDependencyModuleNames.Add("OnlineSubsystem");

		// To include OnlineSubsystemSteam, add it to the plugins section in your uproject file with the Enabled attribute set to true
	}
}
