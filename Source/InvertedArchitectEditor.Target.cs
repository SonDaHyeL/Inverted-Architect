using UnrealBuildTool;

public class InvertedArchitectEditorTarget : TargetRules
{
	public InvertedArchitectEditorTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Editor;
		DefaultBuildSettings = BuildSettingsVersion.V8;
		IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_9;
		ExtraModuleNames.Add("InvertedArchitect");
	}
}
