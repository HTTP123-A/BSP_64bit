# Stock vehicle rebuild, v5 (24.12.2026)

`bash unit5.sh UNIT [r|p]`: refine -> c_lod (Blender) -> post -> build -> dds -> bright_fix -> check2 -> game_validate.
`r` (default) starts at refine, `p` at post. It ends with DONE only if check2 says RESULT PASS, no plant is NOT CAUGHT and game_validate ran;
otherwise it prints FAILED and exits 1. Run at most two at once (about 1 GB each). `us_apc` is made by apc.py.
Paths: paths5.py (job folder D:/BSP_work/vehtex). Config: `<unit>/cfg.json`, keys v2 < v3 < v4 < v5. `v5.hooks` replaces `v4.hooks`.
After an edit of clean5.py or refine.py a unit needs `r`; `p` does not pick it up.

## What was wrong in v1-v4

| Seen | Cause | Fix |
|---|---|---|
| Torn shards over the vehicle at every distance (jeep, both ambulances) | build.py put the full-size LOD2 in the far item (`:lod 4`, `:Layer4`). The game draws that item on top of every LOD | the far item holds one 1 mm triangle inside the axle housing (build.py) |
| LOD1 / LOD2 shredded on all 7 Tripo units | UVs were dropped before the decimation and copied back from the nearest point, across atlas islands | c_lod.py keeps the UVs through weld + collapse |
| Crosses and stars broken or missing on LOD1 / LOD2 | decals were laid on LOD0's surface; LOD2 had none | post.py drapes them on each LOD's own body, on every LOD |
| Fold in a roof cross | a grid point exactly on the mirror seam hit no triangle | edge tolerance in post.py `surface()` |
| White gun and ammo box (AA truck) | kept stock texture name without an extension | build.py `texname()`. Seen dark in game (A40, 24.12) |
| See-through between the road wheels on LOD2 | round3.py left the hull plate out of LOD2 | plate on every LOD |
| Spikes on the Ka-Chi's LOD2 | thin rods collapsed by the decimation | post.py removes them with the check's own rule |
| Dark patches, pads under decals | clean5.py (its header explains it) | |

## check_lod5.py

Hooked into check2.py (EXTRA). Alone: `python -B check_lod5.py --mmod X --tex DIR [--plants]`, `--selftest [--dir OVERLAY]`, `--raw` for numbers.

| Check | Limit | Why this limit |
|---|---|---|
| torn UV area, all LODs | 1 % | v5 at most 0.34; v3 LOD1/2 80-99 |
| colour against LOD0, LOD1 / LOD2 | 6 / 12 % of samples off by > 25/255 | v5 at most 1.6 / 2.9; v3 36-45 / 41-53 |
| free-standing spikes, length sum | 0.2 m | v5 0; the 25-blade plant gives 5.7-7.2 m; Ka-Chi LOD2 had 5.4 m before the fix |
| surface off LOD0 (6 cm, LOD2 15 cm) | 1 / 1 % | v5 at most 0.2; the plant gives 2.3 or more |
| far item surface | 1 cm2 | v5 0.0; v3 430 000-840 000 on the ambulances |
| see-through area against LOD0, worst of 5 views | 1 / 3 % | v5 at most 0.02 / 1.6; Ka-Chi LOD2 without the plate 7.1; v3 LOD2 up to 21 |
| decals outermost, on every LOD LOD0 has them | 97 % | v5 100; v3 73-94 on LOD0, 79-89 on LOD1 |
| texture names have an extension and a file | all | v3 AA truck fails |

Density is always compared with LOD0's median: in v3's LOD1 most triangles are torn, so its own median hid the fault.
Limits of the check: colour and torn UV cover only the Tripo body, not the kept stock crew and guns. No spike check for faces under 12 cm.

The AA truck's v4 hook arch4 is off in v5 (`v5.hooks = []`, `v5.arch = null`): it caused the flat patch, the door spikes and the lost front arch seen in the A40
flight. The v3 gap above its tyres is therefore back (open), and check_arch4 does not run for it.

Copies of the unit settings used for the 24.12 build: `cfg/<unit>.json` (the pipeline reads `<job folder>/<unit>/cfg.json`).
