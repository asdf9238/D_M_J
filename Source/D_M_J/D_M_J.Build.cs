// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class D_M_J : ModuleRules
{
	public D_M_J(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[] { "Core", "CoreUObject", "Engine", "InputCore", "EnhancedInput", "ChaosVehicles", "PhysicsCore", "Niagara" });
	}
}
