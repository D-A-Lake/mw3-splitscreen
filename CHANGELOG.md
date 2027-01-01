# Changes

## Not released yet

The scripts that all missions and Survival share were read for places that ask for player 1 only. Found and fixed, tried with simulated players, the two far apart:

- Fixed: a soldier's first rockets (how many depends on the difficulty) are pushed aside, but only for player 1. Now it is the player they are meant for. Tried in Paris: with the
  change the push stands at player 2, without it there was none in 44 seconds. That a rocket really flies past was not looked at
- Fixed: the big transport helicopter shook the ground only if player 1 was near. Now either player is enough. Tried in the Manhattan mission: player 2 alone under it feels it,
  and player 1's controller stays still. Not tried in Survival, where it comes too

Fixed the same way, checked against the game's scripts but not seen in play:

- Helmets shot off an enemy beside player 2 vanished at once while player 1 was farther than 512 units away
- A helicopter that crashes shook the ground only within 3000 units of player 1
- Soldiers warned each other of a player who is close only if that was player 1

Left as they are: the bodies of the distant soldiers in Survival who are only scenery vanish when player 1 does not see them, and a grenade aimed at a comrade may be aimed at player 1 instead.

The controller prompts that were drawn in split screen only now also work in online co-op, one screen each with a friend:
Survival's ready-up prompt shows B / Circle, picking a gun up from the ground says Hold, reload names the player's own
button, and driving and boats ask for the left stick. B at the ready-up prompt sends its answer straight away online
(split screen still goes through the shop's reply path). None of this was seen in play: the game was not found on this
computer, so only the build was checked. Not tried: online co-op as host and as guest; whether a guest's own game answers
the ready-up command sent from its own process; whether the game's own skip (X / Square) already answers the Survival
prompt without the mod. The build script now finds Visual Studio 2026 as well as 2022.

The same prompts now also apply when playing alone. The general prompts already showed the controller's buttons in
single player; the special cases were tied to a co-op session and are not any more: picking a gun up from the ground
says Hold, reload names the player's own button, driving and boats ask for the left stick, and Survival's ready-up
prompt shows B / Circle. B at the ready-up prompt works as before when playing alone (the game's own skip answers it;
no extra command is sent). Keyboard players see no change: these prompts only appear with a controller. Not tried in
play: single player Survival, and the single player campaign's pickup and reload prompts.

## v0.7.2 (2026-12-27)

- Fixed: in the Paris mission with the gas it did not whirl around player 2 while player 1 was more than 3041 units away. Tried in the mission with simulated players,
  player 1 about 5000 units back: wisps around player 2 with the change, none without it
- The scripts of the 16 missions were read for places that ask for player 1 only. This was the one fault found that can happen with two players. Not looked for: faults
  that do not name player 1 in the script

From the original project. The shouts were tried in this version, too, on Dome with simulated players 2000 units apart: 4 of 16 came from farther than 1500 units
from player 1, and none of 11 with the change switched off. Not tried here: the last grenade, and a long mission with much radio:

- Enemies beside player 2 alone were silent: the game lets soldiers shout only near player 1. Now it is the nearer of the two players that counts (tried in Survival: before, none of 26 shouts came from
  farther than 1500 units from player 1; now enemies 33 units from player 2 and 2080 from player 1 shout). The same for a dying soldier's last grenade, which is not dropped right beside a player (not tried in play)
- The voice on the radio could fall silent for good after a line: about half of the lines never told the mission that they were over. All do now (seen in four missions; a mission that had fallen silent was only seen in MW2, whose code is the same)

## v0.7.1 (2026-12-27)

- Fixed: at the end of a mission the window about new stars, and the summary under it, stood in player 1's half and partly outside the screen when that was the right one.
  Everything at the end of a mission has the whole screen now, for both players
- Fixed: that window showed 0 of 3 stars, whatever the difficulty. The stars themselves were always saved, and the missions menu showed them
- Fixed: the table of both players at the end had other numbers than the game's own summary (47 kills of player 2 instead of 59, accuracy 0 %). It takes them from the
  summary now: the kills in missions, in Survival headshots, accuracy and revives, too. Shots of a mounted gun no longer count for the accuracy, and without any shot
  counted there is a dash
- Fixed: with player 1 in the right or lower half, their Survival shop and the row shown while they change the field of view were outside the screen, player 1's shop could
  show the buttons of player 2's controller, and the dark background of a shop did not reach the edge
- **Larger texts**, for a TV: the table at the end, player 2's pause menu, player 1's row in the pause menu, the shops, the lobby and the line about a lost controller.
  The display in the mission has its own setting, as before: HUD size, 70 to 140, in the pause menu
- **Clearer and larger button pictures**: the four round buttons are cylinders seen at an angle, the D-pad has arrows, also the one in the corner of the screen.
  In texts the round buttons and the D-pad are about 40 % larger, the others a quarter
- Lobby: "Press ... when ready" is larger and stands alone, the hints for the difficulty and for swapping the controllers are a line of their own on the players' cards.
  In missions with roles the second one stood in the game's own line "Back"
- Tried in the game with simulated players: shops, pause menus and the row for the field of view in all six layouts, the lobby, the end of a Survival match.
  With two players: a mission to its end, with the new table. Not tried: the corrected stars in the window at the end, numbers above 0 in the table of Survival,
  and the line about a lost controller in its new size

## v0.7.0 (2026-12-27)

- **Stick and button layouts for each player**, in the pause menu, kept in mw3ss.cfg. Sticks: Default, Southpaw, Legacy, Legacy Southpaw, exactly as in the
  console's own files, which are still in the PC version. Buttons: Default, Tactical (crouch on the right stick, melee on B), Lefty (triggers and bumpers
  change sides), and each of them flipped (triggers and bumpers trade places). Button hints name the button of the chosen layout. Of the buttons the PC version
  has only the names: Lefty's bumpers are our reading, and N0M4D is missing because we found no source for it
