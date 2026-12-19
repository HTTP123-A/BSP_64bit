# bspx

One command-line tool with subcommands for the BSP scripts (step10_fast.md, lane D). The old scripts stay where they are.
`bspx` mostly calls them, so each one keeps its own checks, backups and logs. `install` is done by bspx itself (Python port
of `install_pkg.py`) and is the only install path: `MOD\tools\maintenance\install_pkg.sh` is a 3-line wrapper of `bspx install`, the old
installers are in `MOD\_retired\install_scripts_20261217` (RETIRED.log), `install --sh` is refused.

## Run it

| Where | How |
|---|---|
| Windows | `tools\bspx\bspx.cmd <command>`. It runs `dist\bspx.exe` if it exists, otherwise `dist\bspx.pyz`, otherwise the source (`bspx.py`). It uses `py -3` because `python` may be the Store stub. |
| Ubuntu | `python3 dist/bspx.pyz <command>`. Plain python3, no sudo, no pip. Set `BSPX_SOURCE` and `BSPX_MOD` if the folders are elsewhere. |
| From source | `py -3 -B tools\bspx\bspx.py <command>` |

Build the single-file app with `py -3 -B tools\bspx\make.py`. It makes `dist\bspx.pyz`, and also `dist\bspx.exe` (PyInstaller, one file,
~10 MB) when PyInstaller is in `tools\bspx\.venv` (once: `py -3 -m venv tools\bspx\.venv` then `tools\bspx\.venv\Scripts\python -m pip install pyinstaller`;
never system-wide). It never downloads anything itself. `dist/` and `.venv/` are not committed. `bspx.exe` runs the wrapped `.py` scripts with
the py launcher (or `BSPX_PYTHON`), never with itself, and finds BSP_Source from its own folder (or `BSPX_SOURCE`).

## Linux (CI smoke)

`bash tools/bspx/ci/push_linux.sh [HOST ...]` (Git Bash on the Windows PC) builds `bspx.pyz`, stages it with the BSP_Source / MOD subsets it
wraps and the game's datatables (read-only fixture), and runs `ci/linux_smoke.sh` on each host through the private runner
`MOD\tools\autotest\ub.sh` (hosts: arguments, `BSPX_CI_HOSTS` or `ci_hosts` in local.json; no address in this repository).
The smoke test (37 checks) covers: `status`, `list`, `doctor`, `farm caps`, `lift help`, `tool list`, `classdb check --game FIXTURE`,
`backup report --root`, `package verify` (good / broken SHA256 / missing), `faultsim list`, the clean refusals (exit 3) of every Windows-only
command, and `--mem-gb` (400 MB under a 0.25 GB cap fails, without it works) and `--priority idle` (nice 19). Python 3.10 and 3.12 both pass.

## Global flags (put them before the command's own arguments)

- `--threads N`: worker threads for the wrapped tool. For `build`, this becomes `--jobs N`. The default comes from `local.json` `jobs`.
- `--priority idle|normal`: priority of the child process. Every child runs without a console window.
- `--host main|lenovo|a40|big|small|win4060`: the target host. It sets the caps:
  - win4060: at most 6 threads and 8 GB, idle priority only;
  - a40: at most 100 threads.

  Other caps come from the thread and memory numbers in the private farm `hosts.json`. bspx never reads, prints or stores host addresses.
  For `farm put`, `--host X` adds `--on X`.
- `--mem-gb GB`: memory cap of the child. Windows: a job object for the whole process tree (allocations above the cap fail;
  everything in the job ends with bspx). Linux: `ulimit -v` (RLIMIT_AS) for each process; a tree-wide cap would need cgroups.
  `--host win4060` forces 8 GB.
- `--dry-run`: prints every command it would run and starts nothing. The game guard still checks; it only reads the process list.

Every call writes a log to `BSP_Source\logs\bspx\<time>_<command>_<pid>.log`. These are `*.log` files, so git ignores them.

