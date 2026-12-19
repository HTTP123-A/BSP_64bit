# G2: one source tree builds the player program (lane B of step10_fast.md)

Written 15/12/2026 by the G2 agent. Read-only on autotrain_x, guest64 and BSP_Source main; the prototype lives in the git worktree `E:\g2_wt`
(branch `g2` of `C:\BSP\BSP_Source\.git`), every build output under `E:\g2_wt\out`. Nothing was installed, nothing was run, `out\game` untouched.

## 0. Result (prototype, branch `g2`, commits 2a162622 d0b1275e c92b7523)
`python -B tools/build/player.py` in `E:\g2_wt` (8 compilers, idle priority) rebuilt B10.11 from the repository alone:
2,482 modules / 2,515 units, 0 failed, about 10 minutes from nothing (pch on); 48 runtime units; clean.lib 2,515 objects, none left out; link 17 s.

| Output | vs B10.11 freeze (`autotrain\obj\trains\G17\freeze`) |
|---|---|
| `bsp_guest.exe` | identical bytes |
| `bsp_r4.dll` | identical except time stamp / PDB GUID (`/Brepro` build) |
| `boot.exe` | **same size (116,509,184), same section table, same 3,272 objects with the same symbol count each**; after masking time stamps and the PDB GUID, 446 bytes differ in 131 places, all from the build folder name: the wide path string of the tree in `.rdata`, the `?A0x<hash>` anonymous-namespace names in `.data` (MSVC hashes the source path), and RIP displacements in `.text` that point at those reordered literals |

Two findings on the way:
- **B10.11 linked `autotrain_x\game_core\game_core.lib` (sha256 `d16f2960...`, 15.12 14:27), not guest64's TRAIN3 library (`33f5d83b...`) that
  `autotrain\obj\core_ok.txt` names.** With the TRAIN3 library, `g_900.obj` has 218 symbols fewer and boot.exe is 0.9 MB smaller. `build.core()`'s
  ~~`copy_if_changed` trusts a digest remembered by size + date~~ (wrong: that memo lives only inside one process). **Solved 16/12:** the
  B10.x builds run `autotrain\obj\xbuild.py` / `xlink.py`, which replace `build.core()` by their own: run `obj\check42.py`, then copy
  `autotrain_x\core\game_core\game_core.lib` over the tree's. `autotrain_x\core` (untracked) is the autotrain coordinator's B10.1 fix for crash
  class 42 (CRASH_LESSONS.md), 15.12 14:25-14:27: guest64 lifter at **f89076c8c** + 77 table targets added to `lifter/extra_vas.txt` (never
  committed; now `vendor/core_d16f/extra_vas.txt` on g2) → `gen_more.py` (g_900.cpp only) → `core\cc.py` (cl -O1, `lib /out` replacing the
  one member `g_900.obj` in the TRAIN3 library). `tools/build/core_d16f.py` (g2) redoes it: g_900.cpp identical, g_900.obj identical except
  time stamp / object path / its .chks64 entry, and with the reference object the library is **bit-identical to d16f2960** once lib.exe's
  header date is set to 14:27:56. **33f5 vs d16f:** 303 of 304 members identical; in g_900.obj all 1,638 functions of TRAIN3 have the same
  instructions, d16f adds 75 lifted functions (the class-42 table targets; without them `rt::call` stops "no C++ there", e.g. 007CCBE0 on
  the Truk map) + 4 inline helpers, 218 more imports; one new function (00877C18) uses the post-TRAIN3 rule BF7420 → `cvtt` (4b6dc169e).
  So d16f is the right library for B10.x and `core_ok.txt` is the stale part.
