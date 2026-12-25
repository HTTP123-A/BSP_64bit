# Retiring bsp_guest.exe: measured roadmap

Written 23.12.2026 on branch `retire` (from `b20rel` 0a47419eb, the B20.11 tree). Web row 27.

**Owner rule.** Features come first. This rewrite never blocks a release. It moves forward one subsystem at a time, inside the feature releases. Each release retires the translated code of the subsystems its features already touch.

**Done rule.** A step is done only when it is done on Windows and on Linux.

Short version in Vietnamese: today about 81 % of a battle's running work is our own C++ (63 % hand-written, 10 % ours in register style, 7.5 % hand ports that still use field numbers). Machine-made C++ that runs without the exe does about 19 %. Code translated from bsp_guest.exe at every build does only **0.4 %**: 220 functions ran, most of them 4-line jumps to imports. Another 13,175 translated functions are compiled but never ran in the flights. The plan has five phases: P0 freeze the generated code, P1 move the exe's data into our own tables, P2 rewrite the hot machine-made functions subsystem by subsystem with each release, P3 cut the cold remainder, P4 build and run without the exe.

> **Corrected 23.12 evening (branch `retire_g3_weapons`).** The first version said 34 % of a battle was translated code (1,893 functions). That was a counting fault, not a change in the game: `census.py` found our rows by reading the sources and knew one registration form only, so it missed 4,100 rows (`X64_GUI_ROW`, the `src/game` hook tables, the `MEMBER`/`ROW`/`CDECL` macros). 1,673 of the 1,893 functions already ran our C++. The census now takes the rows from the game itself (`G64_ROWS_LIST`, here flight L2011_ROWS of the B20.11 package) and refuses to run when a known row is not counted (`tools/retire/rows_on.py --selftest`).

## 1. What bsp_guest.exe still does

`tools/lifter/patches/image.py` makes `out/bsp_guest.exe` from the original `bsp_hybrid.exe`. It adds 41 patched places and x86 stubs at 0x1252000, compiled from `image/stubs.cpp`. That image is used in three ways:

1. **Code generation at every build.** `core_c.py gen` runs `tools/lifter/gen_all.py` and `gen_more.py`, which write `out/gen`: 306 files, 3,250,376 lines, 97 MB, with 71,415 lifted function bodies. `k2` then cuts 27,815 unreachable bodies (K2) plus 1,158 guest-off bodies and 219 cascade bodies (G1). The result is `out/k2gen`: 2,863,883 lines, 88 MB, compiled into `game_core.lib`. `k2gen.py` also reads the image itself (`K2_IMAGE`) to find pointer tables.
2. **Image at run time.** `runtime/rt.cpp load_image()` copies the whole image into the guest space at 0x400000. On Windows the image comes from resource `BSP_GUEST` of the player exe; on Linux it comes from a file. The sections it fills:

   | Section | Range | Size |
   |---|---|---:|
   | .text | 0x401000– | 9.3 MB |
   | .rdata | 0xCE2000– | 1.2 MB |
   | .data | 0xE08000– | 64 KB initialised + 2.7 MB zero |
   | .rsrc | 0x10A0000– | 1.6 MB |
   | .ultra / .ultra2 | 0x122F000– | old exe patches and the image stubs |

   Every lifted function, every machine-written row and many hand-written rows read tables, strings, vtables and constants there.
3. **Checks on exe bytes.** The 39 BSP_Source modules (`S_(...)` site rows) compare the entry bytes of the functions they take over. `patches/check.cpp` checks the 41 patched places. Both read guest `.text`.

## 2. Measurements

### 2.1 Method

**Static census.** `tools/retire/census.py` takes every exe function and records:
- the lines of its lifted body in `out/gen`;
- whether K2 or G1 cut it;
- the C++ row that `config/game/replace.ini` turns on there, using the rules of `tools/checks/enabled_rows.py`, plus the row's file;
- a guessed subsystem;
- the static references of its compiled lifted body into .rdata, .data and .bss.

