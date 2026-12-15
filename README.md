# Battlestations: Pacific as one 64-bit program

A 64-bit C++ port of Battlestations: Pacific with a Direct3D 11 renderer. The game's own code is translated to C++ by a tool at build time;
our hand-written C++ replaces it function by function until nothing translated is left (what is left: `docs/TRANSLATED.md`).

**No file of the game is in this repository**: no models, textures, sounds, terrains, films, mission data and no program file of the game.
They live in the folder `assets\`, which you copy from a PC that has them (see below). You need your own copy of the game.

## Requirements

The setup script installs these; its list is `tools/setup/tools.json` (keep this table in step with it).

| Tool | Version | Where to get it | Used for | Needed |
|---|---|---|---|---|
| Visual Studio 2022 (Build Tools, Community, Professional or Enterprise; any folder) | 17.x with the components **MSVC v143 - VS 2022 C++ x64/x86 build tools** (the main PC has 14.44) and **Windows 11 SDK 10.0.26100** or newer | visualstudio.microsoft.com, "Tools for Visual Studio" (the setup script installs Build Tools when none is there, or adds the missing components to the one it finds) | `cl`, `link`, `ml64` for the program, the renderer and the launcher; `vcvars32.bat` for the 32-bit patch stubs (`tools/lifter/patches/image.py`). Found with vswhere or `tools/setup/found_tools.json` (`tools/build/toolchain.py`) | required |
| `fxc.exe` (shader compiler) | from the Windows 11 SDK above (`C:\Program Files (x86)\Windows Kits\10\bin\<version>\x64\fxc.exe`) | comes with the SDK | compiles the ocean shaders of the renderer at build time (`build.py`, `renderer()`) | required |
| `D3DCompiler_47.dll` | the copy in `C:\Windows\System32` | part of Windows 10/11 | the renderer compiles the game's shaders at run time (delay-loaded from System32 only) | already there |
| Python | 3.12 to 3.15 (3.12.10 on the main PC, newer ones not built with yet), 64-bit; PATH not required (the setup script records where it is) | python.org | `build.py`, the translator `tools/lifter`, `tools/*.py` | required |
| pip package `capstone` | 5.x (5.0.7 on the main PC) | `python -m pip install capstone` (the setup script does it) | disassembles the game's program for the translator. It is the only package outside the Python standard library that the tools import | required |
| Git for Windows | 2.x | git-scm.com | clone, update; `build.py` writes the commit of a build into `out/stamps/built` | required |
| Disk | NTFS, **40 GB** free on the drive of the repository (`assets\` 25 GB, `out\` build files several GB) | | `assets\` and `out\game` must be on the same drive (hard links) | required |
| RAM | 16 GB recommended; with 8 GB set `"jobs": 2` in `local.json` | | compilers run in parallel (`jobs`, default 6) | |
| DirectX / VC++ redistributable | none | | the program is linked with the static C runtime; Direct3D 11, `D3DCompiler_47.dll` and XInput 1.4 are part of Windows 10/11. Only a current graphics driver is needed | not needed |
| Windows | 10 or 11, 64-bit, Direct3D 11 graphics card | | | required |
| Visual Studio Code or another editor, Notepad++ | any | | reading and changing the sources, `boot.ini` | optional |

The repository path must contain only plain ASCII letters (no accented characters), for example `C:\BSP\BSP_Source`.

## Install: three steps

Details, screenshots and problems: [docs/INSTALL_GUIDE.md](docs/INSTALL_GUIDE.md).

1. **Get the game data.** You need your own copy of the game; no game file is in this repository.
   - To **play** a built package: the installed game folder (the one with `movies`, `sound`, `models`).
   - To **build**: clone this repository to a plain path (e.g. `git clone <url> C:\BSP\BSP_Source`) and copy the folder `assets\`
     (about 25 GB) from a PC that has it, e.g. `robocopy <old repository>\assets C:\BSP\BSP_Source\assets /E /R:1 /W:1 /MT:8`
     (robocopy resumes an interrupted copy). Saves and options: later copy `out\game\user` of the old PC to the same place.
2. **Double-click `tools\setup\setup.cmd`** and choose **Player** or **Builder**. It checks the PC (PASS/WARN/FAIL table), says per tool
   `already present, skip` or `missing, will install`, shows the download size and time, asks, installs only what is missing
   (Visual Studio 2022 Build Tools with the needed components, Python 3.12 + capstone, Git; for Player nothing is needed), checks again
   and writes a log to `%LOCALAPPDATA%\BSP64`. The list of tools is [tools/setup/tools.json](tools/setup/tools.json); options in
   [tools/setup/README.md](tools/setup/README.md). `-DryRun` / `-CheckOnly` show the plan without changing anything.
3. **Next step**, printed by the script:
   - Builder: it offers to build right away (`tools\setup\build_game.ps1`: writes `local.json`, `python -B build.py` (an hour or more the
     first time), places the game data into `out\game` with hard links, packs, sets `game=` in `out\game\boot.ini`). Then open
     `out\game\Battlestations Pacific x64.exe`.
   - Player: unpack the package to a plain path and run `setup.cmd` (Player) with it: it finds the installed game (or asks) and writes
     `game=<installed game folder>` into the package's `boot.ini` (backup kept). Then open `Battlestations Pacific x64.exe`.

Settings (window, sound, anti-aliasing, ...) are in `boot.ini` next to the program, edit with Notepad.

**Updates**: `git pull`, then run `tools\setup\build_game.ps1` (or `setup.cmd`, Builder) again. Only what changed is built; `boot.ini` and the saves in `out\game\user` are kept.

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

## Rebuild

All commands run in PowerShell in the repository folder (`cd C:\BSP\BSP_Source`). Close the game first: `package.py --to` replaces
`out\game\bin`, and `assets.py place` skips its work while the game runs.

**What `build.py` makes** (each step only when its inputs changed): `out\bsp_guest.exe` (the game's program with our patches, `out\image`),
`out\gen` (translated code), `out\wrap` (entry tables), `out\obj` (objects, with `.dep` files listing the headers each one read),
`out\bin\bsp64.exe` (+ `.pdb`), `out\bin\renderer\bsp_r4.dll`, `out\bin\bink64.dll`, `out\shaders` (compiled ocean shaders), `out\stamps` (what was built
from what; `out\stamps\built` = the commit). At the end it runs `tools\build\assets.py place`.

1. **Full rebuild from scratch** (an hour or more):
   ```
   Remove-Item -Recurse -Force out\obj, out\gen, out\wrap, out\image, out\shaders, out\stamps, out\bin
   Remove-Item -Force out\env64.json, out\bsp_guest.exe, out\bsp_guest.json -ErrorAction SilentlyContinue
   python -B build.py --translate
   ```
   `out\env64.json` caches the Visual Studio environment: delete it after installing or updating Visual Studio or the SDK.
2. **Fast rebuild after changing one C++ file**: just
   ```
   python -B build.py
   ```
   It compiles only the files whose source or included headers are newer than their object, then links what uses them.
   To only see whether one file compiles (no link): `python -B build.py --only src/game/weapons/shots/impact.cpp` (path as in the tree, forward
   slashes; several paths allowed); then `python -B build.py` to link.
3. **Only one part**
   - **Program (`boot.exe` in the package = `out\bin\bsp64.exe`)** and **renderer (`out\bin\renderer\bsp_r4.dll`)**: `python -B build.py`. There is
     no separate target; each is linked only when one of its objects changed, so a change in `src\platform\render` relinks only the renderer.
     To force the renderer and the film decoder: delete `out\obj\dll__*` and run `python -B build.py`.
   - **Launcher (`Battlestations Pacific x64.exe` = `src\start\start.cpp`)**: it is not built by `build.py`; `python -B tools\package.py` compiles it
     every time into `out\bin\start.exe`.
   - **Translated game code again**: `python -B build.py --translate`.
4. **Repack and install into `out\game`**
   ```
   python -B tools\package.py --to out\game
   ```
   Builds the launcher, makes `out\package\BSP64` and copies it into `out\game`: its `bin\` is replaced, `boot.ini` and `user\` there are kept.
   `powershell -ExecutionPolicy Bypass -File tools\setup\build_game.ps1 -SkipBuild` does the same plus `assets.py place` and the `game=` line of `boot.ini`.
5. **Cleaning: what is safe to delete**
   | Safe (made again by the next build) | Keep |
   |---|---|
   | `out\obj` (objects and their `.dep`), `out\gen`, `out\wrap`, `out\image`, `out\shaders`, `out\stamps`, `out\bin`, `out\env64.json`, `out\bsp_guest.exe`, `out\bsp_guest.json` | `out\game` (the installed game: `boot.ini`, saves in `user\`, data hard-linked from `assets\`) |
   | `out\package` (made again by `package.py`), `out\run` (test runs), `out\locks`, `*.log` in `out\` | `assets\` (the game data, not in git) |
   | `__pycache__` folders | `local.json` |
   Deleting `out\obj` or `out\gen` means the next build takes an hour again; deleting `out\stamps` alone makes it redo the translation.
6. **Verify a build**
   - `python -B build.py` ends with `ready: out/bin`; `type out\stamps\built` shows the commit it was built from (empty when there were uncommitted
     changes).
   - `python -B tools\build\assets.py check` ends with `check: 0 problems` (the game data in `out\game` are the files of `assets\`).
   - `python -B tools\gate.py` (five missions, 60 s then 300 s) ends with `GATE PASS`; its first line `program <hash>` is the start of the
     SHA-256 of `out\bin\bsp64.exe` (`package=1`: of the packed `boot.exe`). A quick single test: `python -B tools\run.py test mission=IJN11 play=60`.
   - Hashes by hand: `Get-FileHash out\bin\bsp64.exe, out\bin\renderer\bsp_r4.dll, out\game\bin\boot.exe`. In a package, `bin\build.txt` holds the
     `git describe` of the build (`-dirty` = built with uncommitted changes).

## Logs
| Where | What |
|---|---|
| `out\game\logs\guest64.log` | the game's log of the last run (`*.previous`: the run before) |
| `out\game\logs\out.txt`, `engine.log` | console output and engine messages |
| `out\game\logs\start.txt` | what the launcher found wrong when `box=0` in `boot.ini` |
| `out\game\bin\bsp_r4lib.log` | the Direct3D 11 renderer |
| `out\run\<name>\` | test runs of `tools/run.py` and `tools/gate.py` |

When something goes wrong in the game, keep the whole `logs` folder (it only holds the last run and the one before), the mission name and what happened.

## Troubleshooting
| Message | Fix |
|---|---|
| setup: `Visual Studio 2022 with the C++ x64/x86 tools ... missing` | run `tools\setup\setup.cmd` (Builder): it adds the missing components to the Visual Studio it finds, or installs Build Tools |
| setup: `Windows SDK (fxc.exe) missing` | Visual Studio Installer, Modify, tick a Windows 11 SDK |
| setup: `assets\ is missing N of M files` | copy `assets\` again (robocopy copies only what is missing) |
| setup: `the folder path has accented characters` | move the repository to a plain path, e.g. `C:\BSP\BSP_Source` |
| game: cannot find the game folder | run `tools\setup\build_game.ps1 -SkipBuild`, or set `game=` in `out\game\boot.ini` to `<repository>\out\game` |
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
| `tools/lifter` | the translator; `tools/build`, `tools/pull`: parts of the build; `tools/setup`: setup of a new PC (`setup.cmd`, `tools.json`) |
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
