# Behaviour changes

Where our readable code answers differently from the game on purpose. One line per change: what, why, where. "CHUA THU" = not yet seen in the game.
Numbers may also differ in the last digits everywhere: the code counts with plain floats.

## Scripts and mission rules (`src/modules/lua_cpp`)
- A script function that gets a unit which is gone does nothing; the game read freed memory there and could crash.
- `Objectives_Add`, `AddUnit`, `RemoveUnit` (`src/x64/clean/own/script/objective_targets.cpp`, 24.12): a unit that has ended is left out as a target, alone or in a list. The game took its table for a list of places and stopped at address 1C (USN04, Shoho sunk early), or put a marker at 0, 0, 0. `DisplayUnitHP` leaves it out, too (stop at address 174); with no unit left the counter hides itself. Flown on Linux only.
- The order of calls into the game inside one function may differ where the result does not depend on it.
- Scripts hold units and effects by handle (`src/x64/clean/own/script/lua_handles.h`, 20.12, not flown). A copy of a unit table that is older than the unit reads as "no unit"; the game read freed memory, or another unit at the same address.
- `DestroyEffect(pointer)` with an effect that has ended does nothing. `DestroyEffect()` still ends all effects. `StopEffect` of an ended effect does nothing.
- A save writes an effect as nil. The game took it for a unit and wrote a wrong unit number. A unit that has ended is written as nil, too.

## AI (`src/modules/ai/clean`, switches `[ai_clean]`, all off by default) - CHUA THU
- A plane whose leader is gone keeps its controls for this step; the game crashed there (`followControls`).
- Empty places in the lists of known enemies, of neighbours and of a squadron are passed over; the game used them (`keepApart`, gun choice).
- `keepApart` looks at the first 64 neighbours at most.
- A gun knows at most 32 classes of ships it likes; the game has no limit.
- A coast line without length is a point; the game took an unset value as the place on it, so the distance was a matter of chance.
- A ship exactly level with a corner of an avoid zone: the game could count that corner twice or not at all and take the ship for inside or outside wrongly.
- An avoid zone without corners pushes nobody (`slideAlong`); the game used an unset point.
- The repair clock is no longer part of `[ai_clean] clocks`; the older copy does it alone, as with the switch off.

## Cameras (`src/modules/camera64`, switch `[camera64]`, off by default) - CHUA THU
- No known change of behaviour besides the last digits of the numbers. A camera that stands exactly on an edge (water line, end of a range) may decide the other way.
- A fault while a camera is read switches our cameras off and the game's own step runs; in the game itself that fault is a crash.
- The checking of camera steps by BSP.exe (`check=`, old mode 1) is gone; `mode=1` now means: our cameras run.
- Binoculars (23.12): raising them moves the eye along the line of sight again (`[scale] binoc_offset=1`, the game's own rule: ZoomOffset 1.25 x the seat's distance, Yamato from 240 m behind the ship to 60 m ahead of its middle). With `binoc_offset=0` (scale study, B20) the eye stayed on the seat behind the ship and the own superstructure filled the view on 85 of 209 ship classes. A surfaced submarine's eye goes by the same rule from its own seat; the game used ZoomOffset x the class Length, which left the Typhoon's eye behind its sail and put the Kilo's inside it. The ray from the screen centre is the same, so aim, reticle, ranges and shells do not change. Check: `tools/checks/binoc_view.py --plant` (every ship class, the forward 120 degrees, every zoom level; run by player.py names).

## Effects and sounds (`src/modules/effect/cpp`) - CHUA THU
- A particle model with a step time of 0 is not updated; the game never left its loop.
- A particle model whose list of files is empty, or that gets no memory, is left out; the game used a null model.
- Picture numbers of sprites and ribbons never fall before the first picture, and an animation without pictures shows the first one; the game divided by 0 or read in front of the table.
- A ribbon without places, or with one picture that repeats, draws nothing; the game read outside its buffer.
- Trace lines, foam trails, lights and lists that get no memory stay away; the game wrote through a null pointer.
- The remembered point of a sampled curve is checked against the number of points (`sampleCurve`).
- Foam without width, air sound and water drops whose range has no length use 0; the game got "no number" from 0 / 0 and passed it on.
- A sound event without parameters answers with a range of 0 (`findParameter`); the game read in front of the list.
- Empty places in the list of live effects are dropped; an effect without a node and a missing sound class are passed over.
- A single object of the game (effect and sound managers) that gets no memory is not entered in the list of things to end.
- A channel whose sound library gives no answer counts as silent (`isChannelAudible`); the game used an unset value.
- Particle step counts use plain floats on every thread; the game counted more exactly on its job threads than on the main thread.