**Count flights.** The flights used the B20.11 package on the A40 under Wine/DXVK (`a40_fly.sh`, `A40_COUNT_KEEP=1`). This was a logic-only run, so it gives no fps and no pictures. The file `boot\count_calls.txt` contained `*` plus all 69,671 addresses of `g_table.cpp`. `count_calls.cpp` counts whoever runs at each address: our row or the translation. That made 69,762 counted functions per run.
- **Battle:** USN10 and USN15, complete (title, profile, load, 180 s of mission, result, quit).
- **Boot, menu and load:** IJN12, IJN01, IJN08 and USN20. All four STOPped at about 10 s, while loading, at `DamageableClass_LoadModelResource` → `BSP_ResourceManager_LoadAndCache` (null+4), called from `weapon_gun_setup/loadShots`. USN10 and USN15 on the same machine are clean. **Likely cause, not verified:** the A40's `game/` data is older than what B20.11 expects. Re-sync before trusting IJN flights there. Calls were still written at the STOP, so these runs count title, menu and the start of loading.
- `tools/retire/hot.py` and `final.py` produced the tables below. The executed list per subsystem is in `docs/roadmap/retire_executed_lifted.tsv`.

**Limits of the numbers.**
- A count is a call through an exe address: a dispatcher slot or a K3 direct call. Work that our C++ does inside itself is not counted, so the share of hand-written code is a **lower bound**.
- "Work" means calls × lifted body lines. It is a proxy for time, not a timing. `time_calls.cpp` times at most 96 functions on one thread, so it does not fit a census.
- The subsystem is a keyword guess from the function name, falling back to the majority of its lifted callers.
- "menu" includes the battle HUD screens.

### 2.2 How much is ours today

**Lines of source.**

| Code | Lines | What it is |
|---|---:|---|
| Hand-written C++, `src/x64/clean/own` (not generated_/lanec_/auto) | 257,191 | ours |
| Hand-written C++, renderer, imports shims, d3d9, boot, runtime | 194,480 | ours |
| `src/game` readable files (BSP_Source era modules) | 405,672 | mostly ours. Partly cleaned decompilation; never audited file by file |
| Machine-written readable C++, `own/generated_*`, `lanec_*`, `auto*` | 989,634 | translated from the exe by tools; runs without the exe at build time |
| Lifted-style C++ checked in (`src/game/*_lift`, `lift/`, files full of `c.eax`/`m32(`) | 820,404 | translation of the exe |
| `out/gen`, regenerated from bsp_guest.exe at every build | 3,250,376 (2,863,883 compiled) | translation of the exe |

**Functions** (71,415 lifted bodies).

| What runs there | Functions | Lifted-equivalent lines | Ran in the 6 flights |
|---|---:|---:|---:|
| Our C++ (`own/`, readable `src/game` modules; includes guest-off) | 12,948 | 875,994 | 4,153 |
| Our C++ on the exe's registers and stack (lua64, crt_*, hot_*) | 263 | 20,503 | 120 |
| Hand port with field numbers, `e.r32(gun + 0x3F4)` (`src/game`) | 1,283 | 219,940 | 604 |
| Machine-written row (`generated_*` / `lanec_*` / auto) | 15,231 | 1,175,298 | 4,484 |
| Row whose file was not found (almost all switched-off network) | 575 | 21,408 | 25 |
| **Lifted, compiled, no row** | **13,395** | **381,847** | **220** (8,947 lines) |
| Cut by K2 (unreachable), no body | 27,677 | 297,503 | 0 |

**Running work.**

| Origin | Battle, calls | Battle, work | Boot/menu/load, calls | Boot/menu/load, work |
|---|---:|---:|---:|---:|
| Our C++ | 52.5 % | 63.3 % | 17.4 % | 20.8 % |
| Our C++ in register style | 10.4 % | 10.0 % | 17.0 % | 19.5 % |
| Hand ports with field numbers | 12.2 % | 7.5 % | 13.8 % | 11.8 % |
| Machine-written C++ | 19.1 % | 18.7 % | 51.8 % | 47.8 % |
| **Lifted from bsp_guest.exe (`out/gen`)** | **5.8 %** | **0.4 %** | **0.0 %** | **0.0 %** |