- **Player 2 has a guest account**, as on the console: it begins as a copy of player 1's (rank, challenges, best scores), then counts for itself from mission
  to mission, and is gone when the game closes. Before, they had player 1's rank only, and began anew in every mission. Player 1's saved game is not touched
- `unlock_all 0` in mw3ss.cfg: both players' real rank decides what is unlocked, instead of level 50 for both
- **Offline lock**: from the split screen lobby on, packets that other computers send to the game (UDP, and through Steam) are thrown away unread. That is how
  holes of this kind are used; it closes that way in, not the holes. Not covered: the main menu, playing online, and answers of servers the game itself asks (Steam, its online service)
- **Wired controllers for the Switch** (PowerA, HORI, PDP) are read directly, for both players, without Steam Input. The buttons act by their place, as on an Xbox pad:
  the lower one (B there) jumps and confirms. ZL and ZR are only on or off, and there is no rumble. Nintendo's own controllers and Joy-Cons still need Steam Input
- **Button pictures of our own** instead of the game's: a face button is one lit dot of four in a diamond, a direction one lit arm of a cross. They show the place, so they are
  right whatever is printed on the button. `tools/draw-glyphs.ps1` draws them. Pictures of your own in `<game>\glyphs` still win
- Fixed: when the game was paused while player 1 looked through a camera (Firewall), their half showed a grainy picture of what player 2 sees
- The pictures for a stick pushed in show just that, and there is another one for a stick that is moved
- Fixed: when player 1's controller dropped out while their pause menu was open, it counted as all buttons at once and changed look speed, invert look, aim
  assist, rumble and HUD size
- **Tried** in the game with simulated controllers: all 16 Survival maps of the disc, Terminal and all 16 missions (those with two roles both ways round), each
  loaded and played for some seconds with pictures of both halves, not to the end; both pause menus; Southpaw, Tactical, Lefty; the guest account over two maps; the lock with
  packets sent from the same PC, and from the lobby on. Tried with two real PowerA Switch controllers: the menus and missions, each controller unplugged and plugged in again,
  the new button pictures. **Not tried in the game:** the fix for the camera in a pause and the new pictures for the sticks (they only passed the test program), Switch controllers of other makers, a whole match, the Legacy and flipped
  layouts beyond the menu, packets from another computer or through Steam, Chaos from its own page (it needs an add-on)
- Known: the game takes about 75 MB more memory with every map loaded, with split screen on or off

## v0.6.1 (2026-12-27)

