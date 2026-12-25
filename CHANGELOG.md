# Changelog

What is new for a player, newest first. Built from the commits of this repository; B is the Windows build, L the Linux package of the same code.
The older history is in `docs/CHANGES.md` and `docs/BEHAVIOUR_CHANGES.md`.

## L20.17b (train 8), 25 December 2026: Linux released, Windows (B20.17b) in test

The Linux package has passed its flights and is in use. The Windows build of the same code is still being flown.
Known faults: on the Community training map do not buy a second Perry after losing one (the game stops); long lists of goals can lie under the help line of the briefing page; IJN31 can stop when its second phase begins.

**Missions**
- Normandy (the landing on Omaha beach) is in the release again; the stop in its support map is found and fixed.
- New mission Truk (Operation Hailstone, 16-18 February 1944): seven stages with changing pace; you choose what falls first.
- Several scripts end or go on when the ships or planes they wait for are lost (WW2TRUK ends its mission only when the dark screen is done).

**Ships and planes**
- Four new small warships drawn from stock parts (a post-war patrol ship among them, which flies its own ensign and fires its bow gun flat over the bow).
- The Sea Fury no longer crashes when placed (its loadout uses slots it has); the Typhoon has a hull specification.

**Picture**
- A hull side that the sun only grazes no longer shadows itself (crawling stripes on turning ships).
- Runways, taxiways and roads of BSM06 and Midway (and the map-screen copies on Luzon, BSM06 and Midway) no longer flicker against the terrain.
- Every shader of a session is made before play, so there is no stutter from compiling a shader in the middle of a mission.

**Menus and text**
- The unit gallery no longer waits 100 ms at every step.
- The game writes a line in its log when the player would see the name of a text instead of the text.

**Faults repaired**
- Units removed late (a part that joined late) leave the lists of the world before their memory goes; mission-owned state is cleared at the end of a world and a class.
- Safer start and end of threads, the ocean worker is joined before the renderer ends, a settings read is protected (Linux).
- The Linux package self-test says plainly when the films of the game folder are missing.
- Slow frames are reported with the owner of the time (a "hitch" line in the log).

## B20.12 to B20.16 (24 December 09:06 to 25 December 16:24)

**Missions**
- Missions that could not be won now can: Japanese missions got historical support (CHG06, CHG08, CHG09, JM06, IJN11, ESMP07, ESMP08); night missions stay winnable; CHG09 ends when the ships are out of torpedoes.
- River Plate and Okinawa: if your ship is lost you go on with another one. Okinawa part 2 ends after 12 minutes.
- Savo: the southern group fires back 75 seconds after the alarm (was 30).
- Many missions no longer stop or hang when a unit they wait for is lost, sunk or has no torpedoes left (USN01, USN03, USN04, USN06, USN09, USN11, USN14, USN16, USN21, IJN02, IJN13, IJN14, IJN15, JM04, JM12, JM14 and others). USN04 no longer stops when the Shoho is sunk before phase 2.
- Fixed objectives and texts: all missions checked against their scripts in five languages (wrong facts, counters, defeat lines), 1,161 mission and loading-screen texts that were never translated, 71 multiplayer texts, ship names of Japanese warships in kanji.
- Objectives of more than one line fit the pause menu, result page and briefing.
- Scripts can run a quiet stretch of a mission 1 to 8 times faster (SetTimeCompression).

