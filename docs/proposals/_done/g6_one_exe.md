<!-- status: done (archived 2026-12-22, finished work) -->
# G6: one exe (step10_fast.md day 4, lane B)

Written 16/12/2026 on branch `g2c`. Goal: the player gets **one program file** plus `bink64.dll` (LGPL, must stay a separate file with its source).
Today the package is `Battlestations Pacific x64.exe` (start.cpp, 194 KB) + `bin\boot.exe` + `bin\bsp_guest.exe` (12 MB) + `bin\renderer\bsp_r4.dll`
+ data (`bin\renderer\analysis`, `bin\clean\replace.ini`, `bin\imports\films\bink64`).

## Today: three processes, three binaries
1. `start.exe` (package/start.cpp): checks the folder and boot.ini, writes `bin\boot\live.ini`, `paths.txt`, `d3d9.ini`, rotates logs, copies
   `replace.ini` to `logs\clean`, starts `bin\boot.exe "<root>bin\boot\paths.txt"` with stdout/stderr to `logs\out.txt`, cwd `logs`,
   `CREATE_NO_WINDOW`, waits, watches `guest64.log` for a renderer that does not start, shows an error box (exit code, last `STOP:` line).
2. `boot.exe` #1 (boot/high.cpp `start_high`): starts itself again with bottom-up + high-entropy ASLR (host memory above 4 GB), waits, returns its code.
3. `boot.exe` #2: the game. `load_image(exe=)` reads `bsp_guest.exe` from a file (runtime/rt.cpp), `ring::start_lib` loads `renderer\bsp_r4.dll`
   (d3d9/ring.cpp, 8 functions by GetProcAddress).

## Plan: three steps, each one commit + byte/behaviour check, each switchable only while it is being proven

| Step | Change | Switch while proving | Proof | Then (one path) |
|---|---|---|---|---|
| G6.1 guest as resource | `bsp_guest.exe` linked into boot.exe as `RCDATA BSP_GUEST` (rc.exe, `.res` on the link line). `load_image("")` = the resource (LockResource, no copy of the file); `exe=` given = the file as today | `exe=` in paths.txt (start.cpp writes it today) | log line "image <resource>, sha256 0d5fa0cd.." equal to the file's; Lenovo: same boot log | start.cpp stops writing `exe=`, package drops `bin\bsp_guest.exe`, `exe=` stays for tests only if the coordinator wants it (else removed) |
| G6.2 launcher in boot.exe | start.cpp's work moves into boot.exe as the first-process role, merged with high.cpp: process 1 = launcher (checks, ini files, logs, error box) and starts process 2 with the ASLR attributes **and** the stdout redirection; 3 processes become 2. boot.exe links `/SUBSYSTEM:WINDOWS /ENTRY:mainCRTStartup` (no console flash), lies in the package root as `Battlestations Pacific x64.exe`; data stays under `bin\` | process 1 knows it is the launcher when no paths file is given (argv[1]); a paths file = test start as today (autotrain, probe, farm) | package on the Lenovo: plain start, Truk, menu; error boxes (missing game folder, renderer not starting) by hand-made broken folders | start.cpp + high.cpp removed; tests start the same exe with a paths file |
| G6.3 renderer linked statically | `bsp_r4lib.lib` linked into boot.exe; ring.cpp calls `r4_init`.. directly | `lib=` in d3d9.ini (a DLL path = old way) | ring log + pictures equal (SSIM) on the Lenovo; device-lost test `lose_frame=N` | DLL path and `bsp_r4.dll` removed |

Order: G6.1, then G6.2 (independent, both small), G6.3 last (blockers below).

## G6.3 blockers (found while planning)
- **Device lost:** `ring::restart()` makes a *new* renderer by loading a copy of the DLL under another name (`bsp_r4_again<N>.dll`), because the
  renderer keeps its state in globals and has no reset. Static link needs `bsp_r4::Close()` to really reset every global (renderer source, lane of the
  renderer owner) or a renderer object instead of globals. Without that, static = no recovery after a driver reset.
