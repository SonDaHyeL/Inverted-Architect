using UnrealBuildTool;

public class InvertedArchitect : ModuleRules
{
	public InvertedArchitect(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
		bUseUnity = false;	// 묶어서 컴파일하면 파일마다 따로 둔 상수의 이름이 겹친다.

		PublicDependencyModuleNames.AddRange(new string[] { "Core", "CoreUObject", "Engine", "InputCore", "EnhancedInput" });
		PrivateDependencyModuleNames.AddRange(new string[] { "Slate", "SlateCore" });
	}
}
