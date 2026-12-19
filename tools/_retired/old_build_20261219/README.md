# tools/_retired/old_build_20261219: entry points of the pre-player.py build, moved 19/12, not deleted

All four worked only on the output of the root build.py (retired 17/12, see ../README.md): out/bin/bsp64.exe, the old package layout (start.exe + bin/boot.exe).
- `package.py`: made out/package/BSP64 from out/bin (and compiled src/start/start.cpp). Replaced by tools/build/pack_player.py (via tools/build/product.py).
- `run.py`, `gate.py`: headless single-mission runner and five-mission gate for out/bin/bsp64.exe. Replaced by the gate scripts (out/gate_short, tools/lenovo, tools/win4060, tools/faultsim).
- `test_boot_template.py`: checked the retired template src/start/boot.ini and start.cpp (now src/_retired/old_build_20261219/start). The live template is src/x64/package/boot.ini.
Moved back they only work from their old path (they locate the repository from their own folder).
bspx: `pack` without --player/--train and `gate source` pointed at package.py / gate.py and now say so instead of running.
