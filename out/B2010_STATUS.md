# B20.10 integration (branch b20_10, worktree C:\BSP\w\b2010)

Base: b20_9 125a32812. Nothing was pushed, installed or flown, and no game ran.

## Merged
| commit on b20_10 | branch @ head | notes |
|---|---|---|
| 030eec619 | mslgrp 2ffc3d017 | missile keys 5 / 6 / G for planes and submarines, pad B = IC_MSL_CYCLE, Ohka; keys_patch IC_MSL_* rows; sub_keys_patch.py. Clean |
| 0c063925b | locfix 29a3033dc | raw keys in bsp_* languages: lockit/bsp_<x>.lan0 English fallback + check R1 (data-side, layer 22). Clean |
| 37c0170d3 | newmis a7055b8cf | tools/newmis (Savo IJN, River Plate RN, Post-War P02), flights NEWMIS.sh. Clean |
| 232c337dc | (this branch) | newmis `--in-place` as a build_release step before loc; loc takes `<stage>/*_loc_rows` (newmis translations survive layer 22); newmis GAME = env BSP_GAME |
| 06016ae6c | b209fix 833418b3d | main-menu STOP fix (Lua errors logged, lua_index_check, sfx_layer without the (352, 1) line). Clean |

## Build
`BSP_GAME_EXE=C:/BSP/BSP_Source/assets/ref/bsp_hybrid.exe BSP_DLSS_SDK=E:/BSP_cold/thirdparty/dlss python -B tools/build/player.py --no-checks` at 06016ae6c: **EXIT=0** (out/b2010_build.log).
modules 3248 units failed 0, runtime 51 failed 0, clean.lib left out none, renderer code 0, link code 0, privacy 0 tracked lines. boot.exe 139,638,784.
The fresh worktree needed out/prebuilt/env64.txt (copied from b209; the first try failed on it). MOD_CHANGES.tsv: `port.py changes` gives no change (378 rows).

## Data: D:\BSP_work\b2010\data_B2010, id **B2010-acf2eb9f3eb4** (1199 files)
`build_release.py --out D:\BSP_work\b2010\data_B2010 --id B2010 --torpedo-fix --stock-upgrade-v2 --sfx --fireteam --plant` (scale_release_stage, REPO = this tree), EXIT 0, frozen. sfx from C:\BSP\w\sfx f058e12c6.
- Keys: IC_MSL_ASM / SAM / CYCLE rows in IG_SHIP, IG_SUBMARINE, IG_PLANE, IG_BOMBER; pad B on IC_MSL_CYCLE; Controls rows in keyboardsetup.lua. keys checks + plants pass.
- New layer sub_keys (sub_keys_layer.py): smartweapons.lua key 5 (IC_MSL_ASM) = submarine missile, key-1 listener off; K1-K3 + 4 plants + 2 tool plants.
- New layer 23 newmis (newmis_stage_layer.py) after layer 21, before loc: N1-N8 PASS, 21 plants. Layer 21 checks read newmis_input (21's own output); O2c allows newmis' 6 side-label records (DECLARED_REWRITES).
- **PW02 is in group 4 (Side Missions - Allies), not group 6**: the data menu has 5 groups (trainrow's data layer training_group_layer.py is not in build_release, so there is no group 5 either), and the C++ has a row only for group 5 (kKeyTraining 6), none for group 6. A group-6 PW02 would be unreachable.
- loc (layer 22, this tree): R1 + E1 + all plants pass; bsp_<x>.lan0 fallback in every language.
- O1/O2 order (27 steps, 19 constraints), E1 kept_effects, S1 streams, X1-X3, L1 lua_index_check (294 files, 0 findings): PASS.
- diff vs data_B209 (`diff_release.py`, D:\BSP_work\b2010\diff_vs_B209.txt/.tsv): 39 differences, 0 unexplained: 24 loc (.lan0/.lan0x fallback, .lan + CJK/Thai atlases with the newmis texts), 11 newmis, 2 keys (IC_MSL rows), 1 sfx (deviceclasses.lua without (352, 1)), 1 sub_keys.

## Not done
- trainrow data layer (Training row is invisible in B20.9 / B20.10 data) and a Post-War row (group 6) in the C++.
- post-war MMODs (agent a8fc...) swap not done.

## Flights (hidden; never on the main PC while the owner plays)
- Boot to the main menu on every machine (b209fix; the B20.9 data STOP).
- MSL_PLANE.sh (BSM01, F-15 keys 6 / G / 5 / 1); msl3 (TRN9, ship groups 6 / 7); a Typhoon / Akula / Kilo mission: key 5 fires one missile, key 1 does not; pad B cycles.
- NEWMIS.sh <package> D:/BSP_work/b2010/data_B2010 (WW2SAVO, WW2RPLT, PW02); check PW02 under Side Missions - Allies, labels "Allies" / "Japan & Axis", translated in ja / vi.
- Language boot with a saved bsp_ja / bsp_vi: no raw keys (globals.kilometer, ijn01.dlg_25_frag1) at start.
- Everything with `--data D:\BSP_work\b2010\data_B2010\overlay`.
