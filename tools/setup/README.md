# tools/setup - set up a PC in one click

Windows 10/11 64-bit. Double-click `setup.cmd` and choose:

| Choice | What it does |
|---|---|
| 1 Player | checks the PC for **playing** a built package: Windows 64-bit, Direct3D 11 graphics card and driver, RAM, disk, the game folder. Nothing has to be installed: the program uses the static C runtime, and Direct3D 11, `D3DCompiler_47.dll` and XInput 1.4 come with Windows. |
| 2 Builder | installs what is missing to **build** from source, then offers to build (`build_game.ps1`). |
| 3 Check only | Builder checks, changes nothing. |
| 4 Dry run | Builder: shows what it would download and install, with sizes and time, changes nothing. |
| 5 Test build tools | Builder: in seconds, compiles, links and runs a tiny C++ program (x64), ml64, the 32-bit compiler, fxc, capstone and git with the tools the build will use (`selftest.py`, `-SelfTest`). Also runs by itself before a build. |

**Logs**: setup `%LOCALAPPDATA%\BSP64\setup_<time>.log` (with the build log appended); build `out\logs\build_<time>.log` (all output of `build_game.ps1`, `build.py` and the other steps); self-test `out\logs\selftest_<time>.log`. On a failure the last 30 lines are shown again with the path: send that file.

From a PowerShell window (in the repository folder):
```
powershell -ExecutionPolicy Bypass -File tools\setup\setup.ps1 -Mode Builder            # check, install what is missing, build
powershell -ExecutionPolicy Bypass -File tools\setup\setup.ps1 -Mode Builder -DryRun    # only show the plan
powershell -ExecutionPolicy Bypass -File tools\setup\setup.ps1 -Mode Player -Target C:\Games\BSP64 -GameDir "D:\Games\Battlestations Pacific"
```
Flags: `-CheckOnly` report only; `-DryRun` print the plan (commands, download size, time); `-Yes` no questions (this also accepts the
licence agreements of the tools for you); `-IncludeOptional` also install tools marked optional; `-GameDir PATH` (or `-GameData`) the installed game folder
(Player; else common Steam/retail folders are searched, else it asks); `-Target PATH` the unpacked package (Player; else the current folder
if it is a package, else it asks); `-InstallRoot PATH` where missing tools go, e.g. `D:\Tools` (`default` = their own folders);
`-NoBuild` stop after the tools; `-SkipBuild`, `-Jobs N` passed on to `build_game.ps1`. Without `-Mode` it is Builder inside the repository, else Player.
Exit code: 0 ok, 1 something failed or is missing, 2 cancelled.

## Files

