# What to look for next

For whoever works on this, person or AI. The aim: find faults before a player does, and fix each one everywhere at once.

## How to go about it

1. **Say which kind it is.** *Universal*: in the engine or a shared script; fix it there, once, for all missions. *Per game*: the three mods (World at War, MW2, MW3) are separate
   programs; a fault found in one is likely in the other two, so check them the same day. *One scene*: a mission's own script; only then fix the mission.
2. **Search instead of waiting.** Nearly every fault so far was one of these:
   - a script uses `level.player`, `get_players()[0]` or entity 0 (distance, looking at, touching, rumble, who is the target)
   - the engine does something for local client 0 only, or keeps ONE value for both halves (a timer, a list, a fade, a sound channel): the second half uses it up or overwrites it
   - the game believes the second player sits at another computer and waits for a message from there, or sends one there
   - something is worked out from player 1's camera (sound, fog, shadows, effects, level of detail)
3. **Test the players apart.** Player 1 stays at the start, player 2 goes far ahead alone; then the other way round. Side by side nearly everything looks right.
4. **Measure before and after** with a line in the log of a test build, and count. "Sounds right" is not a result.
5. Write down what was not tried, here and in the changelog. Take a line out only when it was seen in play.

## Known open in MW3

- [ ] The scripts of the 16 missions (`so_*.ff`) were read for `level.player` and `level.players[0]`: one fault, corrected (`kScriptFixes`: bytes of the loaded script). Before calling a place a fault,
      follow it back to the start of the mission: two that looked like faults are only reached by one player alone, or from a start in the middle that the developers used
- [x] The shared scripts were searched for `level.player`: distances (`shout_distance_here`), touching an area (`hook_touching`), who is the target (`kScriptFixes`). Tank shock and
      vehicles whose explosion kills player 1 only are in the scripts, but no mission for two uses them
- [ ] Not seen in play: a rocket that flies past player 2, a helmet that stays, a helicopter that crashes near player 2, the transport helicopter in Survival
- [ ] The game keeps the shared scripts from one mission to the next, corrections included: to compare with `!old 9`, start the game anew
- [ ] Milehigh: player 2 starts with 75 spare rounds for the pistol, player 1 with 60. The mission's own script does that; left as it is
- [x] Shaking and rockets, which were player-1-only in MW2: were so here, corrected. The rumble that scripts ask for goes to player 1 only: the mod makes its own from shots, wounds and shaking
- [ ] A dying soldier's last grenade beside player 2; answers and names of places called out near player 2 alone
- [ ] A long mission with much radio to its end (only the first minute of four was watched after the change)
- [ ] Online co-op (a friend, one screen each): the controller prompts (ready up with B, Hold to pick a gun up, reload with
      the player's own button, left stick to drive) and the B ready-up itself, as host and as guest; as a guest, whether
      "Hold" to pick a gun up fits the host's game, and that the shops still say Hold
- [x] Single player Survival with a controller: B readies up without crouching, shops say Hold and open when held, reload
      shows the controller's button; with the keyboard the reload prompt is unchanged
- [ ] Single player Survival: a gun on the ground still says Press, not Hold
- [ ] Single player: left stick to drive, and the prompts in the campaign
- [ ] The Delta camp: the white square on the door in both halves; compare it with the plain game
- [ ] The corner with real items in every direction of the D-pad; controllers swapped; how strong rumble feels to two people
- [ ] Missions never played through for two: see the list in the changelog of the first version
- [ ] Steam Machine: this version

## The same list for every mission (tick per mission, players apart)

- [ ] Start, checkpoint, restart, both down, mission end, on to the next one: nothing left over (fog, messages, hints, sounds)
- [ ] Each player: every weapon kind, mounted guns, grenades, knife, picking up, swapping; bullet holes, shells, muzzle flash, sound of both
- [ ] Each player: hints and buttons of their own pad, objective markers, compass, stance, ammo, hit marks, damage arrows
- [ ] Enemies: shout, see, chase and shoot whichever player is near; areas that send enemies also react to player 2 alone
- [ ] Vehicles, companions, doors: do they wait for player 1 only?
- [ ] Rumble, shaking, slow motion, flash, blur, water, night vision: in the right half, and both when both are hit
- [ ] Radio and speech: every line once, none missing, the mission goes on after it
