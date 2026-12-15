# guest64: state, 14 Dec 2026, about 18:45 (lead: agent ac7923f4728669bf8, coordinator: main)

## Rules now
- No new boot.exe, powershell, tasklist or taskkill on the main PC until main says so. boot_tbe 32080 and boot_tbf 3220 are stuck in the kernel since 18:20 (ended by TerminateProcess(self, 99), the time limit, with all threads running).
- Never end a boot.exe from outside: set its stop event and wait.
- out\game and the Steam folder are read only. Nobody copies into C:\BSP\BSP_Source\out\game64 before the owner's yes.

## Proven (see git log)
- Five missions (IJN01 IJN15 IJN30 USN15 USN20), 300 s each at x2, one process, no fault: exact translation, clean off.
- Tag B2 (a2d32f9, obj\b2_freeze, boot\b2_replace.ini): IJN01, IJN30, USN15 300 s at x2; USN15 + IJN31 60 s with the real exit, code 0; on LG menu Quit, Alt+F4 in the menu and in IJN31, code 0. B2 is NOT a release any more.
- no_statistics=1 with strip_metrics=0 (both on, or strip_metrics alone: STOP at the real exit, old clean.lib).
- No network: no socket, no network library (menu + exit, loading of IJN11).
- Other order IJN31 -> IJN11 -> IJN30: fine.
- Two equal runs differ in the last digits from step 19 on (probably the order of the worker threads): closed by order.

## Not proven
- On this PC: steer + fire with keys, mouse click in the menu (both clicks missed the entry by a few pixels), menu Quit. The title screen needs Enter before mission= starts.

## The 19:30 build ("train"), what goes in
- clean.lib with all 2,806 functions + hot_* + refined AI and camera + effects_clean + weapon_cpp + writer batches (off): from a0f46f1b8780224c2, with boot\train_replace.ini (one line per part).
- lua64, crt_memory, crt_text, crt_math, no_xlive_pipe, no_online_block on; crt_slow off: abf6504f95d1ffe16, committed. Exit through WinMain with them not proven.
- fast lifter: aa777bfb2bb3d0e36, only if the two call sites are fixed (IJN01 45 -> 20 ms a frame, his measurement).
- frame packet + renderer thread (a2a50363030b4973d): both are in and OFF. Packet on: frame_packet=1 in clean\replace.ini; thread on: render_thread=1 in boot\d3d9.ini. Use the renderer\bsp_r4.dll of this commit (python -B renderer\build.py).
  Packet compared in IJN11 and IJN01: 5.2 million objects, nothing in the battle differs. Thread: one run of IJN01 (40 s) only. Open: both on in IJN01 + USN15 at x2 with end=2, USN20 compared, time. Ready list of runs: obj\shot\b11.sh (first line "exit 1" blocks it).
- Renderer way out for quit.cpp: x32::ring::close(ms) in d3d9/ring.h, registered with quit_add("renderer"). Compiled, never run.
- One walk for the four shadow cameras: d3d9/next/cascade_walk.cpp on top of clean/own/hot_scene.h. Compiled, never run, not in the build.
- Sound and films: a1d8b415c6fb6fa45.
- NEW common way out: runtime/quit.cpp, linked in TRAIN1.
- Sound and films, commit ea060a8: x32::sound_stop(ms) in imports/live.h closes films, sound thread, mixer, device; boot\quit.cpp must call it. Compiled, never run. start.exe / probe.exe set the event Local\BSP_x64_stop_<pid>; boot.exe must create it (manual reset) and leave by itself.
- Mouse click in the menu on this PC: both clicks were aimed at the edge of an entry (pointer tip 3 px outside / in the gap). The step moves in multiples of 20 counts: move:-2400:-1200 w:1 move:320:180 hits MULTIPLAYER, the same numbers that worked on the LG. No sign of a DPI or window fault.

## TRAIN1 stopped 0.3 s after the start on LG (fault in the guard page of a new thread stack, on the creating thread). TRAIN1b = TRAIN1 + fix in clean/lowstack.h, linked 18:59, obj/train1b_freeze, NOT RUN YET. The lines below hold for both
- Tag TRAIN1 (9c2bd84). Files with checksums: obj/train1_freeze; link inputs: obj/train1_rt; package: obj/pkg/BSP64 (checked).
- On: exact translation, clean.lib of 18:42 with boot/train_replace.ini (3,633 functions on, 261 off), lua64, crt_*, online block, sound thread. Off: fast lifter (not linked), frame_packet, render_thread, luab, crt_slow, strip_*, ai_rules, shared_*.
- New, never run: runtime/quit.cpp (one way out, stop event Local\BSP_x64_stop_<pid>), runtime/mem.cpp (one reservation), eh/threads.cpp (stacks prepared by the creator).
- Measured by main: the two stuck programs hung at thread START, in their own VirtualAlloc2 / VirtualProtect calls, 15 threads at once. The kill only froze them.

