#include "UI/CollabCommands.h"

#define LOCTEXT_NAMESPACE "FCollabModule"

void FCollabCommands::RegisterCommands()
{
	UI_COMMAND(OpenPluginWindow, "Collab Presence", "Open the Collab Presence panel: host or join a level editing session", EUserInterfaceActionType::Button, FInputChord());
}

#undef LOCTEXT_NAMESPACE
