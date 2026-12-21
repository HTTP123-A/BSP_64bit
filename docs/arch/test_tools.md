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

## Twin judge (Bước 2a S1, o4fs41)

A function whose object has moved to a 64-bit owner (`src/x64/clean/own/shared/handles.h`) is still judged against the exe. The object keeps an exe-layout shell below 4 GB; its state lives in the owner. For a **twin row** the judge runs the C++ side as *import* (shell → owner), the row, *export* (owner → shell), and compares the shell bytes with the exe's run like any other memory (`tools/faultsim/judge/eps/patch_twin.py`). `moved_fields.tsv` is not used for a twin row.

**Adding a type table** (pilot: `tools/native64/types/OcclusionQuery.tsv`):
1. Write `tools/native64/types/<Type>.tsv`: `type`, `shell STRUCT SIZE` (the exe-layout struct), `native STRUCT` (the owner), one `field OFFSET SIZE SHELL NATIVE RULE` line per exe field, and one `row VA NAME make|use|end` line per row to judge as a twin. Rules: `copy`, `ptr->ptr[(BYTES)]`, `ptr->handle(OWNERS; SHELL; MARSHAL)`, `String->std::string`, `Array->vector(T)`, `ignore(REASON)`. Every byte of the shell needs exactly one field line; `ignore` needs a reason, and that reason is printed in every verdict of the type's rows. `end` rows (destructors) may carry `mask(OFFSET SIZE: REASON)` for words the exe writes into the dying object.
2. `python -B tools/native64/marshal_gen.py gen` writes `src/x64/clean/own/native64/marshal_<type>.h` (`importFrom`, `exportTo`, the rows) and lists the exe bytes no rule covers.
3. In the owner's file: adopt through the generated import (`Owners<T>::adopt(..., importFrom)`, the one path) and register the rows: `const bool twinned = native64::registerTwin<Shell, Owner, native64::<Type>Marshal, &owners>();`.
4. `test_rules.py` runs `marshal_gen.py check` (the committed header is what `gen` writes; every shell byte has a rule: the static round trip) and `selftest` (plants). The judge itself checks `export(import(shell)) == shell` on every made-up start state of every twin row; a failure is a `diff` "twin round trip".

**What S3a (the first real pilot, 20.12) added:**
- *Export writes back every owner there is*, of every type, not only the one of `this`. A row may make its object itself (its address is the answer), or change another object's owner. The judge forgets all owners before each run, so the owners there are belong to this run.
- *`ptr->handle` adopts*: an object with no owner yet is imported by its own marshaller. Include the header after the shell structs and owners it names.
- *Settings types*: a table with `fixed VA SIZE EXE-NAME NATIVE copy` lines instead of shell and fields, for words of the exe's fixed data that moved into one owner object. Register it with `registerFixed`, and name it in `registerTwin<..., FixedTwin<...>>` of every type whose rows touch it. `row` lines of such a table are rows with no object. The words go back only in a run that took them in, and the reset forgets the settings, too: otherwise every twin row of every other type writes the defaults over them.
- *A row of other code that calls a moved row* (BA5610 calls buildGrid) gets a `row` line, too. Without it the owned words never reach the shell on the C++ side.
- `tools/checks/native64_unit.py --selftest` (in player.py) runs all rules and the life of the first native object without the game, with 7 plants.

