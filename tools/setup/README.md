# tools/setup - set up a PC in one click

Windows 10/11 64-bit. Double-click `setup.cmd` and choose:

| Choice | What it does |
|---|---|
| 1 Player | checks the PC for **playing** a built package: Windows 64-bit, Direct3D 11 graphics card and driver, RAM, disk, the game folder. Nothing has to be installed: the program uses the static C runtime, and Direct3D 11, `D3DCompiler_47.dll` and XInput 1.4 come with Windows. |
| 2 Builder | installs what is missing to **build** from source, then offers to build (`build_game.ps1`). |
| 3 Check only | Builder checks, changes nothing. |
| 4 Dry run | Builder: shows what it would download and install, with sizes and time, changes nothing. |

From a PowerShell window (in the repository folder):
```
powershell -ExecutionPolicy Bypass -File tools\setup\setup.ps1 -Mode Builder            # check, install what is missing, build
powershell -ExecutionPolicy Bypass -File tools\setup\setup.ps1 -Mode Builder -DryRun    # only show the plan
powershell -ExecutionPolicy Bypass -File tools\setup\setup.ps1 -Mode Player -Target C:\Games\BSP64 -GameDir "D:\Games\Battlestations Pacific"
```
Flags: `-CheckOnly` report only; `-DryRun` print the plan (commands, download size, time); `-Yes` no questions (this also accepts the
licence agreements of the tools for you); `-IncludeOptional` also install tools marked optional; `-GameDir PATH` (or `-GameData`) the installed game folder
(Player; else common Steam/retail folders are searched, else it asks); `-Target PATH` the unpacked package (Player; else the current folder
if it is a package, else it asks); `-NoBuild` stop after
the tools; `-SkipBuild`, `-Jobs N` passed on to `build_game.ps1`. Without `-Mode` it is Builder inside the repository, else Player.
Exit code: 0 ok, 1 something failed or is missing, 2 cancelled.

## Files

| File | What |
|---|---|
| `setup.cmd` | double-click wrapper; runs `setup.ps1` with Windows PowerShell. Does not ask for admin itself |
| `setup.ps1` | the checks and installs (Windows PowerShell 5.1 and PowerShell 7) |
| `tools.json` | **the one list** of tools: version, size, time, winget id, download URL, check, which mode needs it |
| `bsp64.vsconfig` | the Visual Studio components the build uses (same list as `tools.json`, `vs_buildtools.components`) |
| `requirements.txt` | the Python packages the build imports (only `capstone`) |
| `build_game.ps1` | after the tools: checks `assets\`, writes `local.json`, builds, places the game data into `out\game`, packs, sets `boot.ini` (this was `setup.ps1` before) |

## What it checks (table PASS / WARN / FAIL / INFO)
Windows version and 64-bit; PowerShell version; admin rights (info); RAM; CPU cores; every graphics card with driver version and date;
the Direct3D 11 feature level (created on the real card; `dxdiag /t` if that is not possible); internet; long paths (advice only);
antivirus (advice only); free space on the target drive (Builder: repository drive 40 GB, plus 8 GB on the system drive if Visual Studio
is missing; Player: 1 GB); NTFS (Builder); the repository path is plain ASCII (Builder); the game data: Builder `assets\` with every
file of `assets\layout.tsv`, Player the installed game folder (`movies`, `sound`, `models`, ...). We never ship game files.

## What it installs (Builder), from `tools.json`
| Tool | Check | Install |
|---|---|---|
| Build Tools for Visual Studio 2022, components `VCTools` workload, `VC.Tools.x86.x64` (MSVC v143, tested 14.44.35207), `Windows11SDK.26100` (or newer) | `vswhere` + the installed component list of the instance in `C:\Program Files (x86)\Microsoft Visual Studio\2022\BuildTools`, plus `vcvars32.bat` and `fxc.exe` | missing entirely: winget `Microsoft.VisualStudio.2022.BuildTools` with `bsp64.vsconfig`; present but components missing: Visual Studio Installer `modify --add` only the missing ones |
| Python 3.12+ 64-bit (tested 3.12.10) | `py -3` or `python` (the Microsoft Store stub is ignored) | winget `Python.Python.3.12`, for this user, added to PATH |
| capstone 5.x (tested 5.0.7) | `importlib.metadata` | `py -3 -m pip install --user -r requirements.txt` |
| Git for Windows 2.30+ | `git --version` | winget `Git.Git` |

Player: the VC++ 2015-2022 x64 runtime is listed as optional (checked, not installed; this build does not need it).

Every item prints `already present, skip` or `missing, will install`. Before installing it shows the total download size and time and asks.
Without winget it downloads the official installer (Visual Studio bootstrapper, Python, VC++ runtime) and checks its Authenticode
signature (publisher name in `tools.json`); a SHA256 is checked when `tools.json` has one. None is filled in yet: Microsoft's bootstrappers
change behind a fixed URL, and the Python hash was not copied from python.org. Git has no direct download here: without winget it
says where to get it and stops.

## Player: `game=` in the package's boot.ini
After the checks, Player mode finds the package's `boot.ini`, prints the `game=` value before and after, makes a backup
`boot.ini.bak_<time>` and writes `game=<game folder>`; every other line, the BOM and the line ends stay as they were. Only when the game
folder passed the data check. Same value already there: nothing is written. `-CheckOnly` / `-DryRun` only print it. The template
`src/start/boot.ini` ships with an empty `game=`; the launcher then says "Game folder not found: (empty)" and where to set it.
Static check of the template: `python -B tools/build/test_boot_template.py`.

## Safety
Never uninstalls or downgrades (a too-new package is left as it is); never changes antivirus, long paths or other system settings; never
writes into the game data (only the package's `boot.ini`, with a backup); running it again is fine (present tools are skipped). Stops at the first failed install with the reason.
Installers that need admin rights ask through UAC, one step at a time. Log: `%LOCALAPPDATA%\BSP64\setup_<time>.log`.

## Keep the docs in step
`tools.json` is the single list. `docs/INSTALL_GUIDE.md`, `docs/HUONG_DAN_CAI_DAT.docx` ("What you need") and the Requirements table of the
top `README.md` must match it; change `tools.json` (and `bsp64.vsconfig` / `requirements.txt`) first, then the docs.

## Tested
Only checks and plans, on one PC (Windows 11, Windows PowerShell 5.1): `-CheckOnly` and `-DryRun` in both modes, and dry runs with a changed
copy of `tools.json` to see the plans (missing Visual Studio, missing component, old Python, no winget). The real installs, the UAC steps,
PowerShell 7 and the menu of `setup.cmd` have not been run yet.