## Next steps
1. LG: a0f46 (tests/eh/storm, menu + Quit, USN15, frame times), then a1d8b (IJN11 steer + fire, IJN31 + Alt+F4), then aa777 (TRAIN1 with the fast translation).
2. This PC, after the restart and main's word: python -B tests/eh/run.py o2; python -B tests/eh/storm.py; tests/boot/pc_test.py on a fresh copy of obj/pkg/BSP64 in obj/run/pc_b2 (title needs key:13 first; menu click: move:-2400:-1200 w:1 move:320:180); python -B tests/boot/train.py obj/train1_freeze/boot.exe obj/train1_freeze/replace.ini.
3. A part that fails: switch it off in replace.ini, repeat only that test, no new build (first effect_cpp, hot_draw, hot_scene, then weapon_cpp, camera64, the 22 AI lines). One report to main: verdict, off list, frame times, untested.

## 14/12 20:00 TRAIN1b on this PC
- storm 10x200 clean; menu Quit code 0 (visible); IJN11 visible: steer, fire, Alt+F4, gone < 10 s, code 0, sound peak 0.40 (PC muted); USN15 300 s x2 pass.
- considerUnit 522F10 (argument count wrong) stopped IJN01/15/30, USN20, IJN11: switched off in train1b_freeze + obj/pkg; repaired in source for TRAIN2. Four missions repeated: obj/train1b_c.out (script obj/t1b.sh).
- tests/boot/close_start.py kills the waiting box only; a pc_test whose game stopped early runs its remaining steps (up to 7 min): end probe.exe then.

## 14/12 20:30 TRAIN2 (tag TRAIN2, obj/train2_freeze, obj/train2_rt, obj/pkg/BSP64; TRAIN1b package kept in obj/pkg/BSP64_train1b)
- gate (tests/boot/train.py, automatic switching off): 60 s and 300 s x2 rounds, see obj/train2.out; nothing switched off.
- fast translation: TRAIN2 fast stops while loading (a536dc repairs), exact variant is delivered.
- one boot.exe needed 40-80 s from ExitProcess(98) to gone with four games on the graphics card: tests/boot/exit_watch.py + obj/vis3.sh measure it.

## 14/12 20:50 TRAIN2a = delivered (tag TRAIN2a, obj/train2a_freeze, obj/train2a_rt, obj/pkg/BSP64, list of checksums obj/pkg/BSP64_SHA256.txt)
- TRAIN2 + quit.cpp (all threads to normal) + threads.cpp (idle -> lowest). Menu click, menu Quit, IJN11 Alt+F4, stop event: gone 0.3-1.1 s after the end; IJN15 60 s pass; storm 10x200 clean. 300 s round: TRAIN2 (obj/train2.out).
- next build: fast translation only after a536dc says clean (pow fault, void functions that must leave eax), planes, ships, render+ocean, tests/argcount/argcheck.h.

## 14/12 22:04 TRAIN3 = installed as B4 (tag TRAIN3, obj/train3_freeze, obj/train3_rt, obj/pkg/BSP64, boot.exe md5 a6a08649051a6debe428a2567bca6571), render_thread=1, overlay=1
- 60 s and 300 s x2, five missions, pass; menu click, Quit, Alt+F4, stop event pass. Storm not repeated. Off: 00B1C4A0 007EE8B0 007EE2E0 007C16F0 007BCCF0 (repaired on branch train3, 1b10bbc, as is 006D0050: third argument missing, read only in multiplayer).
- physics (87 functions): tests/phys/phys.py, test exe obj/train3u_freeze (TRAIN3 + test code of boot/autostart.cpp), hidden, IJN11. Sinking: 3 runs off, 3 runs on, all exit 0, stern first, gone in about the same time; the list to one side changes from run to run with both. Breaking (0x814520, cargo ship moved before the bow): 1 run each, same course, exit 0. Pictures: obj/phys/heel.png, late_sink.png, zoom_break.png. NOT run with physics=1: the five missions of the gate.
- boot/train3_replace.ini now physics=1 for the next build. Whole or nothing: if the gate switches one function of it off, set physics=0.
- test traps: 0x6485A0 is no "select this ship" (ecx = control object); 0x926D90 way 0 removes a ship at once, deadly damage is virtual 1ACh; before 32 s of IJN11 the player's unit is the ship of the opening film.
- next build: automatic train (ad7c1bdc5eb3436e8) after C's timings. The fast translation stays out (decision of main, 23:30, see the end).

