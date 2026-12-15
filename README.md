# Battlestations: Pacific as one 64-bit program

A 64-bit C++ port of Battlestations: Pacific with a Direct3D 11 renderer. The game's own code is translated to C++ by a tool at build time;
our hand-written C++ replaces it function by function until nothing translated is left (what is left: `docs/TRANSLATED.md`).

**No file of the game is in this repository**: no models, textures, sounds, terrains, films, mission data and no program file of the game.
They live in the folder `assets\`, which you copy from a PC that has them (see below). You need your own copy of the game.

## Quick start on a new PC: clone, copy `assets\`, run one script, play

Takes about two hours, mostly the first build.

1. **Install once**
   - **Build Tools for Visual Studio 2022** (free, visualstudio.microsoft.com, "Tools for Visual Studio"). Tick **"Desktop development with C++"**;
     the defaults on the right must include **MSVC v143 x64/x86** and a **Windows 11 SDK**. Keep the default install folder
     (`C:\Program Files (x86)\Microsoft Visual Studio\2022\BuildTools`); do not install Community instead, one build step still looks for exactly this
     folder (`docs/portability_todo.md`, item 1).
   - **Python 3.12** or newer (python.org), tick **"Add python.exe to PATH"**. The package `capstone` is installed by the setup script.
   - **Git for Windows** (git-scm.com).
   - An NTFS drive with at least **40 GB** free. The repository path must contain only plain ASCII letters (no accented characters), for example `C:\BSP\BSP_Source`.
2. **Clone.** The repository is local (there is no server). Carry it on an external drive, e.g. `E:`:
   ```
   git clone --bare <folder of the repository on the old PC> E:\BSP_Source.git      (on the old PC)
   git clone E:\BSP_Source.git C:\BSP\BSP_Source                                    (on the new PC)
   ```
3. **Copy `assets\`** (about 25 GB) from the old PC into the new clone, e.g. through the external drive. `robocopy` can resume an interrupted copy:
   ```
   robocopy <old repository>\assets E:\assets /E /R:1 /W:1 /MT:8
   robocopy E:\assets C:\BSP\BSP_Source\assets /E /R:1 /W:1 /MT:8
   ```
   Check that `assets\layout.tsv` and `assets\ref\bsp_hybrid.exe` exist. Saves and options: after step 4, copy `out\game\user` of the old PC to the same place.
4. **Run the setup script**
   ```
   cd C:\BSP\BSP_Source
   powershell -ExecutionPolicy Bypass -File tools\setup\setup.ps1
   ```
   It checks Python, capstone, Visual Studio, the Windows SDK, Git, free space and `assets\` (on a problem it prints **ERROR** in red and stops before
   changing anything), writes `local.json` for this PC, builds (`python -B build.py`, an hour or more the first time), places the game data into
   `out\game` (`tools\build\assets.py place`, hard links: no extra space), makes the program for the player in `out\game` (`tools\package.py`), sets the
   line `game=` of `out\game\boot.ini` and checks the result. `-CheckOnly`: only the checks. `-SkipBuild`: do not build, only set up `out\game` again.
5. **Play**: open `out\game\Battlestations Pacific x64.exe`. Settings (window, sound, anti-aliasing, ...) are in `out\game\boot.ini`, edit with Notepad.

**Updates**: on the old PC `git push E:\BSP_Source.git main`; on the new PC `git pull`, then run the setup script again. Only what changed is built;
`boot.ini` and the saves in `out\game\user` are kept.

## Build by hand
```
python -B build.py
```
Result: `out/bin`. A first build translates about 44,900 functions and compiles more than 500 files, which takes an hour or more; later builds only do what changed.
`python -B build.py --jobs 4` limits the compilers running at once; `--only PATH...` compiles these files only; `--translate` translates again.

| Command | What it does |
|---|---|
| `python -B tools/run.py test mission=IJN11 play=60` | plays 60 seconds of a mission without window; log in `out/run/test` |
| `python -B tools/gate.py` | five missions, 60 s and then 300 s each; ends with `GATE PASS` or `GATE FAIL` |
| `python -B tools/gate.py package=1 IJN11 play=60` | one mission with the packed program |
| `python -B tools/package.py` | the folder for the player: `out/package/BSP64`; saves and `boot.ini` already there are kept |
| `python -B tools/package.py --to FOLDER` | installs the package into FOLDER (the setup script uses `out\game`); `user\` and `boot.ini` there are kept |
| `python -B tools/build/assets.py check` | lists game files of `out\game` that are not the same files as `assets\` |

Needed: the program file of the game `bsp_hybrid.exe` (environment variable `BSP_GAME_EXE`, default `assets\ref\bsp_hybrid.exe`); it is only read,
the translation is made from it. To run or pack: `local.json` beside this file, not in git because folders differ from PC to PC. The setup script
writes it; by hand, start from `local.json.example`:
```json
{ "game": "<repository>\\out\\game",
  "shaders": "<repository>\\assets\\shaders",
  "saves": "folder with backups of the saves; the newest goes into the package (may be empty)",
  "jobs": 4 }
