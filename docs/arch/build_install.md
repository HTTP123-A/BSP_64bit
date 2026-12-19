# Build and install

## What it does

This subsystem turns a player's own copy of Battlestations: Pacific plus this repository's C++ code into a playable 64-bit game folder, and handles first-time PC setup, packaging, and safe updates. Because no original game assets or binaries live in git, the build reads the original game executable (`assets/ref/bsp_hybrid.exe`), translates its functions to C++, compiles our hand-written C++ modules, Direct3D 11 renderer, and LGPL film decoder (`bink64.dll`), and hard-links the game data from `assets/` into `out/game/`.

For players and modders, the setup and packaging tools check hardware and build prerequisites, wire `boot.ini` to the installed game folder, and assemble a self-contained `BSP64` folder. Runtime switches in `config/replace.ini` choose whether individual rewritten C++ modules or translated original functions run without needing a rebuild, while install guards refuse to modify files while the game is running and preserve `boot.ini` and `user/` saves across updates.

## Main files and classes

| Path | Role |
|---|---|
| `build.py` | Main repository build driver (`Unit`, `RUnit`, `game_code()`, `program()`, `renderer()`, `films()`, `compile_all()`, `link()`). Runs pre-build checks, translates code via `tools/lifter`, compiles and links `out/bin/bsp64.exe`, `bsp_r4.dll`, and `bink64.dll`, writes `out/stamps/built`, and calls `tools/build/assets.py place`. |
| `tools/build/toolchain.py` | Locates Visual Studio 2022 (`found()`, `vcvars()`, `env()`, `tool()`), Windows SDK `fxc.exe` (`kits_root()`, `fxc()`), and `git()` via `tools/setup/found_tools.json` (generated at run time) and `vswhere`, caching the x64 environment in `out/env64.json` (generated at run time). |
| `tools/build/tree_drift.py` | Compares `src/game` with `src/game/vendor_map.tsv`; fails the build (player.py names step) for an unmapped file (data of `src/game/exe` excepted) or a row without file. |
| `tools/build/assets.py` | Maps game assets through `assets/layout.tsv` (`kind()`, `scan()`, `place()`, `check()`, `adopt()`, `sync()`) using NTFS hard links between `assets/` and `out/game/`. |
| `tools/build/locks.py` | File-lock coordination (`compiler_slot()`, `game_slot()`, `screen()`, `playing()`, `game_runs()`, `no_hold()`) so builds and tests pause or abort while a game runs. |
| `tools/build/playing.py` | Direct Win32 process check (`Entry`, `processes()`, `path()`, `main()`) against `owner_folders` in `local.json` (per-PC file, copy of `local.json.example`). Exits `1` only when confirmed closed (`0` = running/unreadable, `2` = internal error). |
| `tools/build/player.py` | Builds the player freeze in `out/player/freeze/` (`names()`, `abi()`, `guest()`, `core()`, `stage()`, `modules()`, `runtime()`, `lib()`, `renderer()`, `films()`, `link()`, `compare()`) from `src/x64` and `tools/build/core_c.py`. |
| `tools/build/pack_player.py` | Packages a `player.py` freeze into a single-executable `BSP64` folder and `SHA256.txt` (generated at run time) (`ini_text()`, `text_file()`, `player_check()`), verifying no test hooks or debug strings leaked into the player build. |
| `src/x64/clean/port.py` | Overlays `vendor/bsp_src/src` into `clean/gen_src`, rewrites 32-bit inline assembly (`overlay()`, `port_asm()`), generates module wrappers (`entries()`, `build()`, `moved()`), and archives `clean.lib` from `src/x64/clean/modules.json`. |
| `src/x64/clean/modules.json` | Module manifests mapping each module name to its source file, include paths, defines, extra `.cpp` files, and hook registration tables (for `port.py`/`player.py`). |
| `tools/_retired/old_build_20261219/package.py` | Compiles `src/_retired/old_build_20261219/start/start.cpp` (`starter()`), builds `out/package/BSP64` from `out/bin` (`make()`, `source_of_films()`, `user()`), compares packages (`compare()`), and installs with `--to` (`install()`, `linked()`) while keeping `user/` and `boot.ini`. |
| `tools/_retired/old_build_20261219/run.py` & `tools/_retired/old_build_20261219/gate.py` | Local test runners: `run.py` (`prepare()`, `ask_end()`) launches a configured mission in `out/run/<name>`; `gate.py` (`once()`, `changed()`) runs five missions for 60 s and 300 s and verifies the game folder was not modified. |
| `tools/bspx/` | Unified CLI (`bspx.cmd`, `bspx.py`, `make.py`, `bspx/cli.py`, `bspx/core.py`, `bspx/install.py`) wrapping build, setup, pack, assets, and lifter scripts with game-guard checks and transactional package installation (`install()`, backup, byte compare, rollback). |
| `tools/setup/` | One-click setup (`setup.cmd`, `setup.ps1`, `build_game.ps1`, `tools.json`, `bsp64.vsconfig`, `requirements.txt`, `selftest.py`) for Player and Builder checks, tool installation, `found_tools.json` recording, `boot.ini` `game=` setup, and quick tool self-testing. |
| `config/` | Runtime configuration: `config/replace.ini` (plus `replace_all_off.ini`, `replace_b2.ini`, `replace_safe.ini`) toggles C++ replacements vs. translated code; `config/game/bsp_ultra.ini` holds subsystem settings. |
| `docs/INSTALL_GUIDE.md` | End-user and builder installation guide covering prerequisites, `setup.cmd`, package layout, `boot.ini` and `replace.ini` options, port data, updates, and troubleshooting. |