**Ships, planes and weapons**
- Missiles: seen from launch to hit (model at any distance, booster and cruise fire, a glow at the tail), the player's shot goes to the target he chose and he is told when it cannot be fired, the weapon line counts what is left, SAMs are fired only at aircraft and incoming missiles, AI ships leave small boats to their guns.
- Ceilings by plane class (127 classes): pilots cruise and bomb at the heights of their type; B-17 and B-29 missions at their heights; the altitude gauge follows the scale of distances.
- Bomb sight for every level bomber: height and wings held, wheel zoom, ring colours, a fighter arrow 45 seconds before the fighter, marks the ship the bombs will meet; the bombers' formation is closer.
- Anti-aircraft aids for a player at the guns: lead mark, altitude in the labels, far marks, air warning. Flak and fuzes follow the date of the war (no VT fuze before 1943).
- The AI chooses the shell that takes most hull points; ships keep their course, spread their fire and retreat only where it can succeed; helm: the real rudder turns the ship, tight turns are foreseen, followers keep clear.
- Night fighting: ships go for the echo on their own radar and do not fire blind; no gun is laid by eye from farther than 12 km at night; star shells make the eye close.
- Every gun plays the sound of its calibre; massed fire has its own bed of sound.
- Deck crews and fire teams on about 60 ship classes that had nobody (Essex, Hornet, Lexington and others); hose teams, gun crews that go round with their gun; fires get smaller under the hoses.
- Planes: flaps of planes with fixed wheels follow the gear lever, dive brakes open in a dive, flap hinges of the Avenger and Wildcat fixed; a squadron has at most five planes.
- Post-war ships: gun arcs fixed, torpedo tubes with a model; Liberty, Kilmuir and the trawler swim at their waterline.

**Picture**
- Hull damage marks (on by default): scorches, soot from the live fire, torpedo tears at the waterline, marks that stay on turrets, barrels and plates that move.
- Bow wave and water: one crest from the stem, torn lit water instead of a glowing bar, green water over the forecastle, bow spray, foam that follows the state of the sea, no foam grid from above.
- Weather: new rain (thin streaks, rain rings on the sea), lightning that lights sea and sky with thunder by distance, three overcast skies for 19 missions, no sun glitter behind thick cloud, rain and storm end with their mission.
- Searchlight beam: see-through, no squares, the ship it falls on is lit and keeps its paint.
- Upscalers (FSR 2, DLSS, TAA): real scene depth, motion vectors without noise far from the map's origin, one scaling step to the size really shown (also on a scaled 5K desktop).
- Thin details (railings, masts) no longer flicker under MSAA; vertex depth from w with one rounding (hull flicker).
- The sun glare and rays draw again; a compiled shader is chosen by the text it was made from.

**Menus**
- A new profile: Enter alone goes on with the name Player; the user name of the computer is no longer used.
- Graphics menu: upscaler row shows the real sizes and says when a restart is needed; Render scale is greyed under TAA, FSR 2 and DLSS; plainer names and help.
- Double click in the Support Manager takes the chosen entry; the Support Manager and Power-up Manager say what is in the weapon set under the cursor (five languages); air group presets are not lost when the disk is full.
- A stored screen size that the monitor does not have becomes the monitor's own size. Subtitles without a voice follow the subtitle option.
- Linux: the game opens on the main monitor (or `monitor=` / `--monitor N`) at the size of that monitor; a renderer on its own thread is the normal way; frame cap and VSync of the menu are kept; the profile screen at "press Enter" as on Windows; the player's country from the language setting; the mouse is taken back after Win or Alt+Tab.

**Faults repaired**
- Many more memory faults closed after B20.11c: scene and class files with a missing or wrong entry, yards, airfields and convoys with something missing, script functions called with a unit that is gone, and stops in single missions (BSM02, JM05, JM07, JM16, USN04, CHG06 and others).
- Crashes at the end of a mission and on the second mission of a session (one register lets go of the old mission's objects); a crash in the middle of a mission in the walk over the live effects; a crash in USN09's bomb sight.
- A full disk or a game killed during a save no longer costs the profile; a cut checkpoint or options file no longer costs progress; a new player on a nearly full disk no longer waits for ever at the title screen.
- Quitting after Options > Apply no longer stops the game; Apply on the Video page reaches the renderer.
- Linux: ships lose speed in turns as on Windows, save folders with accents no longer end the game, a read-only package starts a second time, a deleted `options.txt` is made again in full screen.
- Logs are written by one thread through a ring in memory: no game thread waits for a log write.