```
More keys, all optional: `guard` (folders that a test must not change), `locks` (folder of lock files shared with other projects), `owner_folders` and
`playing` (do not compile or test while somebody plays).

## Logs
| Where | What |
|---|---|
| `out\game\logs\guest64.log` | the game's log of the last run (`*.truoc`: the run before) |
| `out\game\logs\out.txt`, `engine.log` | console output and engine messages |
| `out\game\logs\start.txt` | what the launcher found wrong when `box=0` in `boot.ini` |
| `out\game\bin\bsp_r4lib.log` | the Direct3D 11 renderer |
| `out\run\<name>\` | test runs of `tools/run.py` and `tools/gate.py` |

When something goes wrong in the game, keep the whole `logs` folder (it only holds the last run and the one before), the mission name and what happened.

## Troubleshooting
| Message | Fix |
|---|---|
| setup: `Visual Studio 2022 Build Tools ... missing` or `... vcvars32.bat not found` | install the Build Tools as in step 1, default folder |
| setup: `Windows SDK (fxc.exe) missing` | Visual Studio Installer, Modify, tick a Windows 11 SDK |
| setup: `assets\ is missing N of M files` | copy `assets\` again (robocopy copies only what is missing) |
| setup: `the folder path has accented characters` | move the repository to a plain path, e.g. `C:\BSP\BSP_Source` |
| game: cannot find the game folder | run the setup script with `-SkipBuild`, or set `game=` in `out\game\boot.ini` to `<repository>\out\game` |
| game: cannot start the renderer (Direct3D 11) | update the graphics driver; details in `bin\bsp_r4lib.log` |
| game: cannot open `bin\boot.exe` | an antivirus may block it |
| build: `link ...` or `N files do not compile` | the messages above name the file; `python -B build.py` again builds only what is left |

## What is where
| Folder | Content |
|---|---|
| `src/game/script` `ai` `weapons` `physics` `camera` `ui` `effects` `animation` `render` `mission` `units` `world` `math` `core` | our C++ for the game, by subject |
| `src/game/shared` | lists, trees, strings, memory and calls of the game, used by all subjects |
| `src/game/features`, `src/game/<subject>/<name>/` | older modules, partly machine-made; they leave one by one |
| `src/game/replace` | how one of our functions takes the place of a translated one |
| `src/game/modules.json` | the list of all modules |
| `src/runtime` | the ground the translated code stands on: memory below 4 GB, threads, exceptions, start and end of the program |
| `src/platform` | windows, input, files, sound, films, Direct3D 11 renderer |
| `src/start` | the small program that the player opens, its `boot.ini` and help text |
| `tools/lifter` | the translator; `tools/build`, `tools/pull`: parts of the build; `tools/setup`: setup of a new PC |
| `config/replace.ini` | which of our functions run (`0` = the translated one); `config/game/bsp_ultra.ini`: game settings |
| `assets/` | game data sorted by kind (not in git, only `assets/layout.tsv`, the map of every file to its place in the game folder) |
| `docs` | `HOW_TO.md` change a rule, add a feature; `BEHAVIOUR_CHANGES.md`; `CHANGES.md`; `TRANSLATED.md`; `portability_todo.md`; `git_scan.md` |
| `out` | everything made: translated code `out/gen`, adapters `out/wrap`, objects, program, runs, package. Can be deleted, except `out/game`: the installed game (its data files are hard links of `assets/`, see `tools/build/assets.py`) |

## Bringing newer work of the two older trees in
```
python -B tools/pull/pull.py [guest64 commit] [BSP_Source commit]
```
It moves every file to its place (`tools/pull/layout.py`), corrects the includes, commits the result on the branch `one64_import` and merges that here.
Own changes stay; where both sides changed the same lines git asks. Only on the development PC (`tools/pull/sources.json` names its folders).
This ends when everybody works in this tree.