## Models and animation (`src/modules/anim_cpp`) - CHUA THU
- A copy of a mesh leaves out a part that gets no memory; the game wrote through a null pointer.
- Without memory for more models or meshes the answer is "none" and nothing is entered in the list; the game entered a null chunk and used it.
- Hits on collision meshes, foam trails and frame numbers are counted with plain floats on every thread; the game counted more exactly on its job threads than on the main thread.

## Menus and HUD (`src/modules/gui`) - CHUA THU
- Texts of the program (`"globals.ok"` and the like) are our own copies; the game reads the same letters from its file.
- Positions, sizes and clocks are counted with plain floats on every thread.
- The arrow at the edge of the screen for a unit exactly level with the middle (`projectOffscreenArrow`): it points to the side the unit is on; the game could mirror it.
- A shadow of the show room's light that could not be made is passed over (`registerUnitLibrary`); the game used the null pointer.
- The health of a squadron counts the five places of planes at most, and an airfield cursor that points to nothing lists nothing (`listHangarClasses`); the game read on.
- Live gets no second question about the state of the menu inside one update (`activityNumber`).

## Debug drawing of the producer removed (`src/x64/clean/own/strip_rep.cpp`, module strip_debugui, 17.12 lane F)
- The debug line drawing of avoid zones (004166E0, 00416840, 004169A0, 004178B0, 00417990), convex hulls (006FB030) and ship AI boxes (009D7260) does nothing: these were the producer's debug tools, never shown in a release game. Empty bodies with the exe's stack cleanup (ret 4 / ret 0, checked in the exe), no result is read by a caller.

## Reads and writes past the end stopped (17.12 lane F, from the lane E open rows)
- Vertex streams of a mesh (`src/x64/clean/own/shared/mesh_streams.cpp`): streamOf (00B73260) answers nothing for a stream the mesh does not have, and setStream (00B73BB0) keeps no stream at kMaxVertexStreams or more (rebuildLayout 00B865A0 takes its first stream through streamOf, so a geometry without streams gives its section none); the game read the slot words past the end (at index 6 it took the count as a pointer) and wrote past the six slots. Logged once per mesh. For the player: a model with more vertex streams than the game expects (a modded or broken model) is drawn without the extra ones instead of crashing or showing garbage.
- Traffic out of view (`hideTraffic`, 00487940, `scene/visibility.cpp`): ends the shown traffic up to the smaller of the wanted count and the list; the game went on to the wanted count and asked for list places it did not have (the checked vector calls _invalid_parameter, BF6713, which ends the game in a release build). For the player: the game no longer closes when more ships or planes should be hidden than it is tracking.
- Streams of a drawn part (`addStream`, 00B85B80, `render/geometry.cpp`): a missing stream or one past kMaxSectionStreams is left out (logged); the game counted the null pointer up (a fault at +4) and wrote past its four stream slots. For the player: a broken or over-sized model part is drawn without the missing stream instead of crashing.
- Bones of a skinned model (`setBone`, 00B90600, `scene/nodes.cpp`): a bone number outside the bone list is not written; the game wrote past the list. For the player: a skinned model with a wrong bone number no longer corrupts memory (random crashes later); that bone just does not move.
- Online statistics upload (`upload_tick`, 00757CE0, `no_online.cpp`, switch no_statistics): does nothing. For the player: the game sends no play statistics to the old (closed) servers, and never waits on them.
- Roles of a unit (`openRoles`, 00927D20, `ships/unit_basics.cpp`): the side of the unit is only taken from a player number that exists (0..7); the game read past its list of players for any other number than 8 (nobody) and 9 (everybody). For the player: a broken mission or network message can no longer give a unit a random side.

## Particle curves that cannot be read (`src/x64/clean/own/effects/curves.cpp`, CurveKeys::construct, 17.12 lane G)
- A curve line in a particle file that is not Const, Linear or Hermite gives a constant curve of the first point. The game left the kind unset: makeCurve (AFBF60) then gave no curve and the reader (e.g. B0332D) wrote to it, so the game crashed while loading the effect.

