using UnrealBuildTool;

public class InvertedArchitectTarget : TargetRules
{
	public InvertedArchitectTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Game;
		DefaultBuildSettings = BuildSettingsVersion.V8;
		IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_9;
		ExtraModuleNames.Add("InvertedArchitect");
	}
}
