Retired 19.12 (lane B, B10.91): the whole of src/platform (render, windows, audio, films) = the old BSP_Source copy of the 64-bit host/renderer/imports that
the old root build.py (now tools/_retired/build.py) compiled and that tools/_retired/pull refreshed from guest64 as a periodic import.
The player build (tools/build/player.py, src/x64/renderer/build.py, stage_bsp_src.py) never compiles or reads it: the live copies are
  src/_retired/.../render/host_dx11  ->  src/x64/renderer/src/host_dx11 (and renderer/r4core.cpp, r4dll.cpp, src/shared)
  render/d3d9                        ->  src/x64/d3d9
  windows                            ->  src/x64/imports
  audio, films                       ->  src/x64/imports/audio, src/x64/imports/films
All of them have drifted from the live files (B10.90 found bsp_r4host.cpp differing). One path only (owner rule): edit src/x64, not this folder.
Nothing was deleted: restore with git mv if a tool turns out to need a file. tools/build/tree_drift.py fails the build if a second copy of a live
renderer/host/imports source (same file name) appears outside src/x64.