**Reading.**
- Code made from bsp_guest.exe at build time does 0.4 % of a battle. The 5.8 % of calls is one import jump (`00C2DFCE`, 69 million calls, 4 lines).
- 13,175 compiled lifted functions never ran in these flights. They are a matter for P3, not for P2.
- What is left to rewrite is machine-written C++ (18.7 %) and the hand ports with field numbers (7.5 %). Neither needs the exe at build time; the point of rewriting them is readable code of our own.
- The row list comes from Windows B20.11; the counts from the A40 run of the same package. A row that wraps the exe's function (an instrument) counts as ours.

### 2.3 Data of the image that is still read

These dependencies are **static**. No dynamic page census has been run yet; P1 W1 does that.

| Dependency | Count |
|---|---|
| Named in `src/game/exe/exe.tsv` | 10,225 .rdata variables, 596 vtables (.rdata), 509 .data variables, 2,741 .bss variables, 101 .ultra variables + 9 .ultra functions |
| `var::` / `vtable::` uses in our C++ | 8,801 in 701 hand-written files; 27,003 in 2,788 machine-written files |
| Raw hex addresses into .rdata/.data/.bss | 56,582 in 351 files, almost all `src/game` BSP_Source lift files; 1,504 in 163 machine-written files |
| Compiled lifted bodies that name image data (first census, 17,748 bodies; 4,353 of them have a row, not recounted) | 9,271 name .rdata (17,211 references); 420 name .data; 1,797 name .bss |
| Reads of `.text` as data | the `S_()` entry-byte checks of the 39 BSP_Source modules, `patches/check.cpp`; the lifted image stubs live in .ultra2 |

.bss is only zero memory and needs nothing from the exe. The real work is .rdata: vtables, strings, float and double constants, lookup tables, jump tables, plus the 64 KB of initialised .data.

### 2.4 By subsystem (battle, USN10 + USN15): what is not readable yet

Every function with its share: `docs/roadmap/retire_rewrite_rank.tsv` (hottest first); the 220 translated ones: `retire_executed_lifted.tsv`. "Ran" counts all six flights.

