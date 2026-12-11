#pragma once

#include "Framework/Commands/Commands.h"
#include "UI/CollabStyle.h"

class FCollabCommands : public TCommands<FCollabCommands>
{
public:
	FCollabCommands()
		: TCommands<FCollabCommands>(TEXT("Collab"), NSLOCTEXT("Contexts", "Collab", "Collab Presence"), NAME_None, FCollabStyle::GetStyleSetName())
	{
	}

	virtual void RegisterCommands() override;

	TSharedPtr<FUICommandInfo> OpenPluginWindow;
};
