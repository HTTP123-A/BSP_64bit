# Hard-coded absolute paths (2026-12-15)

Searched: `build.py`, `tools/` (without the ignored `tools/mod/`), `config/`, `src/`, `out/game/bin/boot/*.ini`, `out/game/bin/boot/paths.txt`, `local.json`.
Not changed now (the build tree belongs to ad7c). `tools/setup/setup.ps1` works around the ones marked "setup".
Third-party URLs and `C:\Windows\system32` are not listed.

## Blockers for a new PC (ordered)

| # | File:line | Hard-coded | Effect on another PC | Proposed fix |
|---|---|---|---|---|
| 1 | `tools/lifter/patches/image.py:38` | `C:/Program Files (x86)/Microsoft Visual Studio/2022/BuildTools/VC/Auxiliary/Build/vcvars32.bat` | the first build step fails when Visual Studio is Community/Professional, another version or another drive | take the folder from `toolchain.vcvars(32)` (already uses vswhere): `VC = toolchain.vcvars(32)` |
| 2 | `src/_retired/old_build_20261219/start/boot.ini:3` | `game=C:\BSP\BSP_Source\out\game` | the package's `boot.ini` points to a folder that does not exist; the game says "Không thấy thư mục game" (setup rewrites it) | empty default `game=`; in `src/_retired/old_build_20261219/start/start.cpp:46` use the folder of the exe (`root`) when `game` is empty and `root\movies`, `root\sound` exist |
| 3 | `local.json` (not in git) | all keys: `C:\BSP\...`, `C:\Users\<owner>\...\python.exe`, `D:/BSP_backup/saves`, Steam folder | without it `tools/_retired/old_build_20261219/package.py:21` stops (`SET['saves']` KeyError), `run.py`/`gate.py` stop (`SET['game']`) (setup writes it) | defaults relative to the repo in `tools/build/locks.py`: `game` = `out/game`, `shaders` = `assets/shaders`, `saves` = `out/saves`; `package.py`: `SET.get('saves')` |
| 4 | `out/game/bin/boot/paths.txt:1-3` | `exe=`, `base=`, `overlay=` = `C:\BSP\BSP_Source\out\game...` | none: `start.exe` writes this file again at every start from `boot.ini` (`src/_retired/old_build_20261219/start/start.cpp:60`) | nothing; keep it out of git (it is in `out/`) |
| 5 | `tools/build/toolchain.py:22` | `C:\Program Files (x86)\Windows Kits\10\bin\*\x64\fxc.exe` | fails if the Windows SDK is on another drive | read `WindowsSdkBinPath`/`WindowsSdkVerBinPath` from `toolchain.env()` (vcvars sets it) |
| 6 | `tools/build/toolchain.py:6` | fallback `C:\Program Files (x86)` | only when `%ProgramFiles(x86)%` is missing: harmless | none |

## Only for the developer machine (not needed to build or play)

| File:line | Hard-coded | Proposed fix |
|---|---|---|
| `tools/pull/sources.json:3` | `C:/BSP/Battlestation Pacifics/MOD/agents/sub/guest64` | move to `local.json` key `pull.guest64`; `pull.py` ends when everybody works in this tree |
| `tools/pull/sources.json:7` | `C:/BSP/BSP_Source` | `"."` (this repo) |
| `tools/pull/sources.json:12-13` | `C:/BSP/Battlestation Pacifics/MOD/migrate/*.tsv` | the files are already in `tools/lifter/names/`; drop the copy rule |
| `tools/pull/sources.json:72` | `MOD=r'C:/BSP/Battlestation Pacifics/MOD'` (text substituted into pulled scripts) | substitute a path relative to the repo, or `os.environ['BSP_MOD']` |
| `tools/pull/sources.json:97` | `SRC='C:/BSP/BSP_Source/'` (substitution) | `SRC=ROOT+'/'` |
| `config/paths.json:4,15,16` (ignored) | `D:/Steam/...`, `D:/BSP_dumps/bsp_source` | already ignored; nothing in the build reads it; delete later |
| `src/_retired/old_build_20261219/start/README_x64.txt:15` (was `HUONG_DAN.txt`) | text `C:\BSP\BSP_Source\out\game\BSP.exe` | done on branch `english`: "BSP.exe from the original game folder" |
| `src/_retired/old_build_20261219/start/start.cpp:25,41` | example `C:\Games` in a message | fine (only an example) |
| `local.json:"locks"`, `"guard"`, `"owner_folders"`, `"playing"`, `"src32"` | owner's folders and Python | optional keys; leave them out on a new PC (setup does) |

## Other things that break on a new PC (not paths)

- Hard links: `assets/` and `out/game` must be on the same NTFS drive (`tools/build/assets.py` uses `os.link`). A clone keeps them together; copying only `out/game` elsewhere breaks it.
- `start.cpp:41`: the folder of the game must have only ASCII letters (no Vietnamese diacritics). Setup checks this.
- `build.py` needs `assets/ref/bsp_hybrid.exe` (or `BSP_GAME_EXE`); it comes with the copied `assets/` folder, never from git.
