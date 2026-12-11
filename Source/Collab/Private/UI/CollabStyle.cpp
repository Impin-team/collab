#include "UI/CollabStyle.h"

#include "Interfaces/IPluginManager.h"
#include "Styling/SlateStyleMacros.h"
#include "Styling/SlateStyleRegistry.h"

TSharedPtr<FSlateStyleSet> FCollabStyle::StyleInstance;

void FCollabStyle::Initialize()
{
	if (StyleInstance)
	{
		return;
	}

	StyleInstance = MakeShared<FSlateStyleSet>(GetStyleSetName());
	StyleInstance->SetContentRoot(IPluginManager::Get().FindPlugin(TEXT("Collab"))->GetBaseDir() / TEXT("Resources"));
	StyleInstance->Set("Collab.OpenPluginWindow", new FSlateVectorImageBrush(StyleInstance->RootToContentDir(TEXT("CollabPresenceIcon"), TEXT(".svg")), FVector2D(20.f, 20.f)));
	FSlateStyleRegistry::RegisterSlateStyle(*StyleInstance);
}

void FCollabStyle::Shutdown()
{
	FSlateStyleRegistry::UnRegisterSlateStyle(*StyleInstance);
	ensure(StyleInstance.IsUnique());
	StyleInstance.Reset();
}

const ISlateStyle& FCollabStyle::Get()
{
	return *StyleInstance;
}

FName FCollabStyle::GetStyleSetName()
{
	static const FName StyleSetName(TEXT("CollabStyle"));
	return StyleSetName;
}