- An Xbox and a PlayStation controller could still be taken for one when both players pressed the same buttons four times in a row. In a mission player 2's
  controller was then dead, the game waited for it, and player 1 got PlayStation buttons. Now it takes twelve times in a mission, and as soon as both do
  different things for a moment they count as two, which also takes back a wrong guess. The same goes for two PlayStation controllers
- Blood and dirt on player 2's screen reached into player 1's half when player 2 was hit, and did not cover player 2's own half to its edges. They now cover
  the half of the player they belong to, and stay in it
- Night vision: the goggles' round edge was one picture across both halves, round at the outer corners only. Now each half has its own
- The turret or camera a player looks out of was invisible for their partner on the ground, too. Only the one who sits at it does not see it now
- Tried in the game with real controllers, side by side: an Xbox and a PlayStation controller together in Firewall, each of them as player 1's, and the
  new blood and goggles pictures. Tried in the game with made-up controllers, in Firewall: the turret in both roles (side by side), and blood and goggles
  of both players with the halves one above the other and in the classic layout, both ways round. Not tried in the game yet: the same buttons pressed on
  both controllers at once (the test program does it), and turrets in other missions

## v0.6.0 (2026-12-27)

- **Terminal and the other later Survival maps**: the game keeps them on a page of its own, where SPLIT SCREEN led nowhere. The lobby works there now, too
- **The console's own windows** for two players on one screen are back: difficulty of player 1 and of player 2. They were
  still in the game's files and nothing opened them. A on DIFFICULTY opens them, X for player 2; left and right still change the row in place.
  (The one for the roles shows both players' names, which are the same here: A swaps the roles in the lobby instead)
- **A difficulty for each player**, as on the console. Player 2 has the same as player 1 until they choose. The setting for the whole game is player 1's
- **Player 1's controller is our own code**: IW-Pad is no longer needed, included or loaded. PlayStation controllers work for player 1 without Steam, too
- **Both players turn and aim in the same way**: the stick's curve is the console's own, read from the game's files, where the PC version left it. Look speed 3
  is the normal one for both now (player 2's old setting is carried over), and player 1's settings are kept in mw3ss.cfg
- When the game is not the version the mod was made for, split screen is switched off and a window says so. Before, only the log did, and the mission could crash
- Steam can turn a controller into a keyboard for this game and hide it from the mod. The lobby says so now, and what to choose in Steam
- Gone with IW-Pad: its rows in the options, and its console style HUD when playing alone
- The setup program can be built with Visual Studio 2022, too (`build-msvc.cmd setup VERSION`)
- A test program tries all hooks on a copy of the game in memory (`build-msvc.cmd check`); the mod can be built with Visual Studio 2022
- Side by side with player 1 on the right: their half is no longer nearly black. The game's soft shadows in corners (SSAO) did that. It only makes them
  for player 1, so split screen goes without them now; the setting itself stays as it is
- Opening a window for the difficulty, or leaving the lobby, no longer swaps the two controllers
- On screens narrower than 16:9 the lobby's panel stands exactly below the picture of the map
- Tried in the game (2560 x 1600, a wired Xbox 360 pad for player 1, made-up input for player 2): the menus with the pad alone, Terminal from the lobby into the
  first wave, both windows for the difficulty and a mission with two different ones, about 105 pictures a second
- Tried with two real Xbox controllers: Terminal for a few minutes; Stay Sharp with player 1 on the right; player 1 at the bottom, in the full and the classic
  layout; Firewall with the roles both ways round (swapped with A), the cameras, and night vision for each player
- Not tried in the game: a whole match, the PlayStation pad for player 1, vehicles and missiles with player 1's pad,
  the lobby's notice about Steam
- Aiming with a real Xbox 360 pad as player 1 felt right to the one player who tried it, with the numbers as they are
- Not checked against a video of the console: the turn speeds (260 and 90 degrees a second, 90 and 55 while aiming) and the numbers of the aim assist. They are
  from memory of older console versions of this engine, not confirmed for this game. All stand together in `AimNumbers`; test builds change them while playing (`!aim yaw 260`)
- The setup without windows and the Linux installer were tried on a made-up game folder on Windows only. Not tried: installing through the windows of the setup, Linux itself, `tools/package.sh`
- Buttons have the size they have on the consoles (taken from the fonts of MW2 on the PS3, the same engine). The round Xbox buttons are as large as the PlayStation ones
- The corner with the ammo is laid out as in a video of the console: the D-pad on the right, always there, the ammo on a line to its left, the grenades below it
- The arrow of the mouse is above our lobby, no longer below it; texts stand in the middle of the highlighted line
- Not tried: the new corner with real items on every direction (seen with stand-ins); the larger Xbox buttons in a picture of this game (seen in MW2, the code is the same)
- Button pictures: after about three of them on the screen everything drawn later was missing, texts too (each was made of hundreds of small rectangles, and the game's list of things
  to draw was full). Each is one picture now
- The D-pad cross at the ammo is that of each player's own pad
- The D-pad no longer shines through the pause menu
- The simple drawn buttons of older versions are gone; if a picture cannot be read, the name of the button stands there
- Tried with a test program: all 27 buttons in four sizes, an Xbox pad and a PlayStation pad for either player

## v0.5.1 (2026-12-25)

- **The buttons in hints, menus and labels are pictures, as on the consoles**: the mod carries a picture of every button, in an Xbox set and a
  PlayStation set, and draws the one that belongs to the controller in that player's hands (DualSense or DualShock 4: cross, circle, square, triangle,
  L1..R3; Xbox pads and the Steam Controller: A, B, X, Y, LB..RT). With two different pads each half follows its own.
- A picture of your own is used instead when it lies in `<game>\glyphs\xbox\...` or `<game>\glyphs\ps3\...` (same file names, PNG). None is needed:
  the mod works without that folder.
- The D-pad of the equipment cluster (bottom right of each half) is the console's own cross now, not a plain square.
- Player 2's button in a hint sat far to the right, in the middle of the other half: the half's left edge was counted twice. Fixed.

Not tried:
- A real PlayStation pad: the pictures were checked on screen with the Steam Controller (Xbox set) and the DualSense was seen in the lobby, but the
  hints were only measured in pictures of the test build
- The lit arm of the D-pad (the direction pressed) is not drawn; the cross is plain
- Xbox pads borrow the PlayStation cross for the D-pad: one picture serves both


## v0.5.0 (2026-12-25)

- **Classic layout**, as on the consoles: two pictures set off against each other, the map of each player in the black corner beside their picture. In the lobby under PLAYER 1'S HALF:
  CLASSIC, TOP or CLASSIC, BOTTOM. Sizes and places were measured in a video of the console version; the rest of the HUD is as in the other layouts
- The number of the wave and of the enemies stand at the top there, where the map was
- There the directions (N, NE, E ..) stand outside the map: above it for the upper picture, below it for the lower one
- Tried with a test program on all 18 maps; nobody has played with it yet

## v0.4.1 (2026-12-25)

- Swapping the controllers in the lobby (Y): pressed by player 2, it swapped them and at once back again. Now both players can do it.

## v0.4.0 (2026-12-24)

- Side by side: in the lobby you choose where player 1's half is: top (as before), bottom, left or right. The choice is remembered.
- Controllers rumble: shots, wounds, going down, explosions nearby. On or off for each player in the pause menu. (PlayStation controllers
  read without Steam only by cable.)
  How strong it feels has not been tried by two players yet, nor has the swapping of controllers below: please report what is off.
- The end screen shows kills, headshots, accuracy, revives and times down of both players.
- The two controllers can trade places in the lobby (Y).
- The size of the HUD can be set in the pause menu, and player 1 finds look speed, aim assist and inverted look there, too.
- The health bars are gone, as in the game itself: the red picture tells it.
- An installer for Linux (SteamOS, Steam Deck, Steam Machine).

## v0.3.7 (2026-12-23)

- While player 1 changes the field of view, the pause menu goes away for a moment and both halves show what it looks like.
- Player 2, next to a downed partner: a tap reloads, holding revives. A tap at a shop still opens it. Where a text says "Hold", player 2
  has to hold now, too.
- Player 2 has the same gun after reviving as before.
- Behind a mounted gun player 2 now gets the shaking, the red damage arcs and the full sound of their own gun.
- When player 1 is hurt or dazed, the sound is no longer muffled for player 2 as well. A Predator missile speeding up shakes only the
  view of the one who steers it.
- Two PlayStation controllers without Steam are possible: one for each player. (Tried with made-up controllers only.)
- Two controllers could be taken for one when both players pressed the same buttons at times; player 2's was then dead. Controllers that
  go off, even both at once, come back to the same player.
- Menus with a controller only: a controller switched off in the options can be switched on again (hold START), A always works on the end
  screen, player 2 can go on there when player 1's controller is gone, and rows of the key settings no longer lose their keys.
- Quick shots with a pistol count for player 1, too, when the trigger is not let go fully.
- Subtitles, long ammo counts and the picture of a gun on the ground no longer cover other things.
- An error of the game in the middle of a shop could have saved level 50, or player 2's data, as player 1's. Never seen; everything is put back first now.
- Setup: an IW-Pad that was there before the mod stays. The mod no longer reads a file with test commands. The launcher says so when the game
  is already running, and answers the "optimal settings" question, which no controller could.

## v0.3.6 (2026-12-23)

- Each player has their own field of view (65 to 90): a new row in player 2's pause menu, and one at the bottom of player 1's (LT and
  RT, or the arrow keys left and right). Scopes, mounted guns and missiles keep the view the game gives them.

## v0.3.5 (2026-12-23)

- The rows of the split-screen lobby (difficulty, role, ready) can be clicked with the mouse.
- Closed a gap of a few milliseconds while the mod loads into the running game, in which the game could crash at the start.

## v0.3.4 (2026-12-23)

- With the mod installed, a single controller works everywhere again when you are not playing split screen: in the menus, in
  solo play and in the campaign. A PlayStation controller could be dead there, and so could the one left on after a split-screen round.
- With only one controller you can also leave the split-screen lobby again with B.
- When player 1 plays with keyboard and mouse, player 2's controller no longer moves both soldiers.
- A controller that switches itself off while the game is paused is noticed afterwards: the game waits until it is back.
- PlayStation controllers over Bluetooth: DualShock 4 should work now, and a DualSense in its simple mode should no longer hold
  D-pad up. (Not tried with real controllers yet.)
- AC-130 with player 1 as the gunner: switching the enhanced imaging took the colours out of player 2's picture.
- Survival: restarting while player 2 is in a shop no longer leaves player 2 stuck in it.
- Changing an option during a mission no longer saves the wider subtitles for solo play.
- The lobby panel should fit on 4:3 screens.
- Hit and Run: player 2's picture was jerky during the helicopter ride, and on the submarine it did not rock with the waves as
  player 1's does.
- "Press X to pick up" could show for player 1 with a controller while the hint faded out; it is "Hold X".
- Player 2's minimap moves smoothly. Its middle, and with it everything on the map, jumped 20 times a second.

## v0.3.3 (2026-12-23)

- Player 2 now sees the texts a mission types out letter by letter, such as the countdown "Help arriving in" of Little Bros.
  They were missing in every mission. (For player 2 they fade in.)
- Scopes with a second zoom (Barrett): clicking R3 zooms now, for both players. With a controller it did nothing.
- More hints show player 2's own button instead of a key of player 1.

## v0.3.2 (2026-12-22)

- **Fixed a rare crash when a match is restarted** (seen in Survival).
- Player 1: the button for the night vision goggles always works. The game itself missed most presses at high frame rates.
- Night vision: lamps no longer turn into white blobs that hide half the picture (both players).
- Player 2 on mounted guns and hacked turrets (Firewall): follows the stick at once again (slow since v0.3.0), aiming zooms
  in as for player 1, and nothing pulls the view aside any more.
- Player 2 behind a mounted gun or turret: the picture no longer slides on after looking up or down.
- Player 2 looking through a sniper scope no longer turns player 1's half black, and keeps the minimap.
- Player 2 as the AC-130 gunner: the thermal picture is dark with bright targets, as for player 1, and has its film grain. The left stick really zooms now. The instructions (zoom, weapons, enhanced imaging)
  are shown to player 2, too, with the buttons of their controller, Xbox or PlayStation.
- Player 2's objective texts are typed letter by letter in the corner, as player 1's.
- Player 2: steadying a scope with L3 is smooth (it moved 20 times a second).
- Player 2 turns as player 1 does: a light push on the stick is gentler, and aiming is slower.
- Player 2: the film grain of cameras moves (it was a still grey veil); the turret turns as slowly while aiming as player 1's.

## v0.3.1 (2026-12-22)

**Fixed (new in v0.3.0):** after a menu or at the start of a mission, player 1's gun left its second mode by itself (hybrid
sight, grenade launcher).