## Weapon-group icons of the HUD: no icon for a missile launcher (`src/game/weapons/weapon/src/weapon_more4.h` hud_layout_sights_t = 0x547A20, twin `own/lanec_scene/xscene428d30_01.cpp`, 20.12 HUD-DOTS)
- The game draws one icon around the crosshair for every gun of the chosen group (upper arc for a MainPlatform platform, lower arc for the others). The mod's missile launchers sit in a stock group by their device Function (Harpoon = TORPEDO, Tomahawk = LIGHTARTILLERY, SM-2 = FLAK) although the player fires them from the missile groups 6 / 7, so the Burke showed 2 gun icons for 1 gun and 3 torpedo icons for 2 tubes. A gun for which `weapon_groups::leavesStockGroups()` is true (the test Unit_HasWeaponGroup and the aim message use) gets no icon. Stock ships have no such gun. The same rule (23.12) covers the mod's script parts, guns only in form (SUBDOORS torpedo tube doors, missile hatches, the Iowa 1984 launcher decorations: LIGHTARTILLERY copies of device 698, known by their Name): the Type B I-111 showed 1 + 6 gun icons for its one 14 cm gun, the Gato 1 + 10; they also leave the stock groups, so the player's crosshair no longer turns the doors and fire no longer pulls their trigger. Check: `tools/checks/hud_group_dots.py` (+ `--selftest`, run by player.py names).

## Floating particles past the end of their buffer (`src/x64/clean/own/effects/particle_draw.cpp`, drawFloating, 17.12 lane G)
- When the vertex buffer for floating particles (on the water) is full, a further particle is not drawn that frame. The game (B08210) has no check: it wrote the four corners past the end of its buffer, over whatever came next in memory.

## Effects that scripts and our C++ ask for (`src/x64/clean/own/effects`, 20.12 fx_keep)
- Every effect in `kept_effects.h` (77: all names and numbers that scripts, missions and C++ ask for) is loaded with every scene, after those of the scene file's own list `AffterEffects` (preloadEffects, 004D0EE0). The game loaded only what the scene file and the loaded classes name, removed the table `Effects`, and ended when a script asked for another one. For the player: torpedo bubbles, the gun-loaded cue, smoke and fires of the mod missions are there in every mission. `tools/checks/kept_effects.py` fails the build when a caller is not in the list. NOT yet flown.
- An effect at a place whose kind is missing (createAt, 008685E0) is no effect, as createOn (008689C0) has always answered; the game read address 0Ch (crash USN05, 20.12). This guard existed before; batch 3ae1f3254 (17.12, rows follow the exe) took it out of createAt. The log names the effect and the script line once.
- `MachinegunHitWater`, `MachinegunHitGround` and `LargeBombExplosionGround` are asked for by stock scripts but were never defined: no effect (they ended the game).

## Guards that rewrites had taken out are back (`src/x64/clean/changes/*.tsv`, 20.12 GUARDS1220) - not flown
- Between 15.12 and 19.12 several batches made C++ rows equal to the exe and removed tests that had been added on purpose. The judge cannot see that: where the exe faults, the case is left out. Back: the list of running effect parts (008679D0, 00866CD0), effect kinds (00870D00), curves of particle files (00AFC470), the line buffer of particle files (00AF5740), pictures, materials and models of particles (00B06A90, 00B07660, 00AF90A0), models and meshes (00B87E80, 00B88430, 00B87260, 00B93800), the sea before it is made (00B960C0, 00B962E0, 00B96450), an empty list of pages (00AA3F70), an AI group without members (00A14DD0 and the others of `group.h` frontMember), a target that is no ship (00A046C0), a meeting point at distance 0 (009E2020).
- For the player: a broken or unusual file or an emptied group gives a missing picture or an idle group instead of a closed game. Where the stock game did not fault, nothing changes.
- Four guards were in C++ bodies that `config/game/replace.ini` switches off, so they never ran: 00836920 (order "move on path" without a path), 0084BF00 (a step without a shot), 00910500 (score level), 004CAD40 (replacing an empty text, endless loop). They now also stand in the generated bodies that run.
- Every row of kind safe, fix, bugfix, safety or limit names the code of its guard in the column `proof`; `tools/checks/guard_proofs.py` (run by player.py) fails the build when the code is gone, a row has no proof, or the body is switched off. A guard dropped on purpose gets the kind `exe` with the reason.

## A unit that sees more than 80 targets (00864FE0, 20.12) - not flown
- The guns of a unit choose from the targets in reach. The exe keeps them in 80 places on its stack and does not count: target 81 wrote over the first one, and the game closed or a gun aimed at a wrong object. Our lists grow (`own/ai/gunnery_candidates.h`); up to 80 targets nothing changes. Test: `tests/limits/gunnery_candidates_test.cpp`.