## Game guard

Commands that write into `out\game` or `assets\` first ask `python -B tools\build\playing.py`. They go ahead only on exit 1 (game closed); exit 0 = running, exit 2 = playing.py failed (never read as closed).
If the game is running, or its state is unknown, they stop with exit 3 and change nothing. Guarded commands:

- `install`
- `ini on|off|file`
- `pack`
- `setup` (but not `setup --check`)
- `model make|install`
- `assets place|sync|adopt|scan`
- `saves back`
- `snapshot back`

bspx never runs the game on this PC. `gate` only prints the Lenovo runner command. It dispatches the command only with `--go`, and the game then starts on the Lenovo.

## Commands

| Command | Calls |
|---|---|
| `status` | one screen, read only, Windows and Linux: version, python, paths, git head, installed build, game state, last install line, logs |
| `package verify FOLDER [--against DIR] [--bytes]` | read only, Windows and Linux: root exe is an x64 PE, `bin/clean/replace.ini` (lines on/off), every exe/dll is a PE, `SHA256.txt` beside the folder (pack_player.py) matches; `--against out/game` counts add / replace / same |
| `tool SUB [args]`, `classdb ...`, `backup report ...` | bsptool read-only subcommands only (list status verify classdb backup progress dash hosts; not `hosts sync --apply`). Linux: `classdb check` needs `--dir`/`--game`, `backup report` needs `--root` |
| `faultsim list DIR` / `ingest\|repro\|gate` / `fastlist BUILD [PREV]` | `tools/faultsim`: list anywhere; ingest, repro, gate from Windows (they dispatch to the Linux hosts); fastlist on the Linux sim host |
| `list [--paths]` | every wrapped script, with a one-line description and whether it exists |
| `doctor [--net]` | read-only check: python, paths, local.json, bash/powershell/git/ssh, PyInstaller, host caps, game state, log folder. With `--net`, it also tries a 10 s ssh to each farm host alias. |
| `build [--only PATH...] [--translate]` | `build.py --jobs N` |
| `setup [--check]` | `tools\setup\setup.ps1` (`-CheckOnly`) |
| `pack [--to F] [--compare F]` | `tools\_retired\old_build_20261219\package.py` |
| `pack --train NAME LABEL` | autotrain `obj\pack.py` |
| `pack --player LABEL --ini FILE` | `tools\build\pack_player.py`: player package from a `player.py` build (the exe in the root, data in bin\, bink64.dll beside) |
| `check player TRAIN [log]`, `check twice INI` | autotrain `obj\playercheck.py`, `obj\twicecheck.py` |
| `install [--game DIR] [--snapshot] FOLDER NAME "NOTE"` | `save_guard.py take`, optionally `snapshot.py take`, then the Python install (see below). Options go before FOLDER. Windows only (Linux: refused, exit 3). |
| `install --package NAME [bsptool args]` | `bsptool.py install NAME` |
| `ini on\|off ADDR... --note T`, `ini file FILE` | `maintenance\apply_off.py` (backup of replace.ini, both install logs) |
| `ini show [ADDR...]` | reads `out\game\bin\clean\replace.ini` (read only) |
| `progress [args]` | `bsptool.py progress` |
| `progress --source COVERAGE.json` | `tools\translated.py` |
| `gate lenovo SCENARIO TRAIN [N] [--go]` | `plain`: autotrain `tour.py` with `TOUR_ON=Lap`. `short long truk cam menu fight water`: `obj\battle.py`. |
| `gate main\|local\|source` | prints `tools\_retired\old_build_20261219\gate.py` for a test machine; never starts it |
| `farm status\|put\|wait\|cancel\|fill ...` | `MOD\tools\farm\farm.py` |
| `farm judge\|run ...`, `farm part JOB` | autocpp `farmjudge.sh`, `farmrun.sh`, `farmpart.py` |
| `farm caps` | per-host caps of the private hosts.json against the hard caps (exit 1 when over) |
| `farm replay` | stub |
| `lift image\|all\|more\|fns\|missed\|list\|survey [args]` | `tools/lifter`: `patches/image.py`, `gen_all.py out/gen` (NP = `--threads`; X32LIFT_BF7420=ftol2 as `tools/build/core_c.py`, so the files equal the build's), `gen_more.py`, `gen_fns.py`, `find_missed.py`, `x32lift.py`, `survey.py`. `lift` alone lists them. Checked 17/12: image, all (302 files), more (g_900.cpp) and fns byte-equal to the build tree's `out/gen`. |
| `run -- COMMAND ...` | any command under `--mem-gb` / `--priority` with a log (not guarded) |
| `model list`, `model make\|install NAME [args]`, `model tool ARGS` | `tools_mmod\make_*.ps1`, `install_*.ps1`, `mmodtool.exe` |
| `assets check\|place\|sync\|adopt\|scan` | `tools\build\assets.py` |
| `saves take\|list\|back`, `snapshot take\|back` | `bsptool\save_guard.py`, `bsptool\snapshot.py` |

Exit codes:

- the wrapped script's own exit code;
- 3: refused (guard or bad arguments);
- 2: stub, or `gate main`.

## install (Python; `install_pkg.sh` is a wrapper that calls it)

    bspx install FOLDER NAME "NOTE"       FOLDER = a BSP64 package folder (old or g6 layout), NAME = build name, e.g. B10.33

Same behaviour as the 16/12 `install_pkg.py` (lane B, G6). Full text: the docstring of `bspx\install.py`. In short:

1. Guard: `playing.py` must answer exactly 1 (game closed). 0 = running, 2 = playing.py itself failed: both refuse (exit 3).
   Also refuses when `Battlestations Pacific x64.exe`, `boot.exe`, `bsp_guest.exe` or anything started from `out\` runs.
2. Plan: add / replace / skip. A file with the same bytes is not touched, so hard links (e.g. `bin\renderer\analysis`) stay links.
   Going old layout -> g6 moves `bin\boot.exe`, `bin\bsp_guest.exe`, `bin\renderer\bsp_r4.dll` away; going back works too.
3. Lock check of every file that is replaced or moved before anything changes (holders named, exit 1, nothing changed).
4. Nothing is deleted. Replaced files are renamed into `MOD\_backup_game64\<old build>_<date_time>\files`. When that folder is on another
   drive (it is a junction to E:) they go to `out\_install_backup\<name>\files` instead and `MOVED_TO.txt` in the backup says where.
   `user\` and `boot.ini` are copied into the backup; the saves also to `D:\BSP_backup\saves_x64\<time>`.
5. A replaced file is a new file (never written through a hard link into another folder), copied then compared byte by byte.
   Any error rolls every step back ("ROLLED BACK, nothing changed", exit 1); files this install added go to `<backup>\failed`.
6. `user\` and `boot.ini` are never written. `SAVES_UNCHANGED` is printed after the check (exit 4 if not).
7. `bin\build.txt` = NAME. One line each in `MOD\install_log.txt`, `out\game\_ultra_tools\docs\install_log.txt`, `MOD\docs\handoff\COORDINATOR.md`.

Before the real install bspx also takes a save_guard copy of the saves (`--snapshot` adds a full snapshot). `--sh` runs the old script.

Tests: `--game DIR` installs into a scratch copy; side files go to `DIR_bspx_side\`, the real backup folder, logs and `D:\` are not touched.
`BSPX_INSTALL_FAULT=copy|compare|at:<file>` simulates a failure, `BSPX_INSTALL_BACKUP_ROOT=<folder>` moves the backup folder (both only with `--game`).
`BSPX_INSTALL_SCRATCH_WHILE_PLAYING=1` (scratch only) skips the real-game check. `tests\make_scratch.py` builds a full-size scratch game
(hard links, 24 GB apparent, ~50 MB real) and a test package; `tests\test_install.py` runs 7 cases twice (backup on the same drive / on another drive).

## farm on Linux

On Linux, `bspx farm status|put|wait|cancel|fill|front` runs the unchanged `farm.py` through `farmlinux.py`. It uses `ssh` and
`scp` from PATH and drops the Windows-only flags.

- **On the queue host** (`~/bsp_ci/farm` has `ctl.py` and `farmd.py`), "ssh big" becomes a local `bash`. The live farm programs are
  linked in, so `farm.py`'s update never restarts farmd.
- **On any other Linux host**, it needs `farm.py` + `farm.json` (in `BSPX_FARM_DIR` or `$BSPX_MOD/tools/farm`) and an ssh key to the
  queue host. It never replaces the farm programs or restarts farmd from Linux, unless `BSPX_FARM_PUSH=1`.
- `BSPX_FARM_REMOTE=1` forces plain ssh, even on the queue host.
- Files already on the queue host: write them `big:~/PATH` (or an absolute path). ctl.py works in `~/bsp_ci/farm`, so a bare
  `big:bsp_ci/...` is not found there.
- Tested for real 17/12 on the queue host: a 39-row fault-sim job (trap judge of g_laneF15, 8 pieces of 5 rows) put + wait with
  `--on a40,big` (ran on big) and `--on a40` (ran on the A40): both gave the same 39 verdicts and case counts as the sweep.

Thread caps per host are enforced by farmd from `hosts.json` (a40 100, win4060 6 threads / 8 GB). `bspx farm caps` checks that file
against the hard caps. `farm put` refuses `--cores` above a host's cap, and refuses any put while `hosts.json` is over the caps.

## Which old scripts each command replaces

| Command | Replaces (old way, still works) |
|---|---|
| `bspx build` | `python -B build.py --jobs N`; `tools/build/*.py` called by it |
| `bspx setup` | `powershell -File tools\setup\setup.ps1` |
| `bspx pack` / `pack --train` | `python tools/_retired/old_build_20261219/package.py`; autotrain `obj\pack.py` |
| `bspx check player\|twice` | autotrain `obj\playercheck.py`, `obj\twicecheck.py` |
| `bspx install` | `bash tools/maintenance/install_pkg.sh` (now ported); `bsptool.py install` (`--package`); the older `install_*.ps1` replaced by bsptool before |
| `bspx ini on\|off\|file\|show` | `maintenance/apply_off.py`; editing `replace.ini` by hand |
| `bspx progress` | `bsptool.py progress` (after editing `dash/exit32.json`); `tools/translated.py` |
| `bspx gate lenovo ...` | autotrain `tour.py` with `TOUR_ON=Lap`, `obj\battle.py`; `tools/_retired/old_build_20261219/gate.py` (printed only) |
| `bspx farm ...` | `MOD/tools/farm/farm.py` (Windows), and now on Linux too; autocpp `farmjudge.sh`, `farmrun.sh`, `farmpart.py` |
| `bspx lift ...` | `tools/lifter/patches/image.py`, `gen_all.py`, `gen_more.py`, `gen_fns.py`, `find_missed.py`, `x32lift.py`, `survey.py` |
| `bspx model ...` | `tools_mmod\make_*.ps1`, `install_*.ps1`, `mmodtool.exe` |
| `bspx assets ...` | `tools/build/assets.py` |
| `bspx saves`, `bspx snapshot` | `bsptool\save_guard.py`, `bsptool\snapshot.py` |
| `bspx --mem-gb ... run -- CMD` | `MOD/tools/guarded_run.py --mem-mb` (memory and priority part only; guarded_run also waits for the game and caps CPU) |

## Not done yet

- On Linux, `farm` works (tested on the queue host). `build`, `install`, `setup`, `model make|install` and `gate` are Windows only.
- `farm replay` is still a stub.
- Linux `--mem-gb` is per process, not per tree.
- The Python install has been tested only on scratch copies.