| Subsystem | Machine-written: ran | battle work | Ports with field numbers: ran | battle work | Still translated: ran | Hottest to rewrite |
|---|---:|---:|---:|---:|---:|---|
| ai | 157 | 6.20 % | 16 | 0.05 % | 0 | GunBot_LeadAimTick (2.12 %), Matrix_BuildOrthogonalScaledAffineInverse (1.28 %), GunBot_MuzzleSolutionAimTick (1.01 %) |
| platform/crt | 157 | 2.12 % | 88 | 3.14 % | 45 | FrameClock_SampleRawTimestamp (1.71 %), _malloc (0.63 %), FrameJobPool_Enqueue (0.55 %) |
| ships | 371 | 1.38 % | 98 | 1.54 % | 0 | UnitInstance_UpdateShipMotion (0.39 %), ShipAiAvoidZoneSearcher_FreeBearing (0.31 %), UnitInstance_Update (0.30 %) |
| render | 308 | 2.02 % | 73 | 0.75 % | 20 | Matrix_BuildLookAt (0.55 %), Camera_GetViewMatrix (0.29 %), StructuredReader_ReadRawBytesDebitActual (0.27 %) |
| scene | 933 | 2.21 % | 97 | 0.49 % | 11 | MemoryStream_Read (0.97 %), StructuredNode_ReadRawBytes (0.20 %), SceneTokenizer_PeekToken (0.16 %) |
| effects | 201 | 2.25 % | 8 | 0.25 % | 1 | RegisteredType4Effect_Update_Provisional (0.96 %), MaterialEffect_DispatchEntry (0.72 %), UnitDamageSmoke_Tick (0.15 %) |
| menu | 732 | 0.58 % | 39 | 0.30 % | 17 | 00C07C00 (0.16 %), Vector2f_Length (0.10 %), GuiWidget_SetVisible (0.07 %) |
| script | 322 | 0.65 % | 12 | 0.00 % | 2 | NativeString_Resize (0.55 %), AwardTracker_TriggerHint (0.03 %), LuaReader_StoreValue (0.03 %) |
| sound | 164 | 0.18 % | 37 | 0.32 % | 66 | SpatialSoundEvent_Update (0.21 %), SpatialSoundChannel_Update (0.08 %), UnitInstance_UpdateEngineAudio (0.07 %) |
| physics | 114 | 0.28 % | 6 | 0.15 % | 5 | Vector4f_Transform (0.14 %), Vector2f_LengthWithCutoff (0.07 %), Math_MaxFloatByRef (0.06 %) |
| save | 41 | 0.32 % | 13 | 0.01 % | 4 | ShipAi_BuildThrottleCostProfile (0.32 %) |
| ocean | 36 | 0.29 % | 7 | 0.01 % | 0 | UnitInstance_UpdateBowWave (0.10 %), UnitInstance_UpdateSternWave (0.09 %), Vector2f_ComponentMinimum (0.03 %) |
| weapons | 70 | 0.06 % | 49 | 0.13 % | 0 | MCatapult_PoseLaunchingPlane (0.04 %), HudWeaponGroup_GunSightStatus (0.04 %), UnitInstance_WeaponDirectorDirect (0.02 %) |
| planes | 66 | 0.03 % | 14 | 0.13 % | 0 | PlaneSet_CopyInlineRecords (0.05 %), Plane_IntersectSegmentCrossingHeight (0.04 %), PlaneSet_GetFlags (0.02 %) |
| unassigned | 398 | 0.00 % | 16 | 0.12 % | 37 | StepJobInterpolation_Run (0.06 %), PhysicalDirectory_Exists (0.04 %), owner_restore_visibility (0.02 %) |
| network | 190 | 0.04 % | 12 | 0.06 % | 3 | SessionMessage_CreateFromBitStream (0.05 %), ShipAi_SyncStateToCurrentCommand (0.01 %) |
| mission | 142 | 0.08 % | 7 | 0.00 % | 7 | CommandControllerBase_Update (0.03 %), UnitHeadingCommand_SetLimitedTarget (0.02 %) |
| camera and input | 82 | 0.02 % | 12 | 0.02 % | 2 | Game_RecordActionDeadlines (0.01 %), XInputDevice_Value (0.01 %) |

The subsystem is still the keyword guess of 2.1: the gun crews (`GunBot_*`) stand under AI, and `00872790` (an effect) lies in `generated_weapons`.

## 3. Phases

The estimates are in **agent-days**: one Claude 2 or Codex job working a day, including its tests. Wall-clock time depends on how many jobs run in parallel.

### P0: freeze the generated code

The build stops reading the exe to make code. The exe is still needed at run time.

**Work**
- Snapshot what `core_c.py gen k2` makes today: `out/k2gen` (306 files, 2.86 M lines, 88 MB of text, roughly 10–15 MB compressed), `g_table.cpp`, `g_k2dead.cpp`, `x32lift.h`, and the pointer-table result `k2gen.py` takes from the image (new file `k2_tables.tsv`). Write a manifest with the sha of each file, the exe MD5 (70602C3A…) and the lifter commit.
- `core_c.py frozen`: copy from the frozen store and check the manifest. This replaces `gen`; `gen_all.py` and `image.py` are no longer part of a normal build. `k2gen.py` works on the frozen sources with `k2_tables.tsv` instead of `K2_IMAGE`. New G1 cuts (`guest_off.tsv`) and K4 cuts (P3) keep working.
- The Linux build takes the same frozen sources for its core.
- The lifter is frozen too. From now on, a bug in translated code is fixed by an own row only.

**Where the frozen code lives:** a **private** store, such as a private submodule or repository, or LFS on a private remote. It must not go into the public tree (see section 5).

**Gates**
- `core_c.py compare`: every member of `game_core.lib` built from the frozen store equals the gen-path member after masking. On Linux, `objdump -d` of `core.a` is equal.
- One Windows flight and one Linux flight of the release.
- `tools/build/player.py` refuses to run gen unless `--regen` is given.

