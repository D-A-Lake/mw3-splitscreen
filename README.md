# MW3 Split-Screen

Local 2-player split-screen Spec Ops and Survival for the PC version of Call of Duty: Modern Warfare 3 (2011),
64-bit Steam build (`iw5sp.exe`), for playing on a TV with two controllers (also meant for Steam Machine / SteamOS
via Proton).

**Status: early test version.** See [CHANGELOG.md](CHANGELOG.md). Working on PC:
- SPLIT SCREEN in the game's own Special Ops menu: map, difficulty, roles, both controllers and "ready" for both players;
  also for the missions that need two players
- two halves, one above the other, side by side or set off against each other as on the consoles (player 2 is drawn through the game's own
  picture-in-picture camera)
- both players play with a controller (move, look, fire, aim, stance, weapons, grenades, sprint, melee, use/revive)
- player 2 HUD: the game's own minimap, crosshair and script messages; both players: weapon and ammo, grenades, equipment
- button pictures that show where the button is (our own, inside the mod; pictures of your own in `<game>\glyphs\xbox` or `<game>\glyphs\ps3` are used instead when they are there)
- both players count as level 50 in split screen, without changing the saved rank
- Survival: player 2 has their own cash, wave, challenges and wave summary, can ready up (B / Circle) and use the
  armories (the shop opens in their half while player 1 plays on)
- player 2 has first-person hands and gun with the game's own sway, bob, landing dip and reload sounds, pickup prompts, and a pause menu (START) with look sensitivity, invert look,
  aim assist, field of view, restart and quit; either player's menu pauses the game for both
- each player has their own stick and button layout; player 2 is a guest who begins with a copy of player 1's rank and scores and then counts for
  themselves until the game closes

Also runs on SteamOS through Proton (tried with Survival).

Play offline: the 64-bit MW3 still has remote code execution bugs in Special Ops. In split screen, from the lobby on, the mod throws away packets
other computers send to the game; the main menu, online play and answers of servers the game itself asks are not covered.

## Install

Download `mw3-splitscreen-setup` from the [latest release](../../releases/latest) and run it: it finds the
game through Steam, installs everything and makes a shortcut. Windows may warn that it does not know the program (it is
not signed). It is a single file; nothing has to be compiled, and nothing else is needed. Run it again to update or to uninstall.

There is no Linux installer for this version yet.

## Controllers and Steam Input

The mod reads the controllers itself, for both players. It needs neither IW-Pad nor Steam Input.

**On Windows with Xbox controllers, turn Steam Input off for this game:** in Steam, right-click the game > Properties > Controller,
and choose "Disable Steam Input". Tried with two Xbox controllers.

Left on, Steam may turn a controller into a keyboard and mouse for this game and hide it from the mod. Signs of that: a stick moves the
mouse pointer in the menus, or both controllers steer the same soldier.

- PlayStation 4 and 5 controllers are read directly too, by cable or Bluetooth (not yet tried for player 1).
- Wired Switch controllers by PowerA, HORI and PDP are read directly too (tried with two from PowerA). The buttons act by their place: the lower one, B, confirms.
- Nintendo's own controllers and Joy-Cons cannot be read directly. They need Steam Input on, with the "Gamepad" template as the controller layout (not yet tried).
- On Linux, use Steam Input with a gamepad layout for each controller.

## How it works

- `src/launcher.cpp` (`mw3ss.exe`): starts `iw5sp.exe` and loads `mw3ss.dll`.
- `src/mw3ss.cpp` (`mw3ss.dll`): hooks the game. Player 2 is the second client of the game's own Spec Ops co-op
  mode, hosted locally with no network; its input is built from a controller each server frame.
- `FEASIBILITY.md` and `reports/` hold the reverse-engineering notes for each milestone.
- `src/setup.cpp`: the setup program.
- Build: `sh build.sh` (llvm-mingw), with test commands: `sh build.sh test`. Package: `sh tools/package.sh VERSION`.
  With Visual Studio 2022: `build-msvc.cmd`, and `build-msvc.cmd test`. The setup program: `build-msvc.cmd setup VERSION`.
- `tests/check.cpp`: tries all hooks on a copy of `iw5sp.exe` in memory, without starting the game (`build-msvc.cmd check`).

This repository holds only original code, patches and notes. It contains no game files: you need your own copy
of Modern Warfare 3 on Steam.

The mod stands on its own feet: [docs/PRINCIPLES.md](docs/PRINCIPLES.md).

## Bug reports

Please use the form under [Issues](../../issues/new/choose) and add the file `mw3ss.log` from the game folder. Ideas are welcome there too.

## Contributions

Pull requests that address an [issue](../../issues) are welcome. [CONTRIBUTING.md](CONTRIBUTING.md) says how to build, try
and send a change.
