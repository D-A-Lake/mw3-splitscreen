MW3 SPLIT-SCREEN (Spec Ops and Survival, 2 players on one screen)
==================================================================
For Call of Duty: Modern Warfare 3 (2011) on Steam, 64-bit single player / Special Ops (iw5sp.exe).
Early test version. Play OFFLINE: the 64-bit MW3 still has remote code execution bugs in Special Ops. In split screen,
from the lobby on, the mod throws away packets other computers send to the game; the main menu and online play are not covered.

INSTALL
1. Easiest: run mw3-splitscreen-setup.exe. It finds the game, installs everything and can uninstall it again.
   By hand (zip): copy mw3ss.exe and mw3ss.dll into the game folder (next to iw5sp.exe).
   Steam: right-click the game > Manage > Browse local files.
2. Start the game with mw3ss.exe instead of the normal launcher.
   - Windows: the desktop shortcut, or double-click mw3ss.exe (Steam must be running).
   - Steam Machine / Steam Deck / Linux: get mw3-splitscreen-linux-installer.sh from the releases on GitHub, right-click it in
     Desktop Mode, make it executable under Properties > Permissions, and run it (or: bash mw3-splitscreen-linux-installer.sh).
     It finds the game, installs the mod and shows the launch option to set in Steam:
       bash -c 'exec "${@/iw5sp.exe/mw3ss.exe}"' -- %command%
     and in Steam Input use a gamepad layout for each controller.
   Starting iw5sp.exe directly runs the game without the mod.

PLAY
1. Connect two controllers. Player 1 uses the one that SPLIT SCREEN was chosen with, or mouse and keyboard if it was
   chosen with those; player 2 uses the other one. PS5 and PS4 controllers work directly (USB or Bluetooth), even when
   Steam does not present them as Xbox controllers.
   IMPORTANT: Steam may turn controllers into a keyboard and mouse for this game. The mod then sees none, and both players
   steer the same soldier. In Steam: right-click the game > Manage > Controller layout, and choose the template "Gamepad" for
   every controller. (Turning Steam Input off for the game works as well, but not for Nintendo's own controllers.
   Wired Switch controllers by PowerA, HORI and PDP need it off. Their lower button, B, is the A of this text, and the right one, A, is B.)
2. In the main menu open Special Ops and choose SPLIT SCREEN, under SOLO PLAY. (It takes the place of STORE.)
3. Choose Survival or Missions, then a map. Both players are shown under its picture. Maps that came later, such as
   Terminal, are on the page the game has for them. Missions also have a difficulty for each player (player 2: left and
   right, or X) and, some of them, two roles to share out. A on DIFFICULTY opens the console's own window for it.
4. Both players press ready. After a short countdown the mission starts. "Player 1's half" is where
   player 1 plays: top, bottom, left, right or classic (as on the consoles). Y (Triangle) swaps the two controllers. Firewall and Fire Mission, which need two players, work too.
5. When the mission ends you are back at the list.

CONTROLS (both players)
  Left stick  move              Right stick  look
  RT          fire              LT           aim down sights
  A           jump / stand up   B            crouch (hold: prone)
  X           tap: reload   hold: use, revive, pick up a weapon
  B           between Survival waves: ready up
  Y           next weapon       LB / RB      tactical / frag grenade
  L3          sprint            R3           melee
  D-pad       equipment (claymores, air support, underbarrel)
These are the default layouts. Each player can choose others in their pause menu: STICKS (Southpaw, Legacy, Legacy Southpaw)
and BUTTONS (Tactical, Lefty, and flipped ones, where triggers and bumpers trade places).

PLAYER 2'S ACCOUNT
  Player 2 is a guest: they begin with a copy of player 1's rank and scores and then count for themselves. It is gone when the
  game closes; player 1's own is saved as always. Both count as level 50 in split screen; "unlock_all 0" in mw3ss.cfg leaves
  both at their real rank.

KNOWN LIMITS
- Playing alone, player 1's controller works, too; look speed, invert and aim assist are set in the pause menu of split screen
  (or in mw3ss.cfg: p1_look 1 to 10, p1_invert, p1_aim_assist).
- START opens a pause menu for either player and pauses the game for both. Look settings, field of view, rumble and the size of
  the HUD are set there and kept.
- Change the screen resolution in the main menu, not during a mission.
- A level that uses its own picture-in-picture camera has it turned off while split screen is on.

FILES
  mw3ss.exe    launcher: starts the game and loads the mod
  mw3ss.dll    the split-screen mod (writes mw3ss.log in the game folder)
  mw3ss.cfg    settings
Uninstall: run the setup again and choose Uninstall, or delete these files, mw3ss.log and noship_create_steam_appid.txt.
If you set the launch option in Steam, clear it, too: the game does not start with it any more.
