# Test tools: fault sim and Linux host

## What it does

Because this port replaces original 32-bit game functions with hand-written 64-bit C++ one piece at a time, a single wrong structure size, dropped register, or memory overrun can crash a mission or make ships steer and shoot differently. The test tools check each replacement against the original game's behaviour before and between real playthroughs so regressions are caught automatically rather than discovered mid-mission.

The suite operates at three levels. Static checks and the **fault sim** (`tools/faultsim`) test individual functions against the translated original code under strict memory guards, real captured game states, and symbolic proofs. The **Linux host** (`src/x64/clean/linux` and `src/x64/clean/tests`) runs headless multi-tick ship, captain, gunnery, Lua smart-weapon, world-snapshot, and draw-list checks using real game data files. Finally, the Windows flight gate (`tools/_retired/old_build_20261219/gate.py`) plays real missions automatically and verifies clean exits and untouched game data.

## Main files and classes

| Path | Role |
|---|---|
| `tools/faultsim/faultsim.py` | Ingests flight `guest64.log` faults/STOPS and `CAP1` call captures (`parse_log`, `ingest`, `cases`, `repro`) into reproducible judge cases. |
| `tools/faultsim/abi/abi_check.py`, `conv_check.py`, `regargs_check.py` | Static ABI checks: catches 64-bit wide fields, struct size mismatches, by-value structs, and missing register arguments (`ecx`/`edx`/`eax`) or stack pops against disassembled exe callees. |
| `tools/faultsim/capture/snapread.py` | Reader (`Snap`, `Snap.read`, `Snap.u32`) for `SNP1` full-world memory snapshots; inspects words, follows pointer chains, and extracts regions. |
| `tools/faultsim/formal/eqpilot.py`, `run_all.sh` | Bounded Z3 symbolic equivalence checker (`PE`, `ELF`, `State`) proving leaf C++ replacements match the x86-32 exe for all inputs (`PROVEN`, `DIFF`, `UNKNOWN`). |
| `tools/faultsim/gate/gate.py`, `auto_gate.py`, `fastlist.py` | Pre-flight gate orchestrating static ABI checks, judge builds, uninitialized-variable lint, regressions, sharded sweeps (via `fastlist.py` changed/impact/critical selection), capture replay, and the Linux host gate; waivers live in `known.tsv` and `open_baseline.tsv`. |
| `tools/faultsim/grade/grade.py`, `dash.py` | Grades each function (`PROVEN`, `PROVEN-B`, `TESTED`, `WEAK`, `FAIL`, `UNTESTED`), computes `certified.tsv` (generated at run time) across builds and flights, and exports dashboard JSON. |
| `tools/faultsim/heapguard/heapguard.py`, `make_fsjudge.py`, `replay_part.cpp`, `regress_A.sh`, `symb.py` | Guarded guest heap (`ori::fsg::alloc`, `release`, `pool_put`) with red zones, poison bytes, pool checks, and first-writer trapping; `replay_part.cpp` (`CapObj`, `CapRec`, `fs_replay`, `fs_edge`) replays `CAP1` captures and boundary edits; `regress_A.sh` guards against the zlib overrun regression; `symb.py` symbolicates judge addresses. |
| `tools/faultsim/judge/build_judge.sh`, `cov_build.sh`, `covcmp.py`, `claims.py` | Compiles C++ modules and coverage copies into a static judge binary, instruments compare/test sites (`fs_cmp`) for boundary generation, and extracts C++ return-register claims (`results.txt` (generated at run time)). |
| `tools/faultsim/mutate/mutate.py` | Mutation-testing harness (`op_conv`, `op_offby1`, plus `dropcheck`, `byvalue`, `ptrsize`, `heap`, `uninit`) measuring fault-sim catch rates on known bug classes. |
| `tools/faultsim/realdata/setup_BC9610.cpp` | Real-data start state (`SETUP(0xBC9610)`) feeding actual game files into zlib `compress()` under the guarded heap. |
| `tools/faultsim/shard/shard.sh`, `capsplit.py`, `nightly.sh` | Shards judge sweeps across Linux workers, splits `CAP1` captures per chunk (`capsplit.py`), and runs nightly seeded fuzz + Z3 passes. |
| `tools/faultsim/trap/make_trap_rt.sh`, `make_core_gen.sh` | Rebuilds the lifted oracle core (`core.a` / `core_trap.a`), merges `more_table` into `exe_table`, and wraps guest memory accessors (`x32_gp`) to trap wild exe pointers into judge memory. |
| `src/x64/clean/linux/bsp_linux_sim.cpp`, `linux_sim.sh`, `linux_sim.mk` | Headless Linux simulation host (`ShipWorld`, `Fixed`, `SeaNumbers`) comparing ship physics, AI captain, gunnery, lead/integration, and full world/frame snapshots between translated exe code and our C++ (`sim`, `bspserver`, `msl_step`, `r4null`). |
| `src/x64/clean/linux/assets.h`, `assets.cpp`, `hull_lines.h`, `settings_keys.py` | Loads real `vehicleclasses.lua`, `shipglobals.lua`, gun/bullet tables (`linuxhost::ShipClassData`, `GunData`, `SettingValue`), and `.mmod` hull outlines (`linuxhost::HullLines`, `readHullLines`) using Lua 5.1. |
| `src/x64/clean/linux/snapshot.h`, `snapshot.cpp`, `src/x64/clean/linux/tools/dump2snap.py` | Maps `SNP1` snapshots (or converted minidumps) into oracle guest space (`linuxhost::SnapshotInfo`, `loadSnapshot`, `backToSnapshot`, `findObjects`). |
| `src/x64/clean/linux/r4null.cpp`, `trace_unpack.py`, `src/x64/clean/linux/tools/nanscan.py` | GPU-free D3D9 record validator (`Texture`, `Surface`, `Buffer`, `Shader`, `Declaration`, `State`) producing deterministic draw-list hashes; `trace_unpack.py` unpacks `.bsptrace` files and `nanscan.py` scans shader constants for NaNs. |
| `src/x64/clean/linux/native/compat_gcc.h` | GCC/Clang compatibility header translating MSVC-specific keywords in `own/` for native Linux compilation. |
| `src/x64/clean/tests/writer/harness.h`, `harness.cpp`, `tests/build.py`, `tests/linux/ub.py` | Unit-test comparison harness (`test::Random`, `test::Run`, `test::Group`, `test::compare`) shared by module tests under `src/x64/clean/tests/` (`ai`, `planes`, `ships`, `writer`, etc.) on Windows (`build.py`) and Linux (`linux/ub.py`). |
| `tools/_retired/old_build_20261219/gate.py`, `tools/_retired/old_build_20261219/run.py` | Real-PC headless mission gate (`changed`, `once`, `main`) and single-mission runner (`prepare`, `ask_end`) for `out/bin/bsp64.exe` or packed `boot.exe`. |