## Data flow

```mermaid
flowchart TD
    Setup["tools/setup/setup.cmd & setup.ps1"] -->|"writes found_tools.json"| Toolchain["tools/build/toolchain.py"]
    Setup -->|"runs build_game.ps1"| Build["build.py (game_code, program, renderer, films)"]
    Toolchain -->|"MSVC, fxc.exe, git"| Build
    Toolchain -->|"MSVC, fxc.exe, git"| PlayerBuild["tools/build/player.py + core_c.py + src/x64/clean/port.py"]
    Assets["assets/ & assets/ref/bsp_hybrid.exe"] -->|"read-only exe & shaders"| Build
    Assets -->|"read-only exe & shaders"| PlayerBuild
    Config["config/replace.ini & config/game/bsp_ultra.ini"] --> Pack["tools/_retired/old_build_20261219/package.py & tools/build/pack_player.py"]
    Build -->|"out/bin/ (bsp64.exe, bsp_r4.dll, bink64.dll)"| Pack
    PlayerBuild -->|"out/player/freeze/ (boot.exe, bink64.dll)"| Pack
    Pack -->|"BSP64 package"| Bspx["tools/bspx/bspx/install.py (guarded by playing.py)"]
    Assets -->|"hard links via assets.py place"| GameDir["out/game/ (installed game + user/ + boot.ini)"]
    Bspx -->|"backup, copy, byte-compare"| GameDir
    GameDir --> TestRun["tools/_retired/old_build_20261219/run.py & tools/_retired/old_build_20261219/gate.py"]
```

## How it is tested

