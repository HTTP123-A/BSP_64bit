# Changes

## 14 December 2026: one tree for the 64-bit program
- The program is one x64 process. The 32-bit DLL, the launcher, the second process for 64-bit work, the messages between them, the xlive stub and the 32-bit tests are not in this tree.
- Gone with the second process: the remote paths in the sensor rule, the damage of a hit, ten script functions, the target choice of guns and the sound channel. The same C++ now runs in place.
- The translated code of the game is no longer stored. `build.py` makes it from the game's program file.
- Sources lie by subject (`src/game/<subject>`), not by the history of the project.
- Same functions as build TRAIN2 of guest64, compared by name. Seen in the game: IJN11, 60 seconds, without window, before and after the removals.

## Build TRAIN3 (14 December, evening)
- New from guest64: clean code for mission, ships, AI, planes, physics, ocean, scripts and rendering; the line with frame rate and load (`overlay=1`); the start program without boxes for tests (`box=0`).
  Which of it runs: `config/replace.ini`.
- A source file that holds several parts is compiled and linked once. In guest64 the files `render/service.cpp`, `geometry.cpp` and `batches.cpp` were in the program up to four times.
- The settings are read from `config/game/bsp_ultra.ini` beside the program; before, a fixed path on one PC was used. A `bsp_ultra.ini` in the game folder is not read (it belonged to the 32-bit game).
- Program and saves may lie inside the game folder: `user` is kept apart from `user_folders` by its whole name. Seen with the start program: IJN11 60 s, menu, exit, without window.
- The package has `bin/config/game/bsp_ultra.ini` and `bin/build.txt` (commit of this tree).

## B10.106 (21 December): planes read their 64-bit owners - what the first flight must look at
Seven places read a plane's state, angles, control samples or cockpit pose from the old 32-bit layout, where the value can be old (the control samples always were). They ask the owner now. Four of them are in the older ports, which the judge does not build: only a flight tests them. If one is wrong, this is what it looks like:
- Pose between two physics steps (7D9F60): the plane stutters or jumps at high frame rates, or a banked plane does not swing its nose round smoothly in the turn.
- Pose step of every plane (7C6500): propellers stand still in flight or turn on a parked plane; ailerons, elevator and rudder do not follow the stick.
- Flight law (7DB680): a plane does not climb, turn or bank as before; the landing approach (carrier or field) or the autopilot holding height and course swings or fails.
- Controls of a plane steered from elsewhere (7BB6E0, and the control surfaces in 7C6500): such planes fly with an old stick. In a normal single-player mission this path should hardly be used.
Judged by the rule checker, but also worth a look: on the water (seaplanes, ditching) the turn depends on pitch and roll; on the ground and in free flight the AI takes over or does not; the compass heading; the cockpit view.
