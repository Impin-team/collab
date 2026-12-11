# Collab

Unreal Engine 5.8, up to 8 people that can join together and work on the same or different Levels. Each person can see where are the other and what they select the level is shared for everyone 

## Why

The need was to edit the same level easely without a whole server configuration or be on the same internet so we have 1 button and 1 link online or on lan nothing to configure !

## Installation

You need Unreal Engine 5.8 and a C++ project. It's an editor-only plugin.

1. Download the latest release and unzip it.
2. Move the folder into your project's `Plugins` folder and name it `Collab` (`YourProject/Plugins/Collab`).
3. Close the editor, open your project's `.sln` in Visual Studio and build the `Development Editor` configuration.
4. Open the project: the plugin is enabled.

To update, replace the `Collab` folder with the new release and build again **with the editor closed**. Never use Live Coding after updating the plugin, it crashes when classes change.

## Usage

Open **Window -> Collab Presence**, or the toolbar button (that look like 2person together).

if you are the host you can open a connection with `host a session` and copy the link 

when you get a link you can paste it and click `join`

![Collab panel before joining](Resources/PanelIdle.png)

![Collab panel in a session](Resources/PanelJoined.png)

Connections:

By default we are using the Internet that goes throw our realy : `collab.impin.fr` no need for setup and work remotely 
LAN or Bus are 2 others options : 
- LAN is used for the same local network with direct connection or a VPN
- BUS is for the same local network and the unreal BUS detect automaticly the other editors !

In a session:
- Everyone have a different color and you can select a name 
- select an other person camera and you have a preview of what he see, you can follow someone from the panel !
- The edits are sync : Transform, properties ,creation/deletion, undo and redo
- only the host save the guests leave and pull the commit of the host when everyone finished
- middle click to "ping" it show a little point and a notification so you can teleport where someone want you to look 
- playtest shared: we can see other person and what they are changing 

![Another person's camera, view cone and selection in the viewport](Resources/ViewportPresence.png)

![Another person playtesting: their character and the objects they moved](Resources/ViewportPlaytest.png)

![Two editors playtesting together](Resources/PlaytestTogether.gif)

## Known limitations

- No encryption. Over the relay, traffic crosses the internet in clear text only people with the session code can join. The encryption is in the todolist for asap!
- Trust: No permission yet so anyone can edit anything and as the host you don't really know what people are doing on your save of the project
- landscape sculpting or foliage painting are not sent. Others get a warning and can resync with a button on the collab panel
- we do not compare every properties when we check the level only their presence and classes to have better syncronisation.
- Windows on LAN mode: the host have to allow the editor throw the firewall.