**Estimate and risk:** 2–3 agent-days. Risk low. The build also gets shorter (no 3.25 M-line gen).

### P1: the exe's data into our own tables

**Work**
- **W1, measure.** Experiment build, run on the A40 (Wine) and on the native Linux host (big or pctest): after `load_image`, make the image pages inaccessible. On first touch, log the page, read or write, and the guest or host caller, then restore the page. Flights: USN10, USN15, boot and menu, plus one IJN mission once the A40 data is re-synced. Output `data_touch.tsv` (range → readers). 1–2 days.
- **W2, a data blob in place of the image.** `exe_data.py` takes from the user's exe only the ranges that are read (.rdata, the 64 KB of .data, the needed .rsrc, .ultra) and writes `exe_image.bin` plus a manifest. The runtime maps that blob; .bss is plain zero memory; .text is no longer mapped, so any read of it faults with a name. This is still made from the user's exe at build or install time and is not shipped in git. 2–3 days.
- **W3, replace data by meaning**, in order of who reads it:
  1. the 596 vtables, generated from our row tables (address → function) at the same addresses;
  2. float and double constants, turned into named `constexpr` values in the subsystem headers (CONVENTIONS rule 2 already asks for this);
  3. strings (class names, Lua names, file names), moved into our own string tables;
  4. lookup tables (curves, sine and wave tables), moved to `.inc` tables with a test that compares them with the exe bytes; the exe is read in tests only;
  5. `S_()` entry-byte checks and `patches/check.cpp`, removed module by module once the row is ours; `image/stubs.cpp` rewritten as own rows.

  8–12 days.

**Gates**
- `data_check.py` (new; Windows and Linux): every byte our tables put into guest memory equals the exe's.
- The page census of W1 shows no reader left in a range once it is replaced.
- Windows and Linux flights of the release.

**Estimate and risk:** 11–17 agent-days. Risk medium: a wrong constant gives subtle behaviour, so tables must be byte-checked before flight.

### P2: hot and feature-touched functions that are not readable → hand-written modules

This phase rides with releases. Each group below is **one job**, a Claude 2 or Codex worktree with files disjoint from the other groups, so several groups can run in parallel.

**What every job delivers**
- Its subsystem's hottest functions from `retire_rewrite_rank.tsv` (and any left in `retire_executed_lifted.tsv`) as readable own rows (CONVENTIONS: names, units, no raw addresses).
- Any `generated_`/`lanec_` row its feature edits, rewritten readable.
- `guest_off.tsv` lines for the rows that now always run, so their translated bodies are cut (G1).

**Diff test per row (both platforms)**
- capture_calls replay (fault sim) runs the translation and our row on the same captured state.
- Outputs must match within the owner's tolerances: ULP, or ±15–20 % for behaviour; bit-exact only for formats and save files.
- One Windows flight and one Linux flight (L20 line) of the mission that uses the subsystem.

**Profiling and censuses:** run them on the strong Linux machines (A40 under Wine for full missions, big or pctest for the native host), never on the laptops.

| Group | To rewrite: functions that ran (machine + ports) | Share of battle work | Of these at 0.05 % or more | Rides with | Status |
|---|---:|---:|---:|---|---|
| G1 menu + HUD | 771 | 0.88 % | 5 | rows 3, 5, 18, 28; side-campaign crash | **in progress**: Claude 2, worktree `C:\BSP\w\rwmenu`, branch `rwmenu` |
| G2 effects | 209 | 2.50 % | 8 | rows 2, 7, 13, 23, 26; SAM-hit explosion bug | **in progress**: Claude 2 |
| G3 weapons + gun crews | 119 | 0.19 % | 0 | row 24, row 20, SAM bug | **in progress**: branch `retire_g3_weapons`; the gun crews are counted under G10 |
| G4 ocean | 43 | 0.30 % | 2 | rows 2, 26 |  |
| G5 render | 381 | 2.77 % | 10 | rows 1, 16, 21, 26 |  |
| G6 scene | 1030 | 2.70 % | 11 | rows 15, 20, 23 |  |
| G7 sound | 201 | 0.50 % | 4 | AA audio, sfx layer |  |
| G8 script / Lua glue | 334 | 0.65 % | 1 | rows 19, 4 |  |
| G9 platform/CRT | 245 | 5.26 % | 14 | none |  |
| G10 units: AI, ships, planes, physics | 842 | 9.78 % | 29 | rows 8, 9, 14, 17, 18 (Kate), 25 | hottest group |
| G11 meta: mission, save, camera/input, network | 499 | 0.55 % | 1 | rows 4, 19 |  |