## Data flow

```mermaid
flowchart TD
    src["C++ modules and config/replace.ini"] --> abi["tools/faultsim/abi (abi_check.py, conv_check.py)"]
    src --> judge["tools/faultsim/judge (build_judge.sh, cov_build.sh)"]
    heap["tools/faultsim/heapguard + trap"] --> judge
    cap["Flight logs, CAP1 captures, SNP1 snapshots"] --> ingest["tools/faultsim/faultsim.py + capture/snapread.py"]
    ingest --> shard["tools/faultsim/shard (shard.sh, capsplit.py)"]
    judge --> shard
    judge --> formal["tools/faultsim/formal (eqpilot.py)"]
    shard --> grade["tools/faultsim/grade (grade.py, dash.py)"]
    formal --> grade
    src --> lhost["src/x64/clean/linux (linux_sim.sh, bsp_linux_sim.cpp, r4null.cpp)"]
    cap --> lhost
    src --> pcgate["tools/_retired/old_build_20261219/gate.py + tools/_retired/old_build_20261219/run.py"]
```

## How it is tested

- **Fault sim (`tools/faultsim`)**:
  - Static ABI checks and self-tests: `abi_check.py --selftest` / `--strict`, `conv_check.py --selftest`, and `regargs_check.py`.
  - Pre-flight gate: `tools/faultsim/gate/gate.py` (or `auto_gate.py`) runs static ABI checks (`L1`, `L2`), builds a static per-build judge with coverage instrumentation and uninitialized-variable lint (`U1`, `U1L`), runs `heapguard/regress_A.sh` (`U2`), shards guarded-heap sweeps via `shard/shard.sh` (`U3`), replays flight captures (`U5`), and runs the Linux host gate (`U4`).
  - Verification quality: `formal/eqpilot.py` (`EQ_MUTATE=1` self-test and `run_all.sh` Z3 runs), `mutate/mutate.py` (seeded bug injection against `equal` rows), and `grade/grade.py` (`PROVEN`/`TESTED`/`CERTIFIED` tracking).