## No gun fires through its own ship (25.12) - flown on Linux, not on Windows
- The game asks for ground and other units in the line of fire, never for the shooter's own hull; only the `Windows` of a platform keep a gun off it. The Perry's 76 mm had a full circle and shot through mast and funnel. `tools/mod/validate/gun_arcs.py` measures every gun of every ship on the models; `tools/scale_release_stage/gunarcs_layer.py` writes the corrected windows (`zz_zz_gun_arcs.lua`, a data layer).
- What the player sees: over an obstacle a gun has a higher least elevation, under an overhang a lower highest one, and where nothing is free it turns through but does not fire. Many light AA guns can no longer fire down over their own rail.
- Guns that looked over their own ship to the other side (+ is to port) are turned round: all S / P guns and throwers of 1955, 1957, 1958 (`tools/postwar_units/units.py`) and three AA guns of 357. Windows past 180 degrees (100 .. 260: the game cuts them off at 180) are written as two: 26 guns.
- 0085AD80 (`own/weapons/sectors.h` turnToMake): on the long way round the turret keeps the pitch its target needs; the game drove it to 0. Test: `tests/turret_turn`.
- Measured from the bore, not from the trunnion (a 40 mm: 16 cm = 3.8 degrees at the wall of its tub); painted rails and nets, ropes and the crew are no walls. Test: `tools/mod/validate/test_gun_arcs.py`.
- Flight `tools/linuxfly/gunarcs` (BSM03: Perry, Fletcher, Iowa, Baltimore, Yamato 1945, targets all round; `attack_trace=1` writes each round): old 1,842 of 43,873 rounds through the own ship on 5 of 5 ships, new 0 of 39,551. The Iowa fires 22 % fewer rounds, more than half of that at two 40 mm mounts that stand behind a wall.

## What a ship missile may be fired at (`src/x64/clean/own/weapons/missiles/target_rule.h`, 25.12) - not flown
- Anti-aircraft missiles (SM-1 / Standard, 5V55R, 9M83) go only at aircraft and incoming missiles. Before, their launcher took whatever the flak crew or the ship aimed at, PT boats included.
- Harpoon, P-1000, P-700 and YJ-18 go only at ships and surfaced submarines; the Tomahawk also at land targets.
- For the player: a missile that cannot hit the ordered target is not fired, and the HUD says so. (25.12: flown on the A40, Linux; Windows CHUA THU.)
- (25.12) While weapon 5 or 6 (missiles) is chosen, the crew and the automatic salvos of the steered ship launch no missile; before, the crew emptied the cells and the player's presses found nothing. A press while loading waits 2 s (10 before) and the weapon line counts the seconds. With another weapon chosen the crew leaves one loaded SAM cell on ships with several.

## The player's missile goes to the target he chose (`src/x64/clean/own/weapons/parts/weapon_groups.h` playersAim, 25.12) - flown on the A40 (Linux), Windows CHUA THU
- The target chosen with T or right click is kept while it lives. Before, a press of T that found nothing left the ship's own automatic target in place and the missile went there.
- Chosen target gone before the launch, or none chosen: the enemy under the crosshair. Nothing there: an anti-ship missile is not fired and the HUD says "NOT FIRED: NO TARGET"; an anti-aircraft missile takes the ship's own pick of aircraft and missiles.
- Chosen target gone in flight: a Harpoon takes no other ship, it climbs and bursts. The Tomahawk (datalink) still takes the nearest one ahead.
- The crew of the player's ship no longer launches anti-ship missiles by itself; automatic salvos wait while he has a target and for 20 s after his own shot. Other ships are unchanged.
- T takes the identified enemy nearest the crosshair within 5 degrees (less with zoom) when none is right under it, and says so when there is none.

