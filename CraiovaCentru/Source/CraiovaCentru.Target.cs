using UnrealBuildTool;

public class CraiovaCentruTarget : TargetRules
{
    public CraiovaCentruTarget(TargetInfo Target) : base(Target)
    {
        Type = TargetType.Game;
        DefaultBuildSettings = BuildSettingsVersion.Latest;
        ExtraModuleNames.Add("CraiovaCentru");
    }
}
