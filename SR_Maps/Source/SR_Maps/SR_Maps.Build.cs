// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class SR_Maps : ModuleRules
{
	public SR_Maps(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[] { "Core", "CoreUObject", "Engine", "InputCore", "EnhancedInput" });
	}
}