- **Name clashes:** renderer/build.py says why it is a DLL: the renderer and the clean/ modules share sources (ocean) and global names. Static link needs
  one copy of the shared ocean code (same version in both) or the renderer's globals in a namespace of their own. Measure first: link the lib into
  boot.exe once and list LNK2005 duplicates.
- boot.exe loads no Direct3D until a picture is wanted: with static link d3d11/dxgi become imports of boot.exe (delay-load them: `/DELAYLOAD:d3d11.dll
  /DELAYLOAD:dxgi.dll` keeps that).

## What does not change
`bink64.dll` stays a file (LGPL). `bin\renderer\analysis` (shader data), `bin\clean\replace.ini` and the game's own data stay files. The tests
(autotrain, farm, probe) keep starting boot with a paths file.

## Progress (branch g2c, 16/12)
- **G6.1 done (0ab435af):** `boot/guest.rc` + `build.py res()`; `load_image("")` = resource. boot.exe +12.2 MB `.rsrc` (bytes = bsp_guest.exe 0d5fa0cd).
  Risk to watch on the Lenovo: the image of boot.exe (fixed base 0x3F0000) now reaches 0x8366000, 12 MB more of the low 4 GB taken by the exe.
- **G6.2 code in (next commit):** `boot/launcher.cpp` (start.cpp + high.cpp), `runtime/home.cpp` (`x32::home()` = exe folder or `G64_HOME`) used by
  main.cpp, ring.cpp `out_path`, facade.cpp `d3d9.ini`, imp_films (bink64), imp_live (live.ini). Launcher role only when argv has no paths file,
  `boot.ini` lies beside the exe and `G64_HIGH` is not set: every existing start (start.exe, autotrain, probe, farm) behaves as before.
  The launcher writes no `exe=` (image from the resource), sets `G64_HIGH=1`, `G64_FIRST=<its pid>` (the stop event keeps its name for probe/start
  tools: they signal the pid they started), `G64_HOME=<root>bin\`. Console subsystem kept for now with `FreeConsole()`; `/SUBSYSTEM:WINDOWS` when proven.
  NOT done: the package layout (root exe = boot.exe, no start.exe, no bin\boot.exe / bin\bsp_guest.exe): pack.py / bspx pack, coordinator's call.
  NOT run: nothing of G6 has been started; compile + link only.
- **G6.3 measured (no code):** linking `bsp_r4lib.lib` into boot.exe (scratch link, out/g63) gives **no** LNK2005/LNK2019, and that is the
  danger: 240 non-template names are defined both in the renderer lib and in boot.exe's objects, and the linker silently takes boot.exe's copy
  (pulled renderer members: r4core.obj, ocean_host.obj). Most are the ocean code `bspo::` (x_ocean_scalar/sse2/avx2 of clean, from BSP_SRC 25d6bca,
  vs the renderer's from src32 05203d8) plus `r4::AlignUp`, `fp::SlotOffset`, CRT-like inlines. Before G6.3: one copy of the ocean code (same
  version and flags for both users) or the renderer's code in its own namespace; plus the device-lost reset above.

## Cleanup after the proof (branch `g6clean`, on top of g2d; merge only after the Lenovo gate of the G6 package)
One path, no switches:
- `package/start.cpp` and `boot/high.cpp` removed. Their work lives in `boot/launcher.cpp`: one helper `high_attributes()` for the second process; player start
  = `launcher_main` (checks, ini files, logs, message box), test start with a paths file = `start_high` (only the second start, as high.cpp did).
- `exe=`: ignored by boot.exe (one log line if a test still writes it); the game image always comes from the resource. `load_image(path)` keeps a file path
  only for the test programs (clean/tests, tests/d3d9) that link runtime/rt.cpp without boot.exe.
- `/SUBSYSTEM:WINDOWS /ENTRY:mainCRTStartup` (build.py): no console window; `FreeConsole()` removed. Tests that redirect stdout keep their output.
- Renderer: linked only; `static_renderer=` and `lib=` no longer apply to boot.exe. `bsp_r4.dll` is still built for replay.exe (tools), not packaged.
- Packages: `tools/build/pack_player.py` / `bspx pack --player` only the G6 layout; `src/x64/package/make_package.py` makes the same layout.
