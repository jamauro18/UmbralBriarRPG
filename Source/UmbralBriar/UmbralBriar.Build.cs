// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class UmbralBriar : ModuleRules
{
	public UmbralBriar(ReadOnlyTargetRules Target) : base(Target)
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
			"Slate", 
			"GameplayAbilities", 
			"Niagara",
		});

		PrivateDependencyModuleNames.AddRange(new string[] {"GameplayTasks", "GameplayTags", "NavigationSystem" });

		PublicIncludePaths.AddRange(new string[] {
			"UmbralBriar",
			"UmbralBriar/Variant_Platforming",
			"UmbralBriar/Variant_Platforming/Animation",
			"UmbralBriar/Variant_Combat",
			"UmbralBriar/Variant_Combat/AI",
			"UmbralBriar/Variant_Combat/Animation",
			"UmbralBriar/Variant_Combat/Gameplay",
			"UmbralBriar/Variant_Combat/Interfaces",
			"UmbralBriar/Variant_Combat/UI",
			"UmbralBriar/Variant_SideScrolling",
			"UmbralBriar/Variant_SideScrolling/AI",
			"UmbralBriar/Variant_SideScrolling/Gameplay",
			"UmbralBriar/Variant_SideScrolling/Interfaces",
			"UmbralBriar/Variant_SideScrolling/UI"
		});

		// Uncomment if you are using Slate UI
		// PrivateDependencyModuleNames.AddRange(new string[] { "Slate", "SlateCore" });

		// Uncomment if you are using online features
		// PrivateDependencyModuleNames.Add("OnlineSubsystem");

		// To include OnlineSubsystemSteam, add it to the plugins section in your uproject file with the Enabled attribute set to true
	}
}
