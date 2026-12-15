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