**Player 2 now also has:** night vision (Firewall: D-pad down), ringing in the ears after a flashbang, shell casings, the
flash of the left gun with two guns, and the soft glow around bright lights.

- "Reload" names the key when player 1 plays with the keyboard. Playing alone, prompts show the button, too.
- Split screen is only started with SPLIT SCREEN in the Special Ops menu; START no longer switches it on.

## v0.3.0 (2026-12-22)

**For both players:** subtitles once, at the bottom of the screen; the D-pad sits beside the ammo, clear of long gun
names; prompts name the one button or key in use.

**Player 2 now also has:** fog, snow and other effects meant for one player, the openings of missions (drawing the gun),
the look of a badly hurt player, markers of objectives with the distance, objective texts, a crosshair that turns red over
enemies, turning slowed by zoomed sights, the shaking of the Predator missile. Both players can be dazed or flashed at once.

**Fixed:** hybrid sights changed by themselves; things a mission hides from player 2 were drawn; the lobby set only one of
three difficulty settings; START while loading could turn split screen off; settings of Survival stayed on in the next
mission; when a controller drops out the game waits, nobody is left in a menu they cannot close, and each player keeps
their own controller.

The game also waits when player 1's controller drops out. After a restart player 2's view no longer spins, and the dive into
a Survival map is steady. Choosing "Resume" with A no longer makes player 1 jump.
Playing alone, the ammo and the D-pad are back at the ring in the corner.