- **port.py `entries()` only keeps `#line` file names that start with `"C`** (it blanks every other string literal), so the tree must be on drive C:
  or every `src` module silently gets 0 ABI rows (first prototype link: 1.85 MB smaller, 21 initialisers fewer). **Fixed on g2 (16/12)** in
  `vendor/autotrain_x/clean/port.py`: keeps the literal of a `#line`/`# N` marker on any drive, `"C"`, and blanks the rest (the old rule also
  parsed literals starting with "C as code). `tools/build/test_port_entries.py`: synthetic cases + `G2_REAL=1` all 39 src modules, same 1,746
  rows as the B10.11 rule on C:-rewritten text; player.py's drive rewrite removed. auto/X itself still has the old rule.

## 0b. Steps B, C, D done on branch `g2b` (16/12/2026, worktree `E:\g2b_wt`)
- **B:** `src/x64` = guest64 `auto/B1013` 3754c05f9 (B10.13) merged **with its 582 commits** (`git merge -s ours --allow-unrelated-histories` +
  `git read-tree --prefix=src/x64/ -u`; tree hash of `src/x64` = the tree of 3754c05f9). Why not `git subtree add`: same result, but no dependency on the
  subtree script; later auto/X commits come in with `git merge -X subtree=src/x64 <commit>`. The port.py fix of section 0 is applied to `src/x64`.
  `tools/build/player.py` builds `src/x64` (env `G2_TREE`, default) and compares with train G20 (`G2_REF`): 3,111 modules, 3,144 objects, 0 failed;
  **bsp_guest.exe identical, bsp_r4.dll identical (masked), boot.exe same size 122,237,440 and same 1,006,133 map symbols; 514 bytes differ, all from the
  build folder** (path literals of subai.cpp and of miniaudio.h's wide assert path - the reference object came from autotrain's shared cache, compiled in
  `...\sub\autotrain_wt`; `?A0x` names reorder data symbols inside 6 objects; pch symbol name; RIP displacements to those).
  autotrain's `TRAIN_TREE` is not used: `obj/xbuild.py` derives it from its own folder; player.py is the BSP_Source build.
- **C:** `tools/lifter` = guest64 f89076c8c + the 77 class-42 rows (`extra_vas.txt`, f32f4cb1) + BF7420 = cvtt (fecdd091); only paths differ.
  `tools/build/core_c.py`: `gen_all` at the ftol2 rule = 302/303 files of guest64 `game_core/gen` byte-equal (g_105.cpp: 8 extern lines in another
  order), `gen_more` = g_900.cpp 11346390.. (the class-42 one); compiled with the GEN flags: 302/304 members of d16f2960 identical after masking,
  g_105.obj same instructions + symbol set, g_900.obj equal after masking when compiled at the same path length (`core_d16f.py`).
- **D:** `tools/lifter/patches/image.py` with `BSP_GAME_EXE=<bsp_hybrid.exe MD5 70602C3A..>` writes `out/bsp_guest.exe` **identical to 0d5fa0cd**.
  The input exe is not in git (`assets/ref` is ignored); the prebuilt can go once every build machine has that exe.

## 1. How the player build B10.11 is really made today

The player `boot.exe` is **not** made by `autotrain_x\build.py` run by hand. It is made by autotrain's train "X":
`autotrain\obj\b1011_build.out` = `python -B autotrain/night/xbuild.py` (cwd `MOD\agents\sub\autotrain`), which runs
`obj/fillmod.py` (adds `clean/own/generated_*` files to `clean/modules.json`; 0 added for B10.11), then
`autotrain/build.py compile_step()` → `autotrain/compile_tree.py`, then `build.link()`.

| Input | Where | B10.11 version |
|---|---|---|
| tree X (clean/own 7,027 files, clean/port.py, replace.cpp, runtime, eh, imports, d3d9, patches, boot, renderer) | `MOD\agents\sub\autotrain_x` (junction to `E:\BSP_cold\...`), git `guest64/.git`, branch `auto/X` | **207a4e870** (20:30:41; B10.11 linked 20:31:35) |
| BSP_SRC: what `clean/port.py overlay` turns into `clean/gen_src` (1,363 files) | `MOD\agents\sub\world_readers\wt\src` = a worktree of **`C:\BSP\BSP_Source\.git`**, branch `world_readers_x64` | **25d6bca** (clean) |
| BSP_SRC32: ocean + shared for the renderer | `MOD\agents\sub\src32\src` = worktree of `C:\BSP\BSP_Source\.git`, detached | **05203d8** |
| `game_core.lib` (the lifted exe, 304 `g_*.cpp`, 71,417 functions) | made by the lead in `MOD\agents\sub\guest64` (`lifter/gen_all.py` + its `build.py`), for B10.x: TRAIN3 with `g_900.obj` replaced (autotrain_x\core, class 42), copied by obj\xbuild.py's `core()` | **d16f2960** (not tag **TRAIN3** = guest64 d139ccb, sha256 `33f5d83b13e9aa3b...` = `autotrain\obj\core_ok.txt`) |
| `bsp_guest.exe` | `autotrain_x\obj\bsp_guest.exe` (patched game image) | sha256 `0d5fa0cd00c40a48...` |
| toolchain | `autotrain_x\proto\env64.txt` | MSVC **14.44.35207**, SDK 10.0.26100.0 |
| switches | train `switches.ini` → freeze `replace.ini` (157,546 bytes; 11,954 `ADDR=1`, 819 `ADDR:module` rows of which 817 `=0`) | G17 freeze |

Note: `autotrain_x\game_core\game_core.lib` today has another hash (`d16f2960...`, 14:27); `build.core()` replaces it with guest64's at every link,
(16/12: wrong, see section 0: obj\xbuild.py replaces build.core(); B10.11 used d16f2960).

### 1.1 Compile commands (exact)
- **Modules** (2,482 entries of `clean/modules.json`, 2,272 hand-written `own`, the rest `src` modules wrapped by port.py; + `extra` sources as
  `x_<name>.obj`): `cl /nologo /c /O2 /GS- /EHs /std:c++20 /bigobj /fp:precise /w /FI<clean>\pre_x64.h /DBSP_LIFT_PLAIN_COUNTER=1 /DDCALL_ENABLE=0
  /DX64_PORT=1 /D_CRT_SECURE_NO_WARNINGS [/D module defs] /I<gen_src\inc>... /I<clean>` (port.py `flags()`), with a precompiled `pre_x64.h`
  (compile_tree.py: `/Yc` once per define set → `clean\obj\pch\<key>.obj`, `/Yu` for every module; the pch object is linked last).
  `src` modules: `cl /E` first, port.py `entries()` writes `clean\wrap\<module>.cpp` (ABI rows + `reg_site` registration), that file is compiled.
- **Runtime** (`build.py` `rt=` list: `runtime eh imports d3d9 patches boot clean`, `*.cpp` then `*.asm`, each folder sorted):
  `cl /nologo /c <src> /Fo obj/rt/<name>.obj -O2 -GS- -EHsc -std:c++20 -W3 -Iruntime`; `ml64 /nologo /c` for asm. 49 objects.
- **game_core** (prebuilt, guest64 build.py): `-O1 -GS- -EHsc -std:c++20 -Iruntime -w`, `g_table.cpp` with `-Od`.
- **Renderer** `renderer/build.py`: `/Z7 /Brepro /O2 /EHsc /W3 /utf-8 /MT` (+ `/std:c++17 /fp:precise` ocean, `/arch:AVX2` for ocean_avx2), lib + DLL link
  `/OPT:REF /OPT:ICF /PDBALTPATH:bsp_r4.pdb` → deterministic `bsp_r4.dll`.
- **Floating point:** the player build is MSVC only, `/fp:precise` for modules, default (= precise) for runtime and lifted code; MSVC does not
  contract a*b+c into FMA under these flags. `-ffp-contract=off` exists only in the Linux shadow/farm build (`tests/shadow/linux/prep.py`,
  `g++ ... -fwrapv -fno-strict-aliasing -ffp-contract=off -fno-tree-vectorize ...`). G2 must keep both flag sets unchanged; `bspx` (lane D) should
  carry them as data, not retype them.

### 1.2 Link (exact order; it decides the static-initialisation order)
`link /nologo /OUT boot.exe /DEBUG /PDB /STACK:67108864 /BASE:0x3F0000 /FIXED /DYNAMICBASE:NO /MAP /INCREMENTAL:NO /OPT:NOREF,NOICF`
then the 49 `obj/rt/*.obj` in `rt=` order (runtime/hostfn ... clean/lowstack), `game_core/game_core.lib`, `/WHOLEARCHIVE:clean/clean.lib`,
10 system libs, the pch object. `clean.lib` (port.py `lib`) = `clean\obj\<module>.obj` **in modules.json order** (modules whose `own` file is not
committed are left out), then the `x_*.obj` extras sorted.

Why the order matters: every module registers its rows from a dynamic initialiser (`x64_reg` in the wrap file, `Rep` constructors / `rep_own`
in own files). `replace_install()` walks `own()` in registration order and then `g_rep` newest-first; at an address with two rows on, the first
taken wins (B10.11 logs 2 such addresses, both `scene_kinds/typeName`). The `ADDR:module=0` pins make most doubles order-independent, but not all,
and `x32::at_install(..., line)` hooks keep their `main.cpp` order only through the `line` argument. So: same object order + same member order of
clean.lib + same modules.json order ⇒ same `.CRT$XCU` order ⇒ same winners.

## 2. How BSP_Source builds today
`build.py` (main e641aa1): `tools/lifter/gen_all.py` → `out/gen` (69,716 + 1,626 = 71,342 functions: newer lifter than TRAIN3, which has 71,417),
`tools/build/wrap.py` for **210** modules of `src/game/modules.json` (reorganised layout `src/game/<subject>/<module>`), the same MODULE/PLAIN/CODE flags,
**no** precompiled header, objects named `out/obj/<path with __>.obj`, link order = `ours` sorted by folder, extras, modules in modules.json order,
`out/gen` sorted; output `out/bin/bsp64.exe`, `bsp_r4.dll` (+ bink64.dll) from `src/platform/render` (retired 19.12, B10.91, to `src/_retired/platform_render_20261219`; the live renderer is `src/x64/renderer`, and `tools/build/tree_drift.py` now fails the build on a second copy of a live renderer/host/imports file outside `src/x64`). It is a periodic import ("Pull guest64 63bbfad,
BSP_Source 817f16c") of older states, not the player build.

## 3. Migration plan

Principle: **move first, verify bytes, then reshape.** Each step ends with a byte comparison against the previous step's output, so any change of
behaviour is caught on the main PC without running the game.

**Step A — vendor, unchanged (done in the prototype).** Add to BSP_Source:
- `vendor/autotrain_x/` = `git archive` of auto/X at the build commit (7,858 files, 69 MB; clean/own 38.6 MB). Later replaced by a real merge (B).
- `vendor/bsp_src/src/{modules,shared,dll,entry_x64/common,logic64/adapter32}` = `git archive 25d6bca` (1,377 files, 76 MB). These commits are already
  in BSP_Source's own `.git` (world_readers_x64), so this costs nothing in history.
- `vendor/src32/src/{modules/ocean,shared}` = `git archive 05203d8`.
- `tools/build/player.py`: stages `vendor/autotrain_x` into `out/player/tree___` (path padded to the length of the reference tree, 56 characters,
  so the one `__FILE__` string in boot.exe keeps its length), runs the **unchanged** vendored `clean/port.py` (overlay, build, entries) and the
  head of the vendored `build.py` (flags, `rt=` list, link line), reimplements only compile_tree.py's pch + cache wrapper (no shared cache) and
  port.py `lib` (the "committed" test = present in the vendored archive), links with the same response file order + `/PDBALTPATH` = the
  reference PDB path, builds the renderer with the vendored `renderer/build.py`, then compares.
- Prebuilt inputs, not in git yet: `out/prebuilt/game_core.lib` (tree X copy d16f2960, see section 0), `bsp_guest.exe`, `env64.txt`. Steps C and D remove them.

**Step B — make vendor/autotrain_x the live tree (with ad7c).** Hand-over day: ad7c commits on auto/X, the coordinator merges auto/X into BSP_Source
with history (`git subtree add --prefix=src/x64 <guest64 repo> auto/X`, or `git merge -s ours` + `read-tree --prefix` if a subtree is not wanted), and
from then on agents commit in BSP_Source `src/x64/...` only. `replace.cpp`, `pack.py`, `twicecheck.py` and the ship_wake module stay ad7c's files at
their new place until handed over (CODEOWNERS-style note in `src/x64/OWNERS.txt`). autotrain's `TRAIN_TREE` / `BSP_SRC` / `BSP_SRC32` environment
variables already let xbuild point at the new place: set `TRAIN_TREE=C:/BSP/BSP_Source/src/x64`, `BSP_SRC=.../vendor/bsp_src/src` for one
build and compare with the last auto/X build (same compare as below). The 56-character path trick is only needed for byte equality against an old
freeze; new builds compare against the previous build of the same tree.

**Step C — game_core from BSP_Source's lifter.** (16/12: the B10.x target is d16f2960 = TRAIN3 + class-42 g_900, recipe `tools/build/core_d16f.py`;
BSP_Source `tools/lifter` is older than both: no class-42 rows in extra_vas.txt, BF7420 still ftol2.) Generate `out/gen` with `tools/lifter` at the TRAIN3 inputs (lifter + patches + `runtime/x32lift.h`
+ `eh/resume.tsv`, `eh/entries.tsv` of guest64 d139ccb), diff the 304 `g_*.cpp` against `guest64\game_core\gen`, compile with the GEN flags into
`game_core.lib`, compare member by member with the TRAIN3 library (`lib /list`, then `dumpbin /rawdata` per member or the link result). Then move
BSP_Source's lifter to its newer state (71,342 functions) as a separate, tested change (that is G1's territory: lane A).

