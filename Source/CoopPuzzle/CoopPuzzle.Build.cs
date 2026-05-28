using UnrealBuildTool;

public class CoopPuzzle : ModuleRules
{
    public CoopPuzzle(ReadOnlyTargetRules Target) : base(Target)
    {
        PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

        PublicDependencyModuleNames.AddRange(new[]
        {
            "Core",
            "CoreUObject",
            "Engine",
            "InputCore",
            "EnhancedInput",
            "NetCore",
            "OnlineSubsystem",
            "OnlineSubsystemUtils",
            "UMG"
        });
    }
}