- **Pre-build static checks and tool self-tests**: `build.py` and `tools/build/player.py` run `tools/build/exe_names.py check` (generated header currency and raw-address ratchet) and `tools/faultsim/abi/abi_check.py` (struct layout, 8-byte pointer fields in crossing structs, and by-value structs; strict by default in `player.py`, enabled via `FS_ABI_STRICT` in `build.py`). `player.py` also runs `tools/build/inputs_check.py`, `tools/build/k3_names_check.py`, and a tracked-file privacy check. `tools/setup/selftest.py` compiles and runs a tiny x64 C++20 binary, assembles with `ml64`, invokes 32-bit `vcvars32`, compiles a shader with `fxc`, and checks `capstone` and `git`.
- **Unit and scratch-install tests**: `tools/_retired/old_build_20261219/test_boot_template.py` verifies `src/_retired/old_build_20261219/start/boot.ini` leaves `game=` empty with no hardcoded paths. `tools/build/test_port_entries.py` checks `port.py` `entries()` across drive/UNC paths on synthetic inputs and (`G2_REAL=1`) staged modules. `tools/bspx/tests/make_scratch.py` and `tools/bspx/tests/test_install.py` test `bspx install` on a hard-linked scratch game copy across 7 cases (mid-copy fault rollback, compare-failure rollback, dry run, layout transitions, locked-file refusal, and `SAVES_UNCHANGED`).
- **Fault sim and Linux host**: `tools/faultsim/gate/gate.py` runs the pre-flight gate: `abi_check.py --strict`, `conv_check.py` calling-convention checks, guarded-heap judge sweeps, flight-capture replays (`tools/faultsim/faultsim.py`), and `src/x64/clean/linux/linux_sim.sh gate`, which builds and tests the Linux simulation host (`sim`, `r4null`, and `msl_step`) against staged game scripts and meshes.
- **Short flights on a real PC**: `tools/_retired/old_build_20261219/run.py` executes single missions in `out/run/<name>`, `tools/_retired/old_build_20261219/gate.py` runs five missions (`IJN01`, `IJN15`, `IJN30`, `USN15`, `USN20`) for 60 s and 300 s while guarding the game folder against unexpected writes, and `tools/build/g6_gate.sh` drives real-PC test flights (plain play, forced device loss via `lose_frame=`, camera, menu, and 10-minute idle) on a packaged player build.

## Notes / gotchas

- **No game files in git**: `assets/` (~25 GB of game data plus private port data `assets/shaders/` and `assets/ref/bsp_hybrid.exe`) must be supplied separately. `assets/` and `out/game/` must reside on the same NTFS volume so `tools/build/assets.py` can hard-link them (40 GB free recommended for builders).
- **Plain ASCII paths and writable folders**: The repository, package folder, and game folder paths must use plain ASCII characters, and the player package cannot run from read-only folders such as `Program Files`.
- **One source path (19.12, B10.91)**: the old `src/platform` copy of the renderer/imports/d3d9 was retired to `src/_retired/platform_render_20261219`; edit `src/x64` only. `tools/build/tree_drift.py` (run by `player.py` names()) fails the build if a file with the same name as a live `src/x64` renderer/host/d3d9/imports source appears elsewhere under `src/` or `tools/`.
- **Two package layouts**: `build.py` + `tools/_retired/old_build_20261219/package.py` produce the older layout (`start.exe` launcher + `bin/boot.exe`, `bin/bsp_guest.exe`, `bin/renderer/bsp_r4.dll`), whereas `tools/build/player.py` + `tools/build/pack_player.py` produce the single-executable (`g6`) layout with `BSP_GUEST` embedded as a resource and the renderer linked statically (`bink64.dll` stays separate for LGPL compliance). `bspx install` handles upgrades and rollbacks between both layouts.
- **Strict game guard**: `tools/build/playing.py` exits `1` only when the game is confirmed closed; `0` (running or unreadable process path) and `2` (script error) both block guarded commands from writing.
- **Caches and setup caveats**: Delete `out/env64.json` after installing or updating Visual Studio or the Windows SDK. Per `tools/setup/README.md`, `tools/bspx/README.md`, and `docs/INSTALL_GUIDE.md`, `setup.cmd`/`setup.ps1` have only been tested in `-CheckOnly` and `-DryRun` modes (real UAC installs and PowerShell 7 are still to confirm), and Python `bspx install` has only been tested on scratch copies.
