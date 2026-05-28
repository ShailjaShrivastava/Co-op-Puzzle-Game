using UnrealBuildTool;
using System.Collections.Generic;

public class CoopPuzzleEditorTarget : TargetRules
{
    public CoopPuzzleEditorTarget(TargetInfo Target) : base(Target)
    {
        Type = TargetType.Editor;
        DefaultBuildSettings = BuildSettingsVersion.V5;
        IncludeOrderVersion = EngineIncludeOrderVersion.Latest;
        ExtraModuleNames.Add("CoopPuzzle");
    }
}