**Totals:** 5,088 executed functions are not readable yet, but only 86 of them do 0.05 % of a battle or more, and those 86 carry 21.7 of the 26.2 points. Rewrite those first; the rest is P3b. The earlier estimate (40–55 agent-days for 1,800 "lifted" functions) no longer stands; a new one needs the pace of the first groups.

**Risk:** medium. Hot paths such as particles, guns and draw calls are frame-time sensitive, so each group also gets one frame-time flight on the 3080 (`perf` rows).

### P3: cold leftovers

**Work**
- **K4 census.** The count flights of §2.1, widened to every mission (about 40), every menu page (campaign, side campaign, skirmish, options, save and load), the training rows and the post-war units. Run on the A40 and on Linux. 2–3 days of automation, then repeated each release at no extra cost.
- **K4 cut.** A lifted function that no flight ever ran is cut like K2: its entry becomes a STOP that names the address (`K4_COLD_CALL`). First in one canary release, flown on both platforms and played by the owner. A STOP is not a crash fix to patch over: the job writes that function as an own row, using the captured call. 1–2 days for the cut, then **10–15 agent-days** of rare paths as they appear.
- **Cut from this census alone:** 13,175 functions and 372,900 lines, most of them unassigned helpers.

**Gates:** K4_COLD_CALL = 0 in every flight of two releases, on both platforms.

**Estimate and risk:** 13–20 agent-days. Risk low to medium; a STOP is loud and names the function.

**P3b (optional):** the machine-written C++ rewritten readable. That is 15,232 rows (1.18 M lifted-equivalent lines), of which 4,484 ran. It is not needed to retire the exe, because these rows do not read the exe at build time. It only matters for "all code is ours", which is the legal question of section 5.
- Executed rows first: about 50–75 agent-days.
- Never-executed rows: cut by K4 rather than rewritten.
- Everything: 150–250 agent-days.

### P4: build and runtime without bsp_guest.exe

**Work**
- The build drops `image.py`, the lifter, the frozen `game_core` and the `BSP_GUEST` resource. The dispatcher table is made from our rows only.
- `load_image` becomes: reserve the guest space, load our P1 tables, reserve .bss.
- Imports are bound from our own table instead of the exe's IAT (`rt.cpp bind_imports` reads the PE header at 0x40003C today). The `eh/` tables of lifted code disappear with the lifted code.
- One exe (ROADMAP note of 15.12: launcher + boot + guest become one program).

**Gates**
- A build on a machine that has **no** `bsp_hybrid.exe` (Linux big as CI: no `assets/ref/bsp_hybrid.exe`) produces a game that runs.
- The 10-mission set on Windows and the L20 set on Linux, with behaviour metrics within tolerance of the last guest build.
- The page census shows no read below 0x1261000 except our own tables.

**Estimate and risk:** 5–8 agent-days. Risk medium-high: hidden readers of exe bytes (EH, IAT, Lua glue). This is why P1 W1 measures first.

**Still there after P4:** the 32-bit guest memory model (layout-exact `Legacy32_` structs, the guest heap, Lua in guest memory). It does not need the exe. Moving objects to 64-bit memory is a separate plan (`object_census.py`, step 2).

### Totals

