<!-- status: done (archived 2026-12-22, finished work) -->
# Ship wake S0 + S1: how to turn it on and what to look at (15/12/2026)

Status: **built, never run.** Compiled and linked on the main PC (build only). No game was started, nothing was installed into `out\game`.
Design: `ship_wake_design.md` (same folder). Code lives in the guest64 tree `MOD\agents\sub\autotrain_x` (branch auto/X):

| Part | Files | Commit |
|---|---|---|
| S0 module `ship_wake` | `clean\own\fx\ship_wake.cpp/.h`, `clean\modules.json` | 3125bcbff |
| S0 packet (shared) | `renderer\src\host_dx11\ship_wake_packet.h` (OP 0x1B2, caps bit 128) | 24a18df3d |
| S1 renderer | `renderer\src\host_dx11\bsp_r4host_wake.inl`, `bsp_r4host.cpp`, `lib\bsp_r4lib_impl.inl`, `ocean_v5\ocean_v5_game.hlsl`, `renderer\build.py` | 24a18df3d |

The `BSP_Source\src\platform\render\host_dx11` copy is NOT changed (the guest64 renderer is built from `autotrain_x\renderer`).

## Tóm tắt (cho chủ dự án)
- Mặc định TẮT. Tắt thì hình giống hệt hôm nay: shader biển dùng đúng bytecode cũ (đã so: fxc ra cùng một file).
- Bật cần 3 thứ: module `ship_wake` (gửi danh sách tàu), biển V5 (`ocean_v5=1`) và `ocean_v5_wake=1` ở bộ vẽ.
- Chưa chạy được ngay: còn thiếu MỘT dòng trong `clean\replace.cpp` (tệp của agent khác), đã gửi yêu cầu.

## 0. One thing still missing before a run
`clean\replace.cpp` (owner: agent ad7c1bdc5eb3436e8) must call the module once the function table is final. Without it the module is
linked but never runs (the log has no `ship_wake:` line). The change requested (inside `namespace x32`):
```cpp
void count_calls_install();                                               // count_calls.cpp
void ship_wake_install();                                                 // own/fx/ship_wake.cpp: wraps 0x4C40A0 (ship list for the wake), off unless [ship_wake] enabled=1
void ship_wake_none() {}
#pragma comment(linker, "/alternatename:?ship_wake_install@x32@@YAXXZ=?ship_wake_none@x32@@YAXXZ")   // a clean.lib without the module still links
...
    count_calls_install();
    ship_wake_install();
```
Why there and not a REPLACE row: 0x4C40A0 already belongs to `lua_cpp` (on in the player build). The module goes round whatever runs there
(`wrap_fn`), so it must come after `replace_install` has set the final row; it adds no row and does not show in "clean C++ twice".

## 1. Turn it on (in the run folder of a test, never in out\game)
1. Build: the train / package must contain `clean\obj\ship_wake.obj` in `clean.lib` (`python -B clean\port.py build ship_wake`, then the
   usual `port.py lib`), and `bin\renderer\bsp_r4.dll` from `python -B renderer\build.py` of commit 24a18df3d or later.
2. Module switch, `clean\replace.ini` of the run (packaged game: `bin\clean\replace.ini`; start.exe copies it to `logs\clean` at every start):
   ```
   [ship_wake]
   enabled=1
   ```
   No section or `enabled=0` = off (the player build has no section, so it is off).