## Whom the missiles are fired at, and how many (`missiles/target_rule.h`, `src/shared/salvo_plan.h`, 25.12) - flown on the A40 (Linux), Windows CHUA THU
- The player presses with an anti-aircraft missile and the chosen aircraft is out of reach: nothing is launched, the HUD says "NOT FIRED: TARGET OUT OF REACH"; none chosen and none in reach: "NOT FIRED: NO AIRCRAFT IN REACH" (before: "OUT OF RANGE", and the missile flew and fell into the sea). Reach = what the missile itself can fly, with the aircraft's movement and the way over a hill: Standard 6.5 km, 5V55R 8.1 km, 9M83 7.3 km. Anti-ship missiles keep the warning and fly.
- A crew passes over an aircraft that already has an anti-aircraft missile of its side on the way (an incoming missile: two) and takes the next target; none left: it keeps the missile. It holds for every ship; the player's missiles count, his own press is never refused for this. A missile that ended without a hit or is out of fuel no longer counts, so the aircraft gets the next one. Before, only the limit of missiles per ship (2) held them back, and several ships fired at the same aircraft.
- The computer's ships fire no Harpoon, Tomahawk or other big missile at a torpedo boat or landing craft (the type of its class) as long as one of their working guns reaches it; the gun fires. Farther away it gets one. Two launchers no longer fire for the same last place of the salvo plan (it was counted only every 0.25 s), so a target never gets more than the plan allows. The player's ordered shot and the ship he steers are not limited.
- The weapon line says how many missiles are left where the game keeps a true number: "12 LEFT" for the Harpoon of most ships and the P-1000. They come from the ship's torpedo stock, which its torpedo tubes use too. SAMs, Tomahawk, P-700, YJ-18 and the Harpoon of the Iowa 1984 are refilled for ever in the data: no number.

## Missiles and hills (`src/shared/msl_terrain.h`, 25.12) - the climb and the way over land flown on the A40 (Linux); the refusal LAND IN THE WAY and Windows CHUA THU
- A ship's anti-aircraft missile climbs over a hill between it and the aircraft first and then turns onto the aircraft. If the way over the hill is longer than its reach, it is not fired.
- Harpoon and the other sea skimmers go over islands, not round them (as before), but look closer at the ground and begin the climb earlier: some of them still brushed a slope.
- The player's own missile is not fired either when the land blocks it, and the HUD says "NOT FIRED: LAND IN THE WAY". A ship that is only too far away is still a warning, and the anti-ship missile flies.
- (25.12) Nobody stands beside a missile launcher any more (Perry arm, vertical cells of ten modern ships): the crew table took every launcher with a flak or gun Function for a gun with loaders.
- (25.12) The arm launcher of the Perry turns to the target, lifts, fires along its rail and stands up to load: a press is answered 1.2 to 3 s later, SM-1 every 10 s, Harpoon every 22 s. A target astern: it stops at 145 degrees and fires steeply, over the ship.

## Close-in weapons are fully automatic (`src/x64/clean/own/weapons/aa/ciws_rules.h`, `gunners.h` ciwsStep, `parts/weapon_groups.h` isAutomaticGun, 25.12) - not flown
- A gun whose bullet is named CIWS (Phalanx, 30 mm AK-630 and H/PJ-11, the 40 mm test mounts) belongs to nobody's gun group. Before, the aim message of the AA group (00954210) still took it, because it accepts by the device's Function (AAMACHINEGUN) and never asks 00728A90: with every message the mount was turned to the mouse, and without a target it simply followed the player's aim. `weapon_groups.h` leavesStockGroups now says no for it, in the one place that the group test, the aim message and the sight icons share.
- It looks 3 x as far as it reaches, only where the free sector of its mount lets it fire (the ship's own turret limits). Order: missiles coming at this ship; planes on an attack course (pass within 350 m in the next 40 s) by time; what else is in reach; what is still far. An attacker that needs more than 3 s to come into reach waits behind a plane that is in reach already. What flies away is no target. A target a sister mount has counts for less.
- It fires only in reach, in bursts of 1.5 s, looks 0.35 s at the result, then goes on or takes the next one. Lead from the target's measured speed. 2 s after the last target it goes to its rest position and stands still.
- It has its real magazine: 1,550 rounds of 20 mm, 2,000 of 30 mm; empty = `[aa] ciws_reload` seconds (120) without fire; after 10 s without a target it is filled up again. Before: endless.
- Boats (torpedo boats, landing ships) only for the 30 mm guns, which really had that mode; Phalanx got it with Block 1B in 1999. Before: every CIWS fired at them.
- For the balance (ciws_rules.py battle, a made-up raid of 16 planes, 200 battles each): the hits on the ship stay the same (-0.4 to +0.3 of 2 to 4); planes downed are the same while a round hits well, and up to 28 % fewer with one mount and a poor hit rate, because nothing is fired at planes that have dropped and leave.
- The kill of a missile is still the script's dice (smartweapons.lua luaCIWSControl): it does not ask where the mount points or whether it has rounds.
- HUD: a ship with a CIWS shows "CIWS AUTO <rounds>" above the shell and range plate (data layer `tools/scale_release_stage/ciws_layer.py`, which also gives the mounts their real turning speeds: 100 / 86 and 70 / 50 degrees a second instead of 200).
