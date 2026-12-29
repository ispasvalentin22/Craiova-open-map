using UnrealBuildTool;

public class CraiovaCentruEditorTarget : TargetRules
{
    public CraiovaCentruEditorTarget(TargetInfo Target) : base(Target)
    {
        Type = TargetType.Editor;
        DefaultBuildSettings = BuildSettingsVersion.Latest;
        ExtraModuleNames.Add("CraiovaCentru");
    }
}