| File | What |
|---|---|
| `setup.cmd` | double-click wrapper; runs `setup.ps1` with Windows PowerShell. Does not ask for admin itself |
| `setup.ps1` | the checks and installs (Windows PowerShell 5.1 and PowerShell 7) |
| `tools.json` | **the one list** of tools: version, size, time, winget id, download URL, check, which mode needs it |
| `bsp64.vsconfig` | the Visual Studio components the build uses (same list as `tools.json`, `vs_buildtools.components`) |
| `selftest.py` | the quick test of the build tools (option 5) |
| `requirements.txt` | the Python packages the build imports (only `capstone`) |
| `found_tools.json` | written by a real run (not in git): where Visual Studio, the SDK, Python and git were found and the install root. `tools\build\toolchain.py` and `build_game.ps1` read it, so a tool outside PATH still works; PATH is never changed |
| `build_game.ps1` | after the tools: checks `assets\`, writes `local.json`, builds, places the game data into `out\game`, packs, sets `boot.ini` (this was `setup.ps1` before) |

## What it checks (table PASS / WARN / FAIL / INFO)
Each check prints `[n/N] checking ...` and its result at once; slow steps (the `assets\` list, the Direct3D 11 probe, installers) print a
percentage or the elapsed time every few seconds as well as a `Write-Progress` bar. At the end the whole table again.
Windows version and 64-bit; PowerShell version; admin rights (info); RAM; CPU cores; every graphics card with driver version and date;
the Direct3D 11 feature level (created on the real card; `dxdiag /t` if that is not possible); internet; long paths (advice only);
antivirus (advice only); free space (FAIL below the need, WARN when less than 20 % to spare; Builder 40 GB on the repository drive, Player
1 GB; with tools to install, every drive they use, see below); NTFS (Builder); the repository path is plain ASCII and every tracked file is
there (`git ls-files --deleted`; missing ones = a bad clone) (Builder); the game data: Player the installed game folder (`movies`, `sound`,
`models`, ...); Builder `assets\` with every file of `assets\layout.tsv`, counted per group (`tools.json`, `game_data.Builder.groups`):

| Group | Origin | Missing means |
|---|---|---|
| `shaders\shaders_sm5\cso*` (2,447) | caches the renderer writes | INFO: made again at first use |
| `shaders\shader_overlays` (94) | port data, optional picture options | WARN: plain shaders are used |
| `shaders\shaders_sm5\*.hlsl` (1,631) | port data (D3D11 translation of the game's shaders), not in git, not in a game install | FAIL: copy `assets\shaders` |
| `shaders\shaders_bin`, `shfx_report.csv` | port data made from the game's shaders, not in git | FAIL: copy `assets\shaders` |
| everything else (37,883) | files of the game (with the 32-bit mod's own files; they cannot be told apart from the list) | FAIL: copy `assets\` |

plus `assets\ref\bsp_hybrid.exe` with its MD5 (the mod's patched game program). We never ship game files.

## What it installs (Builder), from `tools.json`
| Tool | Found by | Install |
|---|---|---|
| Visual Studio 2022, any edition, any folder, with `VC.Tools.x86.x64` (MSVC v143, tested 14.44.35207) and `Windows11SDK.26100` or newer | `vswhere -products *` with the component list of every instance (the one missing least is used), `vcvars32.bat`, `fxc.exe` under `KitsRoot10` | none found: winget `Microsoft.VisualStudio.2022.BuildTools` with `bsp64.vsconfig`; found but components missing: Visual Studio Installer `modify --installPath <that instance> --add` only the missing ones |
| Python 3.12-3.15, 64-bit (tested 3.12.10) | PATH, `py -0p`, registry (PEP 514, installed programs), App Paths, then folders on every fixed drive (python.org, Store, scoop, conda, choco); the newest in range | winget `Python.Python.3.12` for this user |
| capstone 5.x (tested 5.0.7) | `importlib.metadata` of that Python | `python -m pip install --user -r requirements.txt` |
| Git for Windows 2.30+ | PATH, registry, App Paths, then common folders incl. GitHub Desktop's and Visual Studio's own git; found outside PATH: asks to use it by full path | winget `Git.Git` |

Each tool prints where it was found and how (`found via PATH`, `py launcher`, `registry`, `folder search`). The folder search uses fixed
patterns (no crawl of whole disks) and stops after 20 s per tool. `winget list` is not asked (slow; it reads the same uninstall entries).

**Where to install** (`-InstallRoot`): before installing it shows the free space of every fixed drive and what each would need (+20 %), suggests
a root (`<drive>\Tools` on a drive with room, the repository drive first; `default` when that is the system drive) and asks. Visual
Studio: `--installPath <root>\VS2022\BuildTools`, plus `--path shared=` / `cache=` when it is the first Visual Studio of the PC; the
Windows SDK and the Visual Studio Installer stay on the system drive (about 3.5 GB). Python: `TargetDir=<root>\Python312` (the py launcher
stays in the profile). Git: winget `--location <root>\Git`. The plan table shows tool, folder, download, MB on the target drive, MB that stays
on the system drive, time; the space of each drive is checked again with these numbers. The root is recorded in `found_tools.json`.

Player: the VC++ 2015-2022 x64 runtime is listed as optional (checked, not installed; this build does not need it).

Every item prints `already present, skip` or `missing, will install`; installers run with their own progress window (`--passive`) and the
script prints the elapsed time every 10 s. Before installing it shows the total download size and time and asks.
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
Only checks and plans, on one PC (Windows 11, Windows PowerShell 5.1): `-CheckOnly` and `-DryRun` in both modes; dry runs with a changed copy
of `tools.json` (missing Visual Studio / Python / Git, `-InstallRoot D:\Tools`); Visual Studio layouts through `BSP_SETUP_VSWHERE_JSON`
(a test hook: a JSON file in vswhere's format instead of vswhere: Community elsewhere, Build Tools on D: without the C++ tools); an
`assets\` with only `shaders_bin`. The real installs, the UAC steps, PowerShell 7 and the menu of `setup.cmd` have not been run yet.
