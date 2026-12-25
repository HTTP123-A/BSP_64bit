# Battlestations: Pacific as one 64-bit program

A 64-bit C++ port of Battlestations: Pacific. It exists in two versions that share the same game code:

| Version | Picture | Status |
|---|---|---|
| **Linux** (`bsp_native`, started by `bsp.sh`) | Direct3D 11 renderer on DXVK over Vulkan, windows and input through SDL2 | the main version; Ubuntu 22.04 or newer. Play and build: [Linux](#linux) and [docs/INSTALL_LINUX.md](docs/INSTALL_LINUX.md) |
| **Windows** (`Battlestations Pacific x64.exe`) | Direct3D 11 renderer | Windows 10 or 11, 64-bit. Install and build: [Windows](#windows) and [docs/INSTALL_GUIDE.md](docs/INSTALL_GUIDE.md) |

The game's own code is translated to C++ by a tool at build time; our hand-written C++ replaces it function by function until nothing translated is left
(what is left: `docs/TRANSLATED.md`). What is new in each build: [CHANGELOG.md](CHANGELOG.md).

**No file of the game is in this repository**: no models, textures, sounds, terrains, films, mission data and no program file of the game.
You need your own copy of the game. On Windows the data live in the folder `assets\`, which you copy from a PC that has them; on Linux the
package reads your own game folder and never changes it.

## Linux

**To play** a built package (a folder with `bsp.sh`, `bin/`, `lib/`, `shader_cache/`, `game/`, `check/`, `MANIFEST.tsv`):

1. Needs Ubuntu 22.04 or newer (the package asks for glibc 2.35 or older symbols only; other distributions are not tried), a graphics card with a Vulkan driver,
   a screen (X11 or Wayland), and your own game folder (the one that has `scripts/`; the package holds no game data). Packages from apt:
   `sudo apt install python3 libsdl2-2.0-0 libvulkan1 mesa-vulkan-drivers libpulse0` (with an NVIDIA card use its driver instead of `mesa-vulkan-drivers`).
2. `./bsp.sh --selftest` lists what is missing (package files and hashes, glibc, SDL2, Vulkan loader and driver, Pulse or ALSA, the game's films). It ends with
   `BSP SELFTEST PASS` or `FAIL`; fix the `FAIL` lines first. The first plain start runs the same test once.
3. Tell the package where your game folder is: a file `~/.local/share/bsp/bsp.conf` with one line `game_dir=/path/to/the/game`, or start with
   `BSP_GAME_DIR=/path/to/the/game ./bsp.sh`.
4. `./bsp.sh` starts the game in full screen with sound and films. `./bsp.sh --monitor N` opens it on monitor N for this start (0 is the main one;
   the list of monitors is printed at every start); the line `monitor=N` in `boot.ini` does it for every start.

Where things are (`$XDG_DATA_HOME` is used when set; `BSP_RUN_DIR` and `BSP_SAVE_DIR` change the two folders):

| What | Where |
|---|---|
| settings of the launcher (window, sound, films, monitor, frame cap, VSync, anti-aliasing) | `~/.local/share/bsp/run/boot.ini` (made at the first start, comments inside) |
| profile and saves | `~/.local/share/bsp/save/` (the game's own `options.txt` is below `user_folders/`) |
| logs | `~/.local/share/bsp/run/`: `guest64.log`, `engine.log`, `out.txt`, `bsp_r4lib.log` (the renderer), `start.txt` (what went wrong at the start); the last five runs are kept as `*.previous1` to `*.previous4` |

When something goes wrong, send the whole `run` folder with the mission name and what happened. Details, problems and what each message means: [docs/INSTALL_LINUX.md](docs/INSTALL_LINUX.md).

**To build** the Linux package: it is made in steps by scripts, not by one command. The program `bsp_native` is built with g++ from this tree's sources
together with the translated code that the Windows build makes (`src/x64/clean/linux/boot/lane_build.sh`), DXVK 3.2.1 with our two patches is built
(`src/x64/renderer/linux/dxvk_bsp`), then `tools/linux_pkg/pack.py` makes the one-folder package and `tools/linux_pkg/bsppkg.py verify` checks it
(layout, hashes, glibc 2.35 limit, no game data). The needed folders and programs of the build machine are listed in `src/x64/clean/linux/boot/lane_preflight.sh`.
The release scripts `tools/release/release.py build L20.x --linux` drive all of it. The plan and its history: `docs/proposals/linux_native_plan.md` (partly old).

## Windows

### Requirements

The setup script installs these; its list is `tools/setup/tools.json` (keep this table in step with it).

| Tool | Version | Where to get it | Used for | Needed |
|---|---|---|---|---|
| Visual Studio 2022 (Build Tools, Community, Professional or Enterprise; any folder) | 17.x with the components **MSVC v143 - VS 2022 C++ x64/x86 build tools** and **Windows 11 SDK 10.0.26100** or newer | visualstudio.microsoft.com, "Tools for Visual Studio" (the setup script installs Build Tools when none is there, or adds the missing components to the one it finds) | `cl`, `link`, `ml64` for the program, the renderer and the launcher; `vcvars32.bat` for the 32-bit patch stubs (`tools/lifter/patches/image.py`). Found with vswhere or `tools/setup/found_tools.json` (`tools/build/toolchain.py`) | required |
| `fxc.exe` (shader compiler) | from the Windows 11 SDK above (`C:\Program Files (x86)\Windows Kits\10\bin\<version>\x64\fxc.exe`) | comes with the SDK | compiles the ocean shaders of the renderer at build time (`tools/build/player.py`) | required |
| `D3DCompiler_47.dll` | the copy in `C:\Windows\System32` | part of Windows 10/11 | the renderer compiles the game's shaders at run time (delay-loaded from System32 only) | already there |
| Python | 3.12 to 3.15 (newer ones not tried yet), 64-bit; PATH not required (the setup script records where it is) | python.org | `tools/build/product.py`, the translator `tools/lifter`, `tools/*.py` | required |
| pip package `capstone` | 5.x | `python -m pip install capstone` (the setup script does it) | disassembles the game's program for the translator. It is the only package outside the Python standard library that the tools import | required |
| Git for Windows | 2.x | git-scm.com | clone, update; the build writes the commit it was made from into `bin\build.txt` of the package | required |
| Disk | NTFS, **40 GB** free on the drive of the repository (`assets\` 25 GB, `out\` build files several GB) | | `assets\` and `out\game` must be on the same drive (hard links) | required |
| RAM | 16 GB recommended; with 8 GB set `"jobs": 2` in `local.json` | | compilers run in parallel (`jobs`, default 6) | |
| DirectX / VC++ redistributable | none | | the program is linked with the static C runtime; Direct3D 11, `D3DCompiler_47.dll` and XInput 1.4 are part of Windows 10/11. Only a current graphics driver is needed | not needed |
| Windows | 10 or 11, 64-bit, Direct3D 11 graphics card | | | required |
| Visual Studio Code or another editor, Notepad++ | any | | reading and changing the sources, `boot.ini` | optional |

The repository path must contain only plain ASCII letters (no accented characters), for example `C:\BSP\BSP_Source`.

### Install: three steps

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
   - Builder: it offers to build right away (`tools\setup\build_game.ps1`: writes `local.json`, `python -B tools/build/product.py` (an hour or more the
     first time), places the game data into `out\game` with hard links, packs, sets `game=` in `out\game\boot.ini`). Then open
     `out\game\Battlestations Pacific x64.exe`.
   - Player: unpack the package to a plain path and run `setup.cmd` (Player) with it: it finds the installed game (or asks) and writes
     `game=<installed game folder>` into the package's `boot.ini` (backup kept). Then open `Battlestations Pacific x64.exe`.

Settings (window, sound, anti-aliasing, ...) are in `boot.ini` next to the program, edit with Notepad.

**Updates**: `git pull`, then run `tools\setup\build_game.ps1` (or `setup.cmd`, Builder) again. Only what changed is built; `boot.ini` and the saves in `out\game\user` are kept.
### Build by hand
```
python -B tools/build/product.py            (all steps: translate, compile, link, then pack)
```
Result: the package `out/package/<label>/BSP64` (label `local_<git short hash>` unless `--label` is given). A first build translates about 44,900 functions and compiles
more than 500 files, which takes an hour or more; later builds only do what changed.
`--jobs N` limits the compilers running at once; `--install` also installs the package into `out/game` (`bspx install`: refuses while the game runs, keeps `boot.ini` and `user\`,
rolls back on an error); `--no-pack` stops before packing. `tools\setup\build_game.ps1` does the same and also places the game data and sets `game=` in `boot.ini`.

Needed: the program file of the game `bsp_hybrid.exe` (environment variable `BSP_GAME_EXE`, default `assets\ref\bsp_hybrid.exe`); it is only read, the translation is made from it.
To build or pack: `local.json` beside this file, not in git because folders differ from PC to PC. The setup script writes it; by hand, start from `local.json.example`:
```json
{ "game": "<repository>\\out\\game",
  "shaders": "<repository>\\assets\\shaders",
  "saves": "folder with backups of the saves; the newest goes into the package (may be empty)",
  "jobs": 4 }
```
More keys, all optional: `guard` (folders that a test must not change), `locks` (folder of lock files shared with other projects), `owner_folders` and
`playing` (do not compile or test while somebody plays).

| Command | What it does |
|---|---|
| `python -B tools/build/assets.py check` | lists game files of `out\game` that are not the same files as `assets\` |
| `tools\bspx\bspx.cmd <command>` | one front for build, setup, pack, install and the checks; see `tools/bspx/README.md` |
| (retired) `build.py`, `tools/run.py`, `tools/gate.py`, `tools/package.py` | belonged to the old `out/bin` layout; kept in `tools/_retired/` |

All commands run in PowerShell in the repository folder (`cd C:\BSP\BSP_Source`). Close the game first: installing a package replaces the program in `out\game`.

**What is made**: `out\player` (the build: translated code, objects, the freeze), `out\package\<label>\BSP64` (the package: `Battlestations Pacific x64.exe` with the launcher,
guest program and renderer inside, `boot.ini`, `bin\`, `user\`), `out\game` (the installed game: `boot.ini`, saves in `user\`, data hard-linked from `assets\`), `out\logs` (build logs).
Everything in `out\` except `out\game` can be deleted; the next build makes it again (a build from nothing takes an hour again). Keep `assets\` (not in git) and `local.json`.

**Verify a build**: `python -B tools/build/product.py` ends without an error message and names the package; `bin\build.txt` of the package holds the `git describe` of the build
(`-dirty` = built with uncommitted changes); `python -B tools\build\assets.py check` ends with `check: 0 problems`; short flights: the gate scripts in `tools/win4060` and `tools/lenovo`.

## Logs (Windows)
| Where | What |
|---|---|
| `<game folder>\logs\guest64.log` | the game's log of the last run (`*.previous`: the run before) |
| `<game folder>\logs\out.txt`, `engine.log` | console output and engine messages |
| `<game folder>\logs\start.txt` | what the launcher found wrong when `box=0` in `boot.ini` |
| `<game folder>\bin\bsp_r4lib.log` | the Direct3D 11 renderer |
| `out\logs\build_<time>.log` | the build (`build_game.ps1`) |

When something goes wrong in the game, keep the whole `logs` folder (it only holds the last run and the one before), the mission name and what happened.
On Linux the logs are in `~/.local/share/bsp/run/` (see above).

## Troubleshooting (Windows)
| Message | Fix |
|---|---|
| setup: `Visual Studio 2022 with the C++ x64/x86 tools ... missing` | run `tools\setup\setup.cmd` (Builder): it adds the missing components to the Visual Studio it finds, or installs Build Tools |
| setup: `Windows SDK (fxc.exe) missing` | Visual Studio Installer, Modify, tick a Windows 11 SDK |
| setup: `assets\ is missing N of M files` | copy `assets\` again (robocopy copies only what is missing) |
| setup: `the folder path has accented characters` | move the repository to a plain path, e.g. `C:\BSP\BSP_Source` |
| game: cannot find the game folder | run `tools\setup\build_game.ps1 -SkipBuild`, or set `game=` in `out\game\boot.ini` to `<repository>\out\game` |
| game: cannot start the renderer (Direct3D 11) | update the graphics driver; details in `bin\bsp_r4lib.log` |
| game: cannot open `bin\boot.exe` | an antivirus may block it |
| build: `link ...` or `N files do not compile` | the messages above name the file and the log; run the build again, it builds only what is left |

For Linux messages see [docs/INSTALL_LINUX.md](docs/INSTALL_LINUX.md).

## What is where
| Folder | Content |
|---|---|
| `src/game/script` `ai` `weapons` `physics` `camera` `ui` `effects` `animation` `render` `mission` `units` `world` `math` `core` | our C++ for the game, by subject |
| `src/game/features`, other `src/game/<name>/` | older modules, partly machine-made; they leave one by one |
| `src/game/vendor_map.tsv`, `src/game/exe` | the player's source list (each file of `src/game` and its place in the staged source, `tools/build/stage_bsp_src.py`) and the data of the name tools |
| `src/runtime` | only `x32lift.h` (read by `tools/build/core_c.py`); the live runtime is `src/x64/runtime` |
| `src/x64` | the program of today: `boot` (launcher), `renderer`, `d3d9`, `imports` (windows, input, files, sound, films), `clean` (our own code and the Linux part `clean/linux`) |
| `src/entry_x64` | shared headers of the BSP.exe link (`common/`), staged through `src/game/vendor_map.tsv` |
| `src/_retired` | old trees that no build uses |
| `tools/lifter` | the translator; `tools/build`: the build; `tools/setup`: setup of a new PC; `tools/linux_pkg`: packing and checking the Linux package; `tools/release`: release scripts |
| `config/replace.ini`, `config/game/replace.ini` | which of our functions run (`0` = the translated one); `config/game/bsp_ultra.ini`: game settings |
| `assets/` | game data sorted by kind (not in git, only `assets/layout.tsv`, the map of every file to its place in the game folder) |
| `docs` | `HOW_TO.md` change a rule, add a feature; `INSTALL_GUIDE.md` and `INSTALL_LINUX.md`; `BEHAVIOUR_CHANGES.md`; `CHANGES.md`; `TRANSLATED.md`; `arch/` (one page per subsystem) |
| `out` | everything made (see Build by hand). Can be deleted, except `out/game`: the installed game |
