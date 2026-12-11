#include "Collab.h"

#include "Session/CollabSession.h"
#include "Framework/Application/SlateApplication.h"
#include "ToolMenus.h"
#include "UI/CollabPingClick.h"
#include "UI/SCollabPanel.h"
#include "UI/CollabCommands.h"
#include "UI/CollabStyle.h"
#include "Widgets/Docking/SDockTab.h"

#define LOCTEXT_NAMESPACE "FCollabModule"

static const FName CollabPanelTabName(TEXT("Collab"));

void FCollabModule::StartupModule()
{
	FCollabStyle::Initialize();
	FCollabCommands::Register();

	Session = MakeShared<FCollabSession>();

	Commands = MakeShared<FUICommandList>();
	Commands->MapAction(FCollabCommands::Get().OpenPluginWindow, FExecuteAction::CreateRaw(this, &FCollabModule::OpenPanel));

	if (FSlateApplication::IsInitialized())
	{
		PingClick = MakeShared<FCollabPingClick>(Session);
		FSlateApplication::Get().RegisterInputPreProcessor(PingClick);
	}

	UToolMenus::RegisterStartupCallback(FSimpleMulticastDelegate::FDelegate::CreateRaw(this, &FCollabModule::RegisterMenus));

	FGlobalTabmanager::Get()->RegisterNomadTabSpawner(CollabPanelTabName, FOnSpawnTab::CreateRaw(this, &FCollabModule::SpawnPanelTab))
		.SetDisplayName(LOCTEXT("TabTitle", "Collab Presence"))
		.SetMenuType(ETabSpawnerMenuType::Hidden);
}

void FCollabModule::ShutdownModule()
{
	Session.Reset();
	if (PingClick && FSlateApplication::IsInitialized())
	{
		FSlateApplication::Get().UnregisterInputPreProcessor(PingClick);
	}
	PingClick.Reset();
	UToolMenus::UnRegisterStartupCallback(this);
	UToolMenus::UnregisterOwner(this);
	FGlobalTabmanager::Get()->UnregisterNomadTabSpawner(CollabPanelTabName);
	FCollabCommands::Unregister();
	FCollabStyle::Shutdown();
}

void FCollabModule::RegisterMenus()
{
	FToolMenuOwnerScoped OwnerScoped(this);
	const TSharedPtr<FUICommandInfo>& OpenCommand = FCollabCommands::Get().OpenPluginWindow;

	UToolMenu* WindowMenu = UToolMenus::Get()->ExtendMenu("LevelEditor.MainMenu.Window");
	WindowMenu->FindOrAddSection("WindowLayout").AddMenuEntryWithCommandList(OpenCommand, Commands);

	UToolMenu* Toolbar = UToolMenus::Get()->ExtendMenu("LevelEditor.LevelEditorToolBar.PlayToolBar");
	FToolMenuEntry& Button = Toolbar->FindOrAddSection("PluginTools").AddEntry(FToolMenuEntry::InitToolBarButton(OpenCommand));
	Button.SetCommandList(Commands);
}

void FCollabModule::OpenPanel()
{
	FGlobalTabmanager::Get()->TryInvokeTab(CollabPanelTabName);
}

TSharedRef<SDockTab> FCollabModule::SpawnPanelTab(const FSpawnTabArgs& Args)
{
	return SNew(SDockTab)
		.TabRole(ETabRole::NomadTab)
		[
			SNew(SCollabPanel, Session.ToSharedRef())
		];
}

#undef LOCTEXT_NAMESPACE

IMPLEMENT_MODULE(FCollabModule, Collab)
