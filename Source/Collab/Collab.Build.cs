using System.IO;
using UnrealBuildTool;

public class Collab : ModuleRules
{
	public Collab(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = ModuleRules.PCHUsageMode.UseExplicitOrSharedPCHs;

		PrivateIncludePaths.Add(Path.Combine(ModuleDirectory, "Private"));

		PublicDependencyModuleNames.Add("Core");

		PrivateDependencyModuleNames.AddRange(new string[]
		{
			"ApplicationCore",
			"CoreUObject",
			"DeveloperSettings",
			"EditorFramework",
			"Engine",
			"InputCore",
			"Json",
			"Messaging",
			"MessagingCommon",
			"Networking",
			"Projects",
			"Slate",
			"SlateCore",
			"Sockets",
			"ToolMenus",
			"UnrealEd",
		});
	}
}
