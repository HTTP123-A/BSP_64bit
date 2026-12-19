Retired 18.12 (cleanup lane "gameold", after the one-tree change B10.81): 365 files of src/game that the x64 player does not compile.
Their path here = their old path below src/game. Restore with git mv if a tool turns out to need one.

Why they were dead: the player's BSP_SRC is staged from src/game through src/game/vendor_map.tsv (tools/build/stage_bsp_src.py, 1379 mapped files).
These files had no map row, so they were never staged and never compiled. They were the old 32-bit / hybrid module group, listed only in
src/game/modules.json (210 modules) and read only by tools/build/wrap.py (called only from tools/_retired/build.py), tools/pull (pull from the two older trees,
generated modules.json) and, as a plain source scan, by abi_check.py / exe_names.py (the scans simply have fewer files now; the player build and the
mapped files are unchanged: stage output byte-identical, see the commit message).
Includes of the 64-bit tree resolve to their own copies in src/x64/clean/own (same names, e.g. ai/*.h, mission/*.h, script/lua64/*).

KEPT in src/game (build data, read by tools/build): src/game/exe/ (exe.tsv, the headers made from it, raw/generated/value baselines, vendor_keep_int.txt)
and vendor_map.tsv. tools/build/tree_drift.py (run by player.py names) now fails when any other unmapped file appears in src/game.

Also retired with them: tools/build/wrap.py -> tools/_retired/wrap.py, tools/pull -> tools/_retired/pull (both only served modules.json / the old trees).