3. Renderer, `boot\d3d9.ini` of the run, `[d3d9]` section (renderer=2, in-process): `options=ocean_v5=1,ocean_v5_wake=1`
   Optional: `ocean_v5_wake_oldtrail=60` (share of the game's own 2D trail, %), `ocean_v5_wake_gain=300` (slope x3, the physical amplitudes
   alone are nearly invisible), `ocean_v5_debug=14` (flat colours: red = wake foam, green = slope, blue = inside a ship's wake footprint).
   Note: the player's start.exe rewrites `bin\boot\d3d9.ini` without `options=`, so the player build has no V5 ocean at all; a test must use
   the test runner's run folder (autotrain `game.py` / `run_lock.new_run`, then append the line). renderer=1 (bsp_r4host.exe) takes it only
   through `--v`; the `[v]` keys of bsp_ultra.ini are a fixed list in src32 `r4_vini.h` that was not changed.

## 2. Log lines that prove each part
- boot log (guest64.log): `ship_wake: on, the ship list follows every 004C40A0`, then in the mission `ship_wake: first list sent, frame N, K ships,
  nearest record X Z speed S m/s length L beam B`. Check: speed in m/s (top speed Fletcher ~18.8, Iowa ~17), length/beam = class values.
  `ship_wake: off (...)` = switch not read; no line at all = replace.cpp does not call it yet.
- bsp_r4lib.log: `ship wake (S1): on, old trail 60%, slope gain 300%`, `ship wake: first list ...`, `ship wake: ready (PS ... bytes)`,
  `ship wake: ocean draw 1 frame N: K of M ships, nearest D m ...`, at the end `ship wake: N lists (0 refused), N ocean draws with the wake`.
  `(ocean_v5_wake is off: not drawn)` after the first list = host switch missing.

## 3. What to look at (compare with CONTEXT\reference\ship_wakes 65 Iowa, 67 Burke)
- Own ship at full speed, camera from the side, low: white foam round the stem, a thick lacy band along both sides for about the front 60 %
  of the hull, breaking off at the shoulder; the sea surface near the bow catches the light (it is not flat any more).
- Same ship from above (map-like camera): the V of the Kelvin lines at ~19° each side (narrower for PT boats), short thin foam crests on the
  first two crests of each line, a stern wash about one beam wide that widens and fades behind.
- `ocean_v5_debug=14`: the blue footprint must sit on the ship and point backwards from the bow. If it is offset or rotated, the position or
  forward axis read in S0 is wrong (write down the ship class and the offset).
- Faults to watch: foam on land or in harbours (ships slower than 1 m/s send nothing), wake of sunk ships (dead ships are left out), a wake
  that jumps when the camera moves (would mean the 16 nearest change every frame), a wake left behind after leaving a mission (the list is kept
  1800 frames; a paused game sends no list).
- Off check: `ocean_v5_wake=0` (or the module off) must give the same picture as today's V5 ocean, pixel for pixel.

## 4. Cost
Not measured (no GPU run on the main PC). Expected from the design: 0.08-0.15 ms GPU at 1080p on an RTX 3060/4060 laptop, CPU < 20 us per frame
(64 ships read, one 2 KB record). The wake PS is 58,940 bytes against 48,000 for PS_OceanV5 (fxc: ~1,740 instruction slots); only pixels
inside a wake footprint run more than the ~6-ALU test per ship.

## 5. Lenovo run request (for agent ad7c1bdc5eb3436e8, after the replace.cpp line is in)
Gate "WAKE_S1", Lenovo only, one build with commits 3125bcbff + 24a18df3d + the replace.cpp line, two runs of the same plain mission
(IJN01 or USN15, own ship steaming, no big battle needed), 120 s each, `TRAIN_NO_LIMIT=1` (no 60 fps cap) for the frame times:
1. **ON**: run folder `clean\replace.ini` + `[ship_wake]` / `enabled=1`; `boot\d3d9.ini` `options=ocean_v5=1,ocean_v5_wake=1`.
   Ship to full speed (key W / max telegraph), then screenshots: (a) camera at the side of the own ship, low, bow in view; (b) camera from
   above (map view or top camera) showing the whole ship and ~5 lengths of wake; (c) the same two with `ocean_v5_debug=14` added to options.
2. **OFF**: same build, same mission, `[ship_wake] enabled=0`, `options=ocean_v5=1,ocean_v5_wake=0`; screenshots (a) and (b) at the same moment.
Report: fps and ms per frame of both runs (mean, 1 % low, the r4 line `ms a frame`), the `ship_wake:` lines of guest64.log, the `ship wake:` lines
of bsp_r4lib.log, the screenshots. Pass: no fault/STOP, both runs end normally, ON slower than OFF by at most 0.5 ms a frame, the footprint
of view 14 on the ships. A STOP naming `ship_wake` = switch it off and send me the log.