**What S3b (the second pilot, clouds, 20.12) added:**
- *`Array->pointers(T; room)`*: the game's array of `Ref<T>` (pointers to objects that stay shells) -> the owner's `OwnedVector<T*>` plus its `room` (the capacity word, kept by the native code with the game's growth rule). Import checks every item against the known blocks; export gives back the same count, capacity and items, the block grown through the game's own `Array::reserve`; `emptyPointers` empties the three words. The exe's allocator order is reproduced only for a row that grows the list at most once between two allocations of its own: a row that makes several puffs and grows the list in between is judged `equal` only where the block comes out at the same place.
- *`through(FINDER)` on a row line*: the row's `this` is another object that holds shells of the type (a Cloud holds its kind, a Sky its clouds). `native64::registerThrough<Shell, Owner, Marshal, &owners, &finder>("FINDER")` imports every shell the finder lists; export is the same as for every twin row.
- `tools/checks/native64_unit.py --selftest` now also runs the puffs of a cloud (growth of the room, the exe's larger-of-two, the game's qsort, taking a kind over, the list in the shell and back, ending) with 7 more plants.

**What S4 (the fixed pools, pool 1 = the curves' pool F8D344, 20.12) added:**
- *A pool as an owner*: `own/effects/curve_pool.cpp` keeps the book of the exe's `Pool128x16` (blocks, free stack of each, the game's room for its list of blocks, a generation for every place) in owner memory; the 12-byte curves stay in the game's heap below 4 GB (particle kinds point to them with 32-bit words). The twin of it is written by hand (`own/effects/curve_pool_twin.cpp`: the table language has no rule for a list of blocks that each carry a free stack): import = the exe's pool object and the free stack and count of each block, export = the same back, the list grown by the game's own `Array::reserve`; the export keeps the registers of the row (its answer in eax). Its rows are every function that takes or gives a curve.  A judge start with valid pool states: `tools/faultsim/judge/starts/setup_zero_pools.cpp` (a pool the game could hold, each made-up curve a place of its own).
- *Retired ranges* (`tools/checks/retired_ranges.tsv`, `retired_ranges.py --selftest`, run by player.py): the exe's fixed data that moved into an owner is `retire()`d by the owner's file; `own/shared/retired_watch.cpp` has a stop mode (`retiredStopNow()`, `BSP_RETIRED_STOP=1` in a test flight): the pages of the range lose all access (PAGE_NOACCESS / PROT_NONE), a touch of a retired byte ends the program with exit 86 and a line `retired NAME ADDR read|written by FUNCTION called by ...`, a touch of a neighbour on the same page goes through. The check holds the list against the machine code (every function of the exe that holds an address of the range is a readable row of ours, or dead) and builds the real code with its page closed (`tests/limits/curve_guards_test.cpp -DRETIRED_STRICT`): the unplanted code passes, a taker left on the old pool is stopped and named. The judge does not close pages: the exe's own code runs on them there and the twin export writes them.

- *Weapon twins* (`Gun`, `Projectile`; `o4fs45`): the import takes an object only when it knows the class (class tables) and the links back to the object, as the running game needs it. No made-up state passes, so every row that takes an object has a valid start: `tools/faultsim/judge/starts/setup_weapon_twins.cpp` (half of the cases are built by the exe's own constructors, half are made-up words with the identity of a class; `weapon_bodies.h`). `test_rules.py` fails when a `use` or `end` row of the two tables has none.
- *`meetCallees`* (`own/native64/marshal.h`, `judge/eps/patch_twincall.py`): a row of ours that calls a function of the exe by its address. In the game a callee that touches a moved word is a row of ours, too. In the judge it is the exe's code and works on the shell. So the words of the owners go into the shells at the outermost call that leaves our code, and come back behind it. Every type of the tables meets the callees by itself; `M::covers(owner)` names the marshaller that fits when two share an owner (`ModeMarshal`).
- *Every other row* (`judge/eps/patch_twinall.py`, `o4fs48`, 20.12): a row without a table line runs the same way, so the words it writes into an owner are compared, also when the run throws or ends the program. An `ownerStop` in our code shows its reason (`our owner code: ...`). A table row whose C++ is off in `replace.ini` is a diff (`OFF in replace.ini`): the game would run the exe's code while the state lives in the owner.
- *Starts win over the variation of globals* (same patch): the judge varies the globals a row reads before a hand-written start runs, so a global the start sets keeps a value the game can have.
- *Camera steps*: `build_judge.sh` rewrites the guest calls of the shared headers of `src/game` with the port's own `subst_guestfn.py`; without it they jump into 32-bit code. The starts (`setup_cameras.cpp`) give each camera the table of its class, else `own/camera64.cpp` only runs the translation.
- *`copy(LOW..HIGH)`*: a word the native code uses as an index; the import refuses a value outside the range.

**INVALID-INPUT.** Before a twin case runs, the import checks every pointer it follows against the blocks the judge knows (made-up objects, the exe image, stubs, the stack, heap the judge handed out). A pointer into none of them (a float, a small number, `FFFFFFFF` that a made-up state put into a pointer field) makes the case INVALID-INPUT: the game can never hold such an object. The exe still runs (its behaviour on garbage is recorded, and the judge builds the next case from it), the C++ does not and nothing is compared: the verdict says `|invalid-input N (exe returned in R, stopped in S; first case K: why)`. It is never a real case: a row with only INVALID-INPUT cases is `nocase` and is listed by U3z (`grade/zero_case.py` tags it `invalid-input`), and its branches do not count for U6. `ORA_TWIN=0` gives back the old rule (moved fields not compared); `ORA_TWIN_ACCEPT=1` takes every pointer as known. Both exist for the plants only.

**One case on demand** (`patch_caseshow.py`): `ORA_CASE_SHOW=VA:K` (hex row, decimal case number from the verdict; `ORA_CASE_SHOW_OUT=FILE`, `ORA_CASE_SHOW_ALL=1` for every word of the made-up objects) with `judge test VA --n 40` prints that case's registers and arguments, the made-up objects with their start words, each callee answer per side, both call logs, how each side ended, every word either side wrote (`*` where they differ) and the verdict. `tools/faultsim/judge/case_show_check.py` checks a dump has all sections.

## Word watch (step 2b)
Finds code that still uses the old place of a word that moved into a 64-bit owner. The judge cannot see this: it copies the old words into the owner before each case.

- Build: `python -B tools/build/player.py --word-watch --jobs N`. All output lies in `out/pwatch` and `out/core_w_...`; a normal build has nothing of it.
- Package for a test PC: `python -B tools/build/pack_player.py LABEL --freeze out/pwatch/freeze --instruments`.
- The program writes `word_watch.log` beside itself (in the folder of the exe). It is made anew at each start, so copy it after each flight. Counts are brought up to date every ten seconds.
- List: `python -B tools/native64/word_watch.py out/pwatch/freeze/boot.map FLIGHT1/word_watch.log FLIGHT2/word_watch.log`. `FAULT` = read the old place while the owner held another value.
- Own test with planted readers: `tools/checks/word_watch_check.py` (runs with the other build checks).

## Lua heap twin (step 2b)

The exe keeps addresses in light userdata, our rows keep handles. The rows that reach one (list: `own/script/lua_handles_twin_rows.inc`) are twin rows of the type `LuaHeap` (`own/script/lua_handles_twin.cpp`, rule in `heap_exchange.h`).

- Before our run each address in the Lua heap becomes the handle of that object; behind it each handle becomes the address again. Then all bytes are compared with the exe, so a word is compared as "which object".
- A call by address runs the exe's own text in the judge, and that text takes a handle for an address. For the time of our run the four functions that read or write a light userdata answer with our rows, as in the game (`answerTheFour`).
- A run that stops in the middle (the exe throws or ends the program, too) is put back as well: twin mode 8, judge o4fs46 (`judge/eps/patch_twinstop.py`). So are places that no table reaches any more.
- Lua makes a place nil by its type alone, so the old word stays in it: a handle there is put back, too.
- A script never gets a bare object (o4fs49, `judge/eps/patch_gamestates.py`): the judge's entities are tables with the object in `Ptr` and `Pointer`, as in the game. Proof in the exe: light userdata comes from A67BE0 alone; its callers in the game (6B8406, B6664F, B6756A) put it into a field at once, and the only function that leaves one on the stack (6B8160) has no caller.
- A crash at a small address such as 00006001 is a handle taken for an address: a reader past the table, which would crash the game, too. `tools/checks/lua_handles.py` fails on such a reader before any judge run.
- Another object, or none, gives another address: a diff. A bare address that our run wrote past the table comes back with all bits turned over: a diff.
- An object that our run ended gives its old address, as in the exe's heap. The mark of `package.require` is left alone.
- No case is left out: a made-up start state without a whole Lua state has nothing to exchange.
- A row that reads a light userdata and is missing in the list meets bare addresses and finds no object: a diff, never a silent pass.
- Plants: the lines `judge: ...` of `tools/checks/lua_handles.py`.
