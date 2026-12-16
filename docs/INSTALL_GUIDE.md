# Battlestations: Pacific x64: installation guide

This guide is for players and for people who want to build the game program themselves. No programming knowledge is needed.
Pictures are in [`img/install/`](img/install/) (Vietnamese labels: `img/install/vi/`). Real screenshots are marked "real screenshot";
installer windows are drawn mock-ups marked "ILLUSTRATION".

Items marked **(to confirm)** were not yet checked when this guide was written. They are also listed at the end.

**Contents**
1. [What you need](#1-what-you-need)
2. [Step 1: double-click setup.cmd](#2-step-1-double-click-setupcmd)
3. [Way A: player (built package)](#3-way-a-player-built-package)
4. [Way B: build from source](#4-way-b-build-from-source)
5. [Port data (not on GitHub)](#5-port-data-not-on-github)
6. [Manual setup (fallback)](#6-manual-setup-fallback)
7. [Settings you may change](#7-settings-you-may-change)
8. [Mods and models](#8-mods-and-models)
9. [Troubleshooting](#9-troubleshooting)
10. [Uninstall](#10-uninstall)
11. [Still to confirm](#11-still-to-confirm)

![Two ways to install](img/install/01_two_ways.png)

## 1. What you need

**We do not ship any file of the game**: no models, textures, sounds, terrains, films, mission data and no program file of the game.
You need your own, legally owned copy of Battlestations: Pacific.

The tools come from `tools\setup\tools.json`, the one list that `setup.cmd` reads. Sizes and times are its rough estimates
(typical broadband line and SSD).

| # | What | Version | Download / on disk | Time | Player | Builder | Where it comes from |
|---|---|---|---|---|---|---|---|
| 1 | Windows | 10 or 11, 64-bit | | | needed | needed | |
| 2 | Graphics card with Direct3D 11 + a current driver | | | | needed | needed | the card maker (NVIDIA, AMD, Intel) |
| 3 | Game data of your own copy of Battlestations: Pacific | | about 25 GB | | needed (the installed game folder) | needed (in `assets\`, together with the port data, [chapter 5](#5-port-data-not-on-github)) | your own purchase |
| 4 | The x64 package (folder `BSP64`) | the build you get | about 0.26 GB | | needed | made by the build | project release **(to confirm: where it is published)** |
| 5 | Microsoft Visual C++ 2015-2022 Redistributable (x64) | 14.30 or newer | 25 MB | 2 min | optional, not needed by this build | - | Microsoft (winget `Microsoft.VCRedist.2015+.x64`) |
| 6 | Visual Studio 2022, any edition (Build Tools, Community, Professional, ...) with the C++ build tools v143 (x64/x86) + Windows 11 SDK 10.0.26100 or newer (brings `fxc.exe`) | 17.x (tested MSVC 14.44.35207) | 2,500 MB / 4,500 MB on the install drive + about 3.5 GB that always stays on C: | 30 min | - | needed | visualstudio.microsoft.com (winget `Microsoft.VisualStudio.2022.BuildTools`); an installed Visual Studio 2022 only gets the missing components |
| 7 | Python, 64-bit (PATH not needed: setup also finds it through the py launcher, the registry or a folder search) | 3.12 to 3.15 (tested 3.12.10) | 26 MB / 110 MB | 3 min | - | needed | python.org (winget `Python.Python.3.12`) |
| 8 | Python package `capstone` (`tools\setup\requirements.txt`) | 5.x (tested 5.0.7) | 3 MB | 1 min | - | needed | pypi.org, installed with pip |
| 9 | Git for Windows | 2.30 or newer | 70 MB / 350 MB | 3 min | - | needed | git-scm.com (winget `Git.Git`) |
| 10 | Free disk space | | Player 1 GB. Builder 40 GB on the repository drive (NTFS; `assets\` and `out\game` on the same drive), plus for missing tools: about 8 GB on C: with the default folders, or about 3.5 GB on C: + the rest on the drive chosen with `-InstallRoot`. Setup warns (WARN) when less than 20 % would be left to spare | | needed | needed | |
| 11 | RAM | | 16 GB recommended (8 GB: set `"jobs": 2` in `local.json`) | | | recommended | |

**Total: 11 items. A player installs nothing** (items 1-4: Windows, a driver, the game data and the package; the VC++ runtime, item 5,
is only checked and reported). A builder installs 4 tools (items 6-9, about 2.6 GB download and 40 minutes).

Not needed by anybody:
- **DirectX redistributable**: Direct3D 11, `D3DCompiler_47.dll` and XInput 1.4 are part of Windows 10/11. The program, the renderer, the film
  decoder and the launcher are linked with the static C runtime, so the VC++ runtime is not needed either.
- **Bink**: the game's films are played by `bink64.dll`, our own small decoder built from FFmpeg 8.1 source code (LGPL 2.1). It is not the
  commercial Bink library. It ships inside the package in `bin\imports\films\bink64\` together with its licence (`COPYING.LGPLv2.1`), its
  source (`source.zip`) and a `README.txt`; in the source tree it is `src\platform\films\bink64\` and the build makes it. Anyone may replace the
  DLL by an own build with the same functions. Keep that folder complete when you pass the package on.

## 2. Step 1: double-click setup.cmd

![setup.cmd](img/install/02_setup_cmd.png)

1. Open the folder `<source folder>\tools\setup` and double-click **`setup.cmd`**. (The player package does not contain `setup.cmd`; it is in
   the source download. Without it a player follows [6.1](#61-player).)
2. Press a number key:

| Key | Mode | What it does |
|---|---|---|
| 1 | Player | checks the PC for **playing** a built package: Windows 64-bit, graphics card, driver and Direct3D 11, RAM, disk, the game folder. Installs nothing. Finds your game folder and writes the line `game=` into the package's `boot.ini` ([3.3](#33-player-mode-sets-the-game-folder)) |
| 2 | Builder | installs what is missing to **build** from source (Visual Studio Build Tools, Python, capstone, Git), then offers to build (`tools\setup\build_game.ps1`) |
| 3 | Check only | the Builder checks, changes nothing |
| 4 | Dry run | shows what the Builder would download and install, with sizes and time, changes nothing |

Before installing anything it shows the total download size and time and asks. Installers that need administrator rights ask through
Windows (UAC). Tools already present are skipped; it never uninstalls or downgrades anything and never changes antivirus or other system settings.
At the end it prints a table PASS / WARN / FAIL / INFO and "Finished (code 0)"; the log is in `%LOCALAPPDATA%\BSP64\setup_<time>.log`.

From a PowerShell window the same script takes options, for example:
```
powershell -ExecutionPolicy Bypass -File tools\setup\setup.ps1 -Mode Player -Target C:\Games\BSP64 -GameDir "<game folder>"
powershell -ExecutionPolicy Bypass -File tools\setup\setup.ps1 -Mode Builder -DryRun
```
`-CheckOnly` report only; `-DryRun` print the plan; `-Yes` no questions (this also accepts the licence agreements of the tools for you);
`-IncludeOptional` also install optional tools; `-NoBuild` stop after the tools; `-GameDir PATH` the installed game folder (Player);
`-InstallRoot PATH` where missing tools go, e.g. `D:\Tools` (`default` = their own folders). More in `tools\setup\README.md`.

While it runs it shows each check as `[n/N] checking ...` with its result at once, and a percentage or the elapsed time for slow steps.
Each tool prints where it was found (PATH, py launcher, registry, folder search); a tool found outside PATH is used by its full path and
recorded in `tools\setup\found_tools.json` (the build reads that file; PATH is never changed). Before installing, the Builder shows the free
space of every drive and what each would need, suggests a drive and asks.

### 2.1 The same checks from the command line: `bspx` (fresh machine)

`tools\bspx` is the one command that wraps the install, build and check scripts (`bspx list` shows all of them). It needs only Python 3
(the `py` launcher) and nothing else, so it also works on a PC that has just cloned the repository:

```
py -3 -B tools\bspx\bspx.py setup --check     rem the Builder check of setup.cmd (option 3): reports PASS / WARN / FAIL, changes nothing
py -3 -B tools\bspx\bspx.py doctor            rem paths, local.json, tools, the game guard: read only
py -3 -B tools\bspx\bspx.py setup             rem installs what is missing, then builds (same as setup.cmd option 2; asks first)
```
(`tools\bspx\bspx.cmd <command>` is the same thing; `py -3 -B tools\bspx\make.py` makes the single file `dist\bspx.pyz` that `bspx.cmd` prefers.)
Exit code 0 = all fine, 1 = some FAIL line. On a fresh clone the `assets:` lines FAIL until you copy the port data ([section 5](#5-port-data-not-on-github)); that is expected (checked on a clean git worktree: tools PASS, 5 assets FAIL, nothing changed). `setup --check` never installs, never writes to the game folder and never starts the game. Its log is in `logs\bspx\` and the setup log in
`%LOCALAPPDATA%\BSP64\`. On a fresh clone there is no `local.json` yet: `doctor` says so and still checks the rest. It is optional; to make
one copy `local.json.example` and fill in only the keys you need (no machine addresses or user names are kept in git: other PCs for tests come
from `local.json` or the environment).

Installing a built package into your game folder uses the same tool: `bspx install <package folder> <build name> "<note>"`. It refuses while the game
runs (or when it cannot tell), moves replaced files into a backup folder instead of deleting them, keeps your saves and `boot.ini`
untouched and rolls everything back on an error. [3.6](#36-update-to-a-newer-build-keeping-your-saves) describes it for players.

## 3. Way A: player (built package)

### 3.1 What is in the package

![Package layout](img/install/03_package_tree.png)

| Item | What it is |
|---|---|
| `Battlestations Pacific x64.exe` | the launcher: the only file you open |
| `boot.ini` | your settings (open with Notepad) |
| `README.txt` | short help |
| `bin\boot.exe` | the 64-bit game program |
| `bin\bsp_guest.exe` | the game's program image that `boot.exe` loads (only read) |
| `bin\renderer\bsp_r4.dll`, `bin\renderer\analysis\` | the Direct3D 11 renderer and its shader data |
| `bin\clean\replace.ini` | switches: which of our C++ functions run (see [7.2](#72-binreplaceini-switches)) |
| `bin\imports\films\bink64\` | film decoder `bink64.dll` with licence and source |
| `bin\build.txt` | name of the build |
| `user\` | your saves and options, and `xlive_stub.ini` (offline sign-in; `name=` is the name shown in the game, empty = your Windows user name) |
| `logs\` | made at the first start: logs of the last run and the run before |

### 3.2 Put the folders in place

![Where the folders go](img/install/04_where_folders_go.png)

1. Unpack the `BSP64` folder to a place where files can be written, for example `C:\Games\BSP64`.
   - **Not** inside `C:\Program Files` or `C:\Program Files (x86)`: the launcher writes into its own folder and stops with
     "Cannot write the file ... not into Program Files".
   - The path must have plain letters only (no accents, no Vietnamese or other non-English characters).
2. Your game data stay where they are (`<game folder>`). The x64 version only **reads** them and never writes there.
   `<game folder>` is the folder that has the sub-folders `movies`, `sound`, `models`, `terrain`, `scripts`, `universe`, ...

`setup.cmd` (Player) accepts an installed Steam or retail folder as `<game folder>` when it has `movies`, `sound`, `models`, `interface`,
`universe` and `scripts`. **(to confirm)** that a full game runs on an unchanged retail / Steam installation: the builds are tested with the
project's own data set.

### 3.3 Player mode sets the game folder

![Player mode](img/install/02b_player_mode.png)

The package's `boot.ini` comes with an empty line `game=`. Let `setup.cmd` fill it in:

1. Double-click `setup.cmd` and press **1** (Player).
2. It looks for your game in the usual Steam and retail folders (every Steam library included). If it finds none it asks
   "Folder of the installed game (the one with movies, sound, models); Enter to skip": type the folder and press Enter.
3. It asks "Folder of the unpacked BSP64 package (with boot.ini)": type e.g. `C:\Games\BSP64` and press Enter.
4. It shows `boot.ini game= now:` and `boot.ini game= after:`, then asks "Write game=... into ...\boot.ini? [y/N]": press **y** and Enter.
   It keeps the old file as `boot.ini.bak_<time>` and changes only that line. It never writes into the game folder.

Without `setup.cmd`: set the line by hand ([6.1](#61-player)).

How the launcher finds the game data: it reads only the line `game=`. It checks that the folder exists and that it has the sub-folders `movies`
and `sound`; otherwise it shows "Game folder not found: (empty)" (or the path it read) and tells you to set the line `game=`. This path too must
have plain letters only.

### 3.4 First start

1. Double-click **`Battlestations Pacific x64.exe`**.
2. At every start the launcher:
   - checks that the package is complete (`bin\boot.exe`, `bin\bsp_guest.exe`, the renderer, `bink64.dll`, the shader data);
   - writes your desktop resolution and full screen into `user\user_folders\csidl_5\Battlestations-Pacific\options.txt`
     (the game always starts at the desktop size);
   - moves the logs of the last run to `*.previous`;
   - starts `bin\boot.exe` without a console window and waits.
3. Only one copy can run at a time ("The game is already running").

![First start](img/install/06_first_start.png)

The small line of numbers at the top right is the overlay: build name, frames per second, time per frame, CPU and GPU load.
**Scroll Lock** hides or shows it; `overlay=0` in `boot.ini` turns it off.

![Main menu](img/install/07_main_menu.png)

![In battle](img/install/08_in_battle_overlay.png)

**Quit**: Quit in the main menu, or Esc in a mission and then Exit program, or Alt+F4. If the game has not closed after 10 seconds: open
Task Manager, end `boot.exe`, and report it ([section 9](#9-troubleshooting)).

![Pause menu](img/install/09_pause_exit.png)

The game does not connect to the Internet.

### 3.5 Where saves, settings and logs go

![Saves and logs](img/install/10_saves_logs.png)

| What | Where (inside the package folder) |
|---|---|
| Launcher settings | `boot.ini` |
| Saves | `user\user_folders\csidl_5\Battlestations-Pacific\save\` |
| Game options (picture, sound, keys) | `user\user_folders\csidl_5\Battlestations-Pacific\options.txt` |
| Logs of the last run | `logs\guest64.log`, `logs\engine.log`, `logs\out.txt` (the run before: `*.previous`) |
| Renderer log | `bin\bsp_r4lib.log` |

The x64 version has its own saves. Playing it does not change the saves of the original game, and the other way round.

### 3.6 Update to a newer build (keeping your saves)

![Update](img/install/11_update.png)

1. Close the game.
2. Backup: copy the whole folder, e.g. `C:\Games\BSP64` to `C:\Games\BSP64_old`.
3. Delete the old `bin\` folder, then copy from the new package: `Battlestations Pacific x64.exe`, `README.txt` and `bin\`.
4. **Do not copy** the new package's `boot.ini` and `user\`: yours stay (they hold your settings and saves).
5. Start the game. `bin\build.txt` shows the build name.

Changes you made in `bin\clean\replace.ini` are replaced by the new build's file: note them before and make them again.
If the new build adds lines to `boot.ini`, compare it with the new package's `boot.ini` by eye and copy the new lines over.

### 3.7 Roll back

Close the game, delete `bin\` and the launcher, and copy `bin\` and `Battlestations Pacific x64.exe` back from your backup
(`C:\Games\BSP64_old`). If saves were damaged, copy `user\` back from the backup as well.

To go back to the original 32-bit game: just start it from its own folder as before. The x64 version changed nothing there.

## 4. Way B: build from source

Takes about two hours, mostly the first build. Needs the tools of [section 1](#1-what-you-need) (items 6-10); `setup.cmd` in Builder mode installs them
(see [section 2](#2-step-1-double-click-setupcmd)), or install them by hand ([section 6](#6-manual-setup-fallback)).

![Source folder](img/install/14_source_tree.png)

1. **Clone** the repository to a path with plain letters, e.g. `C:\BSP\BSP_Source`:
   ```
   git clone <repository URL> C:\BSP\BSP_Source
   ```
2. **`assets\`** (about 25 GB, not in git except `assets\layout.tsv`). It holds two kinds of files:
   - **game data** (models, textures, sounds, terrains, ...): from your own copy of the game;
   - **port data**: `assets\shaders\` and `assets\ref\bsp_hybrid.exe`, which are not in a game install and not in git. They come in the
     separate folder `BSP_port_data` ([chapter 5](#5-port-data-not-on-github)).

   The documented way is to copy `assets\` from a PC that has it (robocopy copies only what is missing and can resume), e.g.:
   ```
   robocopy <old PC>\assets E:\assets /E /R:1 /W:1 /MT:8
   robocopy E:\assets C:\BSP\BSP_Source\assets /E /R:1 /W:1 /MT:8
   ```
   `python -B tools\build\assets.py scan <game folder>` sorts the files of a game folder into `assets\` (by hard links, so the game folder must
   be on the same drive), but it does **not** create `assets\shaders\` or `assets\ref\`: those always come from the port data.
   **(to confirm)** whether a plain game install gives every game file of `layout.tsv` (it lists files of the 32-bit mod as well).
3. **Tools and build**: double-click `tools\setup\setup.cmd` and press **2** (Builder). It installs what is missing and then offers to build
   with `tools\setup\build_game.ps1`. To run that step yourself (e.g. after installing the tools by hand), in PowerShell:
   ```
   cd C:\BSP\BSP_Source
   powershell -ExecutionPolicy Bypass -File tools\setup\build_game.ps1
   ```
   `build_game.ps1` checks Python, capstone, Visual Studio, the Windows SDK, Git, free space and `assets\` (on a problem it prints **ERROR** in red and stops
   before changing anything), writes `local.json` for this PC, builds the player package (`python -B tools\build\product.py` = `player.py` +
   `pack_player.py`, the same build as the released packages; an hour or more the first time), places the game data into `out\game`
   (`tools\build\assets.py place`, hard links: no extra space), installs the program into `out\game` (`bspx install`: refuses while the game runs,
   backup in `out\_install_backup`, nothing deleted), sets the line `game=` of `out\game\boot.ini` and checks the result. Running it again on an
   existing `out\game` is safe.
   - `-CheckOnly`: only the checks, changes nothing.
   - `-SkipBuild`: do not build, install the last built package again.
   - `-Jobs N`: so many compilers at once (at most 8).
4. **Play**: open `out\game\Battlestations Pacific x64.exe`. Settings are in `out\game\boot.ini`; saves in `out\game\user\`.

![Build commands](img/install/15_build_commands.png)

**Updates**: `git pull`, then run `tools\setup\build_game.ps1` again. Only what changed is built; `boot.ini` and the saves in `out\game\user` are kept.

**By hand** (all in the repository folder; close the game first):

| Command | What it does |
|---|---|
| `python -B tools\build\product.py` | builds (`player.py`) and packs (`pack_player.py`): `out\package\local_<commit>\BSP64` |
| `python -B tools\build\product.py --jobs 4` | fewer compilers at once (less memory) |
| `python -B tools\build\product.py --install` | also installs the package into the game folder (`bspx install`; `boot.ini` and `user\` are kept) |
| `python -B tools\bspx\bspx.py install FOLDER NAME "NOTE"` | installs a package folder (`...\BSP64`) into the game folder |
| `python -B tools\build\assets.py check` | ends with `check: 0 problems` when `out\game` has the files of `assets\` |
| `type out\game\bin\build.txt` | the build that is installed (`local_<commit>` for a build of this PC) |

The same commands also exist as one tool, `tools\bspx\bspx.cmd` (`bspx build`, `bspx pack`, `bspx assets check`); see
`tools\bspx\README.md`. Its `install` command is for the project's own machines; a player does not need it.

Safe to delete (made again by the next build): `out\obj`, `out\gen`, `out\wrap`, `out\image`, `out\shaders`, `out\stamps`, `out\bin`,
`out\package`, `out\run`. **Keep** `out\game` (the installed game, your saves), `assets\` and `local.json`. Deleting `out\obj` or `out\gen`
makes the next build take an hour again.

## 5. Port data (not on GitHub)

`assets\shaders\` (1,628 translated `.hlsl` shaders, 814 `.pso`/`.vso` shader files of the game, `shfx_report.csv`, picture-option overlays
and a cache of compiled `.cso` files) and `assets\ref\bsp_hybrid.exe` (the patched game program the build translates) are **private data of the
port**. They are not in a game install and not in git. **Keep them for yourself: do not upload or publish them.**

They come as a separate folder `BSP_port_data` (for example on a USB drive):

![Port data folder](img/install/20_port_data.png)

1. Copy the whole folder `BSP_port_data` to the new PC (or plug in the drive). Its `HUONG_DAN.txt` repeats these steps.
2. Double-click **`copy_vao_repo.cmd`**. It asks for the source folder ("Thu muc ma nguon"): type it, e.g. `C:\BSP\BSP_Source`, and press Enter.
   It checks that the folder has `tools\setup\setup.cmd`, then copies with robocopy **only the files that are missing** into
   `<source folder>\assets\`; files already there are not overwritten.

   ![copy_vao_repo.cmd](img/install/21_copy_script.png)

3. Run `tools\setup\setup.cmd` again (Builder, or 3 Check only). The line "Game data (assets\)" must be PASS.

By hand: copy `BSP_port_data\assets\shaders\` to `<source folder>\assets\shaders\` and `BSP_port_data\assets\ref\` to
`<source folder>\assets\ref\`. The `.cso` shader cache is optional: if it is missing the renderer compiles each shader the first time it is
used (the first battles may stutter a little); setup reports it as INFO.

## 6. Manual setup (fallback)

Use this when `setup.cmd` does not work.

### 6.1 Player

Nothing to install. Update the graphics card driver, follow [3.1](#31-what-is-in-the-package) and [3.2](#32-put-the-folders-in-place), then set the
game folder by hand:

![boot.ini game=](img/install/05_boot_ini_game.png)

1. Open `boot.ini` of the package with Notepad (right-click, Open with, Notepad).
2. After `game=` write your game folder (the one with `movies`, `sound`, `models`), for example `game=C:\Games\Battlestations Pacific`.
3. Save (Ctrl+S) and close Notepad. Then [3.4](#34-first-start).

### 6.2 Builder

1. **Build Tools for Visual Studio 2022** (visualstudio.microsoft.com, "Tools for Visual Studio", "Build Tools for Visual Studio 2022"):

   ![Visual Studio Build Tools](img/install/12_vs_build_tools.png)

   1. Tick the workload **Desktop development with C++**.
   2. In the right column keep **MSVC v143 - VS 2022 C++ x64/x86 build tools** and **Windows 11 SDK 10.0.26100** (or newer) ticked.
   3. Any folder is fine; setup finds every Visual Studio 2022 instance.
   4. Install. Any edition of Visual Studio 2022 (Build Tools, Community, Professional, ...) works when it has these two components.
2. **Python 3.12 to 3.15, 64-bit** (python.org):

   ![Python installer](img/install/13_python_installer.png)

   1. "Add python.exe to PATH" is optional: setup also finds Python without it.
   2. Install Now.
   3. In a new PowerShell window: `py -3 -m pip install capstone` (or let `setup.cmd`, Builder, install it).
3. **Git for Windows** (git-scm.com): default options.
4. Check: `powershell -ExecutionPolicy Bypass -File tools\setup\setup.ps1 -Mode Builder -CheckOnly` in the repository folder must show no FAIL
   (`tools\setup\build_game.ps1 -CheckOnly` checks `assets\` and the build tools the same way).
5. Continue with [section 4](#4-way-b-build-from-source).

## 7. Settings you may change

### 7.1 boot.ini (launcher)

Edit with Notepad, save, start the game again. `1` = on, `0` = off.

| Line | Meaning |
|---|---|
| `game=` | folder of the game data (only read). Must have `movies` and `sound` |
| `window=1` | the game window |
| `input=1` | keyboard and mouse |
| `pad=1` | game pad (XInput) |
| `sound=1` | sound. `0`: the sound data are still loaded (the game needs them) but nothing is played |
| `films=1` | films |
| `renderer=2` | `2` = the Direct3D 11 renderer |
| `sync=1` | `1` = wait for the display (no tearing); `0` = no wait |
| `msaa=4` | anti-aliasing `1`, `2` or `4` (lower = faster) |
| `render_thread=1` | `1` = draw on its own thread (faster); try `0` if the picture looks wrong |
| `overlay=1` | the line of numbers at the top right (Scroll Lock turns it off / on) |
| `box=0` | (for tests) errors are written to `logs\start.txt` instead of a message box |

`less_draws=1` appears in some installed `boot.ini` files ("draw far shadows less often"); the launcher source does not read it **(to confirm)**.

### 7.2 bin\clean\replace.ini (switches)

![replace.ini](img/install/16_replace_ini.png)

The game's own code exists twice in this program: **translated** automatically from the original game program, and partly **rewritten by
hand in C++**. `replace.ini` decides which one runs.

- `name=1`: our C++ of that part runs. `name=0`: the translated code of the original game runs (the original behaviour). No new build is needed.
- Lines with an address (`00BD30E0=0`, `0041F870:scene_untested=0`) switch single functions. The strongest line wins: address, then part, then `all`.
- `[ship_wake]` `enabled=1`: the new wake behind ships. `0` = off.
- `[turnloss]` `enabled=1`: ships lose speed in turns. `0` = off. (It needs `[shipphys] mode=replace` in `bsp_ultra.ini`.)

Edit `bin\clean\replace.ini` (the launcher copies it to `logs\clean\` at every start; editing the copy does nothing). Change one line at a time;
an update replaces the file.

### 7.3 bsp_ultra.ini (advanced)

Game settings of the C++ parts (sections such as `[shipphys]`, `[speed]`, `[perf]`). In the source tree it is `config\game\bsp_ultra.ini`;
the program writes the file it uses into `logs\guest64.log` (line `settings: ...`). It is not in the player package. **(to confirm)** where a player
should put an own copy (the program looks first for `bsp_ultra.ini` through the game's file mapping, then for `bin\config\game\bsp_ultra.ini`).
Leave it alone unless a developer asks you to change a line.

### 7.4 Renderer options

The renderer options are the `boot.ini` lines `renderer`, `sync`, `msaa`, `render_thread` and `overlay` (section 7.1); the launcher writes them
into `bin\boot\d3d9.ini` at every start, so do not edit that file. Picture options inside the game (Options menu) stay in `options.txt`.

## 8. Mods and models

**Back up first**: before replacing any game file, copy (do not move) the original to a backup folder.

**Built from source**: the game data in `out\game` are hard links of the files in `assets\` (one file, two names). Models are in
`assets\models\...` = `out\game\models\...`.

![Models](img/install/18_models_hardlink.png)

1. Back up the original model file (copy it elsewhere).
2. Put the new model into `out\game\models\...` (same name and sub-folder).
3. Take it into `assets\`: `python -B tools\build\assets.py adopt <file in out\game>` (or `python -B tools\build\assets.py sync` after a mod
   script wrote several files; the old file is kept as `.__pre_sync`).
4. Check: `python -B tools\build\assets.py check` shows `check: 0 problems`.

`assets.py place` makes every game file a hard link of its `assets\` file again; a different file found in the game is kept as
`<name>.__pre_assets`.

**Player package**: models are read from `<game folder>\models\...`. Back up the original file before replacing it.
**(to confirm)** whether a model placed under the package's `user\` folder overrides the game folder.

## 9. Troubleshooting

### 9.1 The crash message

![Crash dialog](img/install/17_crash_dialog.png)

"The game stopped because of an error (code 0x3). ... Please send the logs folder: ...\logs"

1. Copy the whole `logs` folder right away (zip it). It only keeps the last run and the one before; the next start moves the files to `*.previous`.
2. Send: the `logs` folder (`guest64.log`, `engine.log`, `out.txt` are the important files; also `bin\bsp_r4lib.log` for picture problems),
   the mission name and what you were doing (for example: IJN11, just fired a torpedo), and a screenshot if the picture or text looked wrong.

### 9.2 Messages of the launcher

| Message | What to do |
|---|---|
| Game folder not found ... set the line game= | `game=` in `boot.ini` is empty or wrong: run `setup.cmd` (Player, [3.3](#33-player-mode-sets-the-game-folder)) or set it by hand ([6.1](#61-player)) |
| File missing ... / Folder missing ... | the package was not copied completely: copy the whole folder again |
| The path of this folder has accented or non-English characters | move the folder to a plain path, e.g. `C:\Games\BSP64` |
| The game folder path has accented or non-English characters | move or rename the game data folder |
| Cannot write the file ... | the folder is read only (e.g. inside Program Files): move it, e.g. to `C:\Games` |
| Cannot start bin\boot.exe (error N). An antivirus program may be blocking it | allow the package folder in your antivirus, or restore the file from its quarantine |
| Cannot start the renderer (Direct3D 11) | update the graphics card driver; details in `bin\bsp_r4lib.log` |
| The game is already running | close the other copy (Task Manager: `boot.exe`) |
| The game has not closed completely. Save your work and restart the PC. | restart Windows |

### 9.3 Common problems

| Problem | What to do |
|---|---|
| Black screen | wait (the first start takes longer), then update the driver; try `render_thread=0` in `boot.ini`; send `bin\bsp_r4lib.log` |
| Low frames per second | `msaa=2` or `msaa=1`; keep `render_thread=1`; close other heavy programs. The overlay shows FPS and the load of CPU and GPU |
| Picture tears | `sync=1` |
| No sound | check `sound=1`; Windows sound device |
| Antivirus removes or blocks `boot.exe` | the program is new and not signed: allow the package folder |
| A new feature behaves badly | turn it off with its switch: `bin\clean\replace.ini`, e.g. `[ship_wake]` `enabled=0`, or a module line `name=0` ([7.2](#72-binreplaceini-switches)) |
| Builder: "Game data (assets\)" FAIL for shaders or `ref\bsp_hybrid.exe` | the port data are missing: [chapter 5](#5-port-data-not-on-github) |
| Builder: setup prints FAIL or ERROR | do what the line says: install the missing tool (`setup.cmd`, 2), copy `assets\` again, or move the repository to a plain path |
| Builder: `link ...` or `N files do not compile` | the messages name the file; `python -B build.py` again builds only what is left |

## 10. Uninstall

![Uninstall](img/install/19_uninstall.png)

**Player**
1. Want your saves later? Copy `user\` of the package folder elsewhere first.
2. Close the game and delete the package folder (e.g. `C:\Games\BSP64`). Nothing else was installed: the launcher writes only inside its own
   folder and the game keeps its saves and options in `user\`. The game data folder was only read and is unchanged.

**Builder**
1. Copy `out\game\user\` elsewhere if you want the saves.
2. Delete the repository folder (`out\game` holds hard links of `assets\`; deleting both removes the game data copy of this tree, your original
   game folder is not touched).
3. If you no longer need them: remove Build Tools for Visual Studio 2022 (Visual Studio Installer, Uninstall), Python and Git in
   Windows Settings, Apps.

## 11. Still to confirm

1. The real installs of `setup.cmd` (UAC steps, PowerShell 7) and its menu have not been run yet; only its checks and dry runs were tested.
2. Where the player package is published, and whether later packages will contain `setup.cmd`.
3. Whether a full game runs on an unchanged retail / Steam installation as `game=`.
4. Whether a plain game install gives every game file of `assets\layout.tsv` (the port data always come from `BSP_port_data`).
5. Where a player puts an own `bsp_ultra.ini`.
6. `less_draws` in `boot.ini`.
7. Whether models placed under `user\` override the game folder.