- **Linux host (`src/x64/clean/linux` and `src/x64/clean/tests`)**:
  - `bash src/x64/clean/linux/linux_sim.sh gate` (or `nightly`) builds `sim`, `msl_step`, and `r4null` via `linux_sim.mk`, runs `./sim` across `ships`, `captain`, `gunnery`, `integrate`, `lead`, `snap`, and `snapframe` against the translated exe, validates a recorded trace with `./r4null` against `r4null_expected.txt`, and compares Lua `smartweapons.lua` against `src/shared/msl_*.h` via `./msl_step`.
  - Subsystem suites under `src/x64/clean/tests/` (`writer/`, `ai/`, `planes/`, `ships/`, `linux/`) run targeted oracle comparisons via `tests/writer/harness.cpp`, `tests/linux/ub.py`, and `tests/build.py`.
- **Short flights on a real PC (`tools/_retired/old_build_20261219/gate.py`, `tools/_retired/old_build_20261219/run.py`)**:
  - Single headless mission check: `python -B tools/_retired/old_build_20261219/run.py test mission=IJN11 play=60` (logs under `out/run/<name>/`).
  - Five-mission gate: `python -B tools/_retired/old_build_20261219/gate.py` runs `IJN01`, `IJN15`, `IJN30`, `USN15`, `USN20` for 60 s and then 300 s of game time at double speed with hidden D3D11 rendering (`picture=1`, `clean=1`), up to three missions at once, requiring `MISSION RESULT`, no `STOP:`, `MISSION real exit` with exit code `0`, and no unexpected changes in the installed game folder (`GATE PASS` / `GATE FAIL`). Pass `package=1` to test the packed `boot.exe`.

## Notes / gotchas

- `tools/_retired/old_build_20261219/run.py` and `tools/_retired/old_build_20261219/gate.py` refuse to run while someone is playing (configured in `local.json` (per-PC file, copy of `local.json.example`)), and `tools/_retired/old_build_20261219/gate.py` fails if any file inside the guarded game folder outside `user`, `logs`, `bin`, and `boot.ini` changes during a run (`README.md`).
- No game data is stored in git; `assets/` and `local.json` are local per PC, and the repository path must contain only plain ASCII characters (`README.md`).
- Test and game settings are read from `config/game/bsp_ultra.ini` beside the program (not a legacy `bsp_ultra.ini` inside the game folder), and `config/replace.ini` selects which hand-written functions run (`docs/CHANGES.md`).
- Passing made-up-state comparisons on Linux does not substitute for running new code in the game, and `src/x64/STATE.txt` notes a past judge bug where integers and pointers were compared with float tolerance, invalidating earlier `"equal"` verdicts until repaired.
