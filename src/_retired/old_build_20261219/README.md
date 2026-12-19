# src/_retired/old_build_20261219: sources of the pre-player.py build (root build.py layout), moved 19/12, not deleted

- `runtime/` (was `src/runtime/`, all files except `x32lift.h`): the guest runtime of the old whole-program build (boot, eh, crt2008, patches, mem, paths, rt, quit ...).
  Its includes (`boot/main.cpp` still includes the platform/ headers that were retired earlier) cannot compile any more. The live copy of this runtime is `src/x64/runtime` + `src/x64/{boot,eh,imports,d3d9,patches}`.
- `start/` (was `src/start/`): the old launcher (`start.cpp`), `boot.ini` template and `README_x64.txt` that tools/package.py packed. The live package texts are `src/x64/package/boot.ini` and `README.txt` (tools/build/pack_player.py).

Stays live, NOT moved:
- `src/runtime/x32lift.h`: tools/build/core_c.py copies it into the core build and tools/build/player.py CORE_IN hashes it (moving it would change the core step's stamp).
- `src/entry_x64/common/*.h`: 12 files, every one a row of src/game/vendor_map.tsv (entry_ipc.h, world_link.h ...); the staged tree includes them.

Proof (19/12): stage_bsp_src.py output sha256 identical before/after, tree_drift ok, player.py names() ok. See tools/_retired/old_build_20261219/README.md for the tools side.