**Step D — bsp_guest.exe from BSP_Source.** `tools/lifter/patches/image.py` → `out/bsp_guest.exe`, compare with `0d5fa0cd...`; then drop the prebuilt.

**Step E — reshape (optional, after G3).** Fold `vendor/bsp_src` into `src/` (the port overlay becomes a one-time conversion: commit `gen_src` as source,
delete port.py's text rules), fold `src/x64/{runtime,eh,imports,d3d9,patches,boot}` into BSP_Source's `src/runtime`, `src/platform/...`; keep
`clean/modules.json` order as the link order (write it out as an explicit `link_order.txt` so a folder move cannot change it). Each move = one commit
+ byte compare with the previous build. The old 210-module `src/game` tree and `build.py`'s bsp64.exe path are retired when the player build is the
only one (they are an older snapshot of the same code; keep them on a tag).

### 3.1 How to prove equality
1. **Bytes** (strongest, used by the prototype): mask COFF TimeDateStamp, optional-header CheckSum, debug-directory time stamps, the CodeView GUID/age
   and POGO/repro entries; the rest must be equal, apart from what depends on the build folder name (measured: 446 bytes, see section 0).
   For an exact proof against a new build, build both from the same folder path (the coordinator's step B build vs the auto/X build), then the
   masked bytes must be identical. `bsp_r4.dll` is linked `/Brepro`: must be identical byte for byte.
2. **Layout** (when bytes cannot match, e.g. after a folder move changes `__FILE__` lengths): same section table sizes, `boot.map` symbol list in the
   same order with the same `lib:object` origin, and the same ordered list of `.CRT$XCU` contributions (= registration order).
3. **Run** (Lenovo only, never the main PC): the boot log of a plain start must say `clean C++: 24549 functions on, 134 off, 12 refused, 792 older versions
   not used` and `2 addresses with more than one row on` (both scene_kinds/typeName) with B10.11's `replace.ini`, then the usual tour.

## 4. Risks / open points
- ad7c works on auto/X right now (K1 41639418f, ship_wake 3125bcb..0d02dbadc are after B10.11). The vendored copy is B10.11's commit; step B must take
  the auto/X head of the hand-over day, not this copy.
- `obj/fillmod.py` (autotrain) edits `clean/modules.json` before each X build; it must run (or be folded into player.py) when generated modules arrive.
- `clean/own` files that are not committed are silently left out of clean.lib (port.py `lib`); after the move "committed" means committed in BSP_Source.
- The shared compiler cache of autotrain (`cache.py`, keyed by absolute command lines) is not used by player.py; a full player build from nothing
  took about 10 minutes at 8 compilers on the main PC (player.py keeps its own per-object command+source key; header changes are not tracked yet).
- `xbuild` reads `clean/replace.ini` only for twicecheck; the player `replace.ini` is the train's `switches.ini` (G17: 157,546 bytes), it must
  move with the tree (`config/player/replace.ini`) and be packed from there.
- BSP_Source `.git` hosts the worktrees of world_readers, src32, one64, lua_cpp, ... (`git worktree list`); never `git worktree prune` there.