| Phase | Agent-days | Risk | Depends on |
|---|---:|---|---|
| P0 freeze the generated code | 2–3 | low | — |
| P1 exe data → our tables | 11–17 | medium | P0 (W1 can run now) |
| P2 hot functions → hand-written, by subsystem | to be re-estimated (see P2) | medium | parallel with P1; G1–G3 in progress |
| P3 cold cut + rare paths | 13–20 | low–medium | the K4 census; after most of P2 |
| P4 no exe at build or run time | 5–8 | medium-high | P1 + P2 + P3 |
| **Total without P3b and P2** | **31–48** | | P2 re-estimated after G1–G3; it is not needed to retire the exe (its rows do not read it at build time) |
| P3b machine-written → readable (optional) | 150–250 | low | after P4, or per feature |

## 4. Order inside the feature releases (proposal)

| Release | Retire work riding with it |
|---|---|
| B20.12 / L20.12 | P0 freeze; P1 W1 page census on the A40 and big; G1 menu (rwmenu) merged when it passes |
| next | G2 effects (with the SAM explosion fix and fire teams), G3 weapons (with the missile rows), G4 ocean; P1 W2 data blob |
| next | G5 render, G6 scene, G7 sound; K4 census automation |
| next | G8 script, G9 platform/CRT, G10 units; P1 W3 vtables and constants |
| next | G11 meta; K4 canary cut |
| next | P1 W3 rest; K4 cut for good |
| next | P4: a build without the exe, on Windows and Linux |

**Rules for every release**
- A group that is not finished stays in its worktree; it never holds a release back.
- `retire_executed_lifted.tsv` and the census are refreshed at each release, with a count flight on the A40 (Wine) and the L20 build.
- The web row 27 shows: lifted share of battle work (0.4 %), number of executed lifted functions left (220), and phase.

## 5. Legal angle (not legal advice)

- **Machine-translated code is derived from the original exe:** `out/gen`, the `src/game/*_lift` files and `generated_*`/`lanec_*`. That stays true when it is frozen, checked in, or renamed. Hand-written replacements with our own structure and names are ours. The more a rewrite only re-spells the lifted text, the weaker that claim is.
- **The player package embeds `BSP_GUEST`,** a patched copy of the original exe, until P4. Each package therefore contains the original program. Keep packages to players who own the game.
- **The frozen code of P0 and the data blob of P1 W2 are derived too.** They belong in private storage, or are regenerated from the user's own exe. If the GitHub repository is or becomes public, the `generated_*`/`lanec_*` folders and the lifted `src/game` files already in git raise the same question today.
- **After P4 the game still needs the user's install** for models, textures, sounds and Lua scripts, so a player must still own the game. The original exe would no longer be read at build or run time.

## 6. How to repeat the measurements

```
python -B tools/build/core_c.py gen k2                      # out/gen + out/k2gen (or P0's frozen store later)
python -B tools/retire/census.py . OUT ROWS_LIST [GEN_OUT]  # OUT/census.tsv; ROWS_LIST = logs\rows_list.txt of a tools/win4060 flight of the same package;
                                                            # GEN_OUT = the folder with gen/ and k2gen/ (default out)
# count flight: boot\count_calls.txt = "*" + every address of out/k2gen/g_table.cpp, in BSP64/logs_disk/boot on the A40;
#   A40_PKG=pkgs/NAME A40_COUNT_KEEP=1 bash a40_fly.sh NAME "mission=USN10;play=180;end=1" "" "until:screen open:90" key:13 \
#     "until:signed in as:90" key:13 "until:MISSION start:900" "until:MISSION RESULT:1800"   -> runs/NAME/calls.txt
python -B tools/retire/hot.py OUT/census.tsv GEN_OUT calls_*.txt   # executed lists, hottest lifted, subsystems (writes census.tsv.sub.json)
python -B tools/retire/final.py OUT/census.tsv calls_*.txt   # the tables of section 2
python -B tools/retire/rank.py OUT/census.tsv docs/roadmap --battle calls_USN10.txt calls_USN15.txt --boot calls_IJN*.txt calls_USN20.txt
                                                            # retire_executed_lifted.tsv, retire_rewrite_rank.tsv
```
