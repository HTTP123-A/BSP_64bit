# bspx

One command-line tool with subcommands for the BSP scripts (step10_fast.md, lane D). The old scripts stay where they are.
`bspx` only calls them, so each one keeps its own checks, backups and logs.

## Run it

| Where | How |
|---|---|
| Windows | `tools\bspx\bspx.cmd <command>`. It runs `dist\bspx.exe` if it exists, otherwise `dist\bspx.pyz`, otherwise the source (`bspx.py`). It uses `py -3` because `python` may be the Store stub. |
| Ubuntu | `python3 dist/bspx.pyz <command>`. Plain python3, no sudo, no pip. Set `BSPX_SOURCE` and `BSPX_MOD` if the folders are elsewhere. |
| From source | `py -3 -B tools\bspx\bspx.py <command>` |

Build the single-file app with `py -3 -B tools\bspx\make.py`. It makes `dist\bspx.pyz`, and also `dist\bspx.exe` if PyInstaller is
already installed. It never downloads anything. `dist/` is not committed.

## Global flags (put them before the command's own arguments)

- `--threads N`: worker threads for the wrapped tool. For `build`, this becomes `--jobs N`. The default comes from `local.json` `jobs`.
- `--priority idle|normal`: priority of the child process. Every child runs without a console window.
- `--host main|lenovo|a40|big|small|win4060`: the target host. It sets the caps:
  - win4060: at most 6 threads and 8 GB, idle priority only;
  - a40: at most 100 threads.

  Other caps come from the thread and memory numbers in the private farm `hosts.json`. bspx never reads, prints or stores host addresses.
  For `farm put`, `--host X` adds `--on X`.
- `--dry-run`: prints every command it would run and starts nothing. The game guard still checks; it only reads the process list.

Every call writes a log to `BSP_Source\logs\bspx\<time>_<command>_<pid>.log`. These are `*.log` files, so git ignores them.

## Game guard

Commands that write into `out\game` or `assets\` first ask `python -B tools\build\playing.py`. They go ahead only on exit 1 (game closed).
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
| `list [--paths]` | every wrapped script, with a one-line description and whether it exists |
| `doctor [--net]` | read-only check: python, paths, local.json, bash/powershell/git/ssh, PyInstaller, host caps, game state, log folder. With `--net`, it also tries a 10 s ssh to each farm host alias. |
| `build [--only PATH...] [--translate]` | `build.py --jobs N` |
| `setup [--check]` | `tools\setup\setup.ps1` (`-CheckOnly`) |
| `pack [--to F] [--compare F]` | `tools\package.py` |
| `pack --train NAME LABEL` | autotrain `obj\pack.py` |
| `check player TRAIN [log]`, `check twice INI` | autotrain `obj\playercheck.py`, `obj\twicecheck.py` |
| `install FOLDER NAME "NOTE" [--snapshot]` | `save_guard.py take`, then optionally `snapshot.py take --game out\game`, then `maintenance\install_pkg.sh` (lock check, backup, rollback) |
| `install --package NAME [bsptool args]` | `bsptool.py install NAME` |
| `ini on\|off ADDR... --note T`, `ini file FILE` | `maintenance\apply_off.py` (backup of replace.ini, both install logs) |
| `ini show [ADDR...]` | reads `out\game\bin\clean\replace.ini` (read only) |
| `progress [args]` | `bsptool.py progress` |
| `progress --source COVERAGE.json` | `tools\translated.py` |
| `gate lenovo SCENARIO TRAIN [N] [--go]` | `plain`: autotrain `tour.py` with `TOUR_ON=Lap`. `short long truk cam menu fight water`: `obj\battle.py`. |
| `gate main\|local\|source` | prints `tools\gate.py` for a test machine; never starts it |
| `farm status\|put\|wait\|cancel\|fill ...` | `MOD\tools\farm\farm.py` |
| `farm judge\|run ...`, `farm part JOB` | autocpp `farmjudge.sh`, `farmrun.sh`, `farmpart.py` |
| `farm replay`, `lift` | stubs |
| `model list`, `model make\|install NAME [args]`, `model tool ARGS` | `tools_mmod\make_*.ps1`, `install_*.ps1`, `mmodtool.exe` |
| `assets check\|place\|sync\|adopt\|scan` | `tools\build\assets.py` |
| `saves take\|list\|back`, `snapshot take\|back` | `bsptool\save_guard.py`, `bsptool\snapshot.py` |

Exit codes:

- the wrapped script's own exit code;
- 3: refused (guard or bad arguments);
- 2: stub, or `gate main`.

## Not done yet

- On Linux, only `list`, `doctor`, help and `--dry-run` work. `farm.py` uses the Windows OpenSSH, so `farm` is Windows only for now.
- The memory cap (`--host win4060`: 8 GB) is only passed on as `BSPX_MEM_GB`. There is no Windows job object yet.
- `install` does not yet replace `install_pkg.sh`; it calls it.
