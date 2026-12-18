Retired 18.12 (lane E-b, after the one-tree change B10.81): 37 files of src/game that have a same-named file in the one tree (src/game/vendor_map.tsv
lists the live copy; vendor content won every diff) and that nothing reads: no module of src/game/modules.json names them as source or extra, and no
file of src/game includes them. They are not staged into the player build (stage_bsp_src.py) and were never part of it after the one-tree change.
Their path here = their old path below src/game. Restore with git mv if a tool turns out to need one.

NOT moved (kept on purpose, 25 more same-named dups and 350 files with no vendor partner at all): they are still used by the old module manifest
src/game/modules.json (210 modules, read by tools/build/wrap.py and abi_check.py) or included by those sources (e.g. src/game/ai/ai_tasks.cpp includes
ai/ai/a3_tasks/*.inc), or they are data of the build tools (exe/exe.tsv, the baselines, vendor_map.tsv, modules.json). Retiring that island is one decision
for the owner together with wrap.py / modules.json (tools/build/tree_drift.py still reads the retired vendor/bsp_src and prints {}).