All sixteen Spec Ops missions have been started in split screen, not played to the end.

## v0.2.1 (2026-12-22)

- Predator missile of player 2: the camera stays in front of the missile (it slid into it at lower frame rates), has the
  same zoom as for player 1, and no longer jumps to the ground at launch. The drone circles evenly and its own plane does
  not come into view. Player 1 no longer sees player 2's target boxes.
- Player 2 walks smoothly: the position is now even on every frame (it stopped and jumped several times a second, most
  visible at 60 fps).
- A match no longer ends with "server is not available" when the game cannot reach its online service.
- The question about "safe mode", which a controller cannot answer, no longer comes up.
- Runs on SteamOS through Proton (Survival tried, 1440p at 60 fps).
- The log says why a match ended.

## v0.2.0 (2026-12-22)

**Setup program.** One file that finds the game, installs the mod and controller support, and can uninstall them.

**Split screen is part of the game's menus.** SPLIT SCREEN stands under SOLO PLAY in Special Ops (in STORE's place) and
opens the game's own lists of maps and missions. Under the picture: both players, their controllers, difficulty, roles,
"ready" for both, and a countdown. Firewall and Fire Mission, which need two players, can be played. After a mission you
are back at the list.

**Player 2 has what player 1 has:**
- weapons: two guns at once, grenade launchers and hybrid sights, scopes, riot shield (hits and cracks), rocket and knife
  models, reload hint, red number when the clip is low, reliable switching
- the Predator missile: drone view, steering, target boxes, crosshair, thermal picture with motion trails; air support and
  bought squads on the D-pad
- mission seats: AC-130 gunner, security cameras with guns, helicopter, bomb suit with its visor
- flashbangs and stun grenades: white-out, frozen picture, drifting view, trails; crosshair and markers hidden meanwhile
- own armories (both players can shop at once), own hints, sounds, screen shake, blood and pickup pictures
- smooth turning at any frame rate

**Both players:** button pictures for Xbox and PlayStation controllers, shops open with one press, ready up with B /
Circle, larger minimaps, P1/P2 tags, aim assist, no mouse arrow in the menus while using a controller.

**Fixed:** static noise in gunfights in split screen, menu buttons also moving the player, aim assist aiming above downed
enemies.

**Known:** a claymore in player 2's hands is not drawn; Chaos and DLC maps are not tested; eight of the sixteen
missions have only been started, the other eight not been tried yet; not tried on Steam Machine / Proton.

## v0.1.0

First test version.