## 14/12 23:30 Fast translation (lifter_fast): closed by main, not in any build
- Why: the gain does not pay for a second translation to keep right. ms a frame on LG, fixed step, no frame cap, common = TRAIN2a. "best" = fastest round per 10 s of the mission, then the mean; "median" the same with the median.

| | hidden IJN01 best / median | hidden USN15 | picture IJN01 | picture USN15 |
|---|---|---|---|---|
| common (exact) | 9.06 / 10.91 | 9.38 / 10.66 | 20.9 / 25.3 | 23.1 / 28.4 |
| fast | 8.89 / 10.54 | 9.14 / 9.92 | 21.3 / 26.6 | 20.4 / 22.3 |
| + hot functions /O2 | 14.34 / 15.13 | 13.11 / 14.19 | - | - |
| + AVX2 | 9.11 / 9.84 | 9.30 / 10.58 | - | - |
| + LTCG | 10.80 / 12.21 | 9.12 / 11.16 | - | - |
| + PGO (AVX2, LTCG) | 8.89 / 9.29 | 9.14 / 10.26 | 24.5 / 27.5 | 21.6 / 24.7 |

- 3 rounds each (PGO with the picture 2). Equal runs differ by 20-70 %, so differences under about 10 % say nothing. The picture runs of IJN01 do not show the same scene in every run; at equal draws common and fast are equal.
- Clean with TRAIN2a (obj/train2a_fast3, md5 68e961b140cf1e42700541420cf025b6): IJN01 IJN11 USN15 IJN15 USN20 IJN30 300 s on LG, IJN01 + IJN11 300 s twice on the main PC, exit 0, no script errors. With TRAIN3 / B4 never run.
- To take it up again: python -B lifter_fast/link_train.py obj/<out> lib=game_fast2/game_fast.lib from=<train folder>; library new: gen_all.py, then build.py. lifter_fast/exact.txt = functions kept exact. TRAIN2a needs 00B6DC20 00B6DC00 00B74410 0041B290 006CF520 = 0.
- Check of the functions: lifter_fast/oracle_all.py (goes on where it stopped, obj/fast/all). Done: the first 4,000 of 26,643: 2,735 equal, 1,199 without a usable case, 32 different, 1 crash, 1 died. 12 of these looked at: 4 are faults of the test (the exact bodies differ too; its exe is bsp_hybrid.exe, without our patches), the others rounding or not repeated.
- Frame times: lifter_fast/lg_pair.py (runs on LG), lifter_fast/tools/iv.py (per 10 s), lifter_fast/tools/draws.py (per draws). Use a new name for every run: an old result file started a queue too early once.
- Not done: check for AVX2 at the start, values in registers across calls, direct calls, large pages. 37 % of the main thread's time with the picture was our renderer, 28 % Game_Render (IJN01): look there first.

## 15/12 00:20 sweep of 24 missions with B4 (third laptop, 120 s x2; tests/boot/sweep24.txt, sweep.py, sweep_table.py, sweep_sheet.py; results obj/sweep/Lap)
- 22 of 24 pass. USN19: RemoveListener 008C6990 without the null check of 0x1252BB6, stops when the mission is left. JM16: Loading_Start 008CC850, float turn[12] must be 16 (stack damaged). Both off in boot/train3_replace.ini, both missions pass with that; a0f46 repairs. B4 as installed has both faults.
- 6 missions in one process: pass, memory falls back at every menu, handles flat.
- guest memory: B4 has 1,791 MB; need at most TRN1 1,769, IJN38 1,756 (600 s: 1,759). runtime/mem.cpp now also takes the 1,536 MB above 2 GB when the lower part is full (3,327 MB). Tested with TRAIN3 + mem.obj: IJN38 600 s, 3 missions in a row, and 6 missions with G64_LOW_MB=400 (up to 1,356 MB above 2 GB): all pass. In the next build.
