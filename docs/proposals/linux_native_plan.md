# Native Linux player: from today to "the owner plays a mission on Ubuntu" (linux_p, 22.12.2026)

No Wine, no Proton. The older step plan and its measurements are in `MOD\agents\sub\linux_native\PLAN.md`
(steps N/R/P/B/K). This file replaces its order of work; its §3 (what is installed where) and §6–7 (how to run) still hold.

## 0. What "native player" covers today (measured)
| Part | State | Where it is proven |
|---|---|---|
| Game logic of a running mission | **yes, from a snapshot only.** The Linux host maps `bsp_hybrid.exe` with the oracle loader (`fn_ora`, one thread, no SEH dispatch), loads a memory snapshot that the Windows game wrote (B1040, IJN12 60 s) and steps whole frames. 30,114 C++ rows; 0 translated targets in the frame (A40 22.12, `NP_PROFILE=1`). | `a40_native_run.sh lin2_prof`: 200/200 frames, digests ecddf117 / a13dcfb4 = big = Windows path |
| Picture of the game | **no.** bsp_native draws a chart (ships as dots) from the frame's actor list, not the game's draw calls | native_check (actors > 0, read back equal) |
| DX11 host (our renderer) on Linux | **yes, for recorded frames:** DXVK-native, shader cache from Windows, `replay_linux` replays `trace.rec` | R3: A40 offscreen = Windows goldens (r3_check PASS) |
| D3D9 calls of the game -> r4 records | **no** (d3d9/ facade is Windows only) | - |
| Boot (WinMain), menus, mission load, Lua start | **no.** Nothing between the exe's entry point and the snapshot runs on Linux | - |
| Win32 imports (443 in `imports/IMPORTS.tsv`) | **14 on Linux** (locks, ids, time, atomics: `posix_k32.h`); the other imports are Windows-only `imports/imp_*.cpp` | posix_k32_test + plant |
| Guest runtime (memory below 4 GB, guest threads + TEB, TLS, SEH, low stacks) | **Windows only** (`runtime/`, `eh/`) | - |
| Input | SDL2 events -> DirectInput/XInput answers, unit tested; **not hooked to the game** (snapshot frames never poll) | input_test + plant |
| Audio | au_engine + miniaudio built and linked; mix of 7 banks bit-equal to Windows, **no device, not hooked to the FMOD shim** | au_mix_test + plant |
| Films | libbink64.so; 702 pictures + sound bit-equal; **not hooked to imp_films / renderer** | film_hash_test + plant |
| Files, case-blind paths, saves, profile | **no** | - |
| Package / launcher | **no** (a40 runner K2 exists for tests) | - |

So: the parts (logic, renderer, sound, films, input) work one by one. What is missing is the **process that boots the game on
Linux and joins them**: guest runtime + imports + d3d9 facade + files.

Main design decision (job L1 below): the Linux boot reuses `boot/main.cpp`'s order of work and the **same sources as boot.exe**
(runtime/, eh/, imports/, d3d9/), each Windows call either kept behind a small POSIX layer or given a Linux twin file, not a second
engine. The oracle runtime (`fn_ora`) stays the test runtime of `./sim` and of the snapshot path.

## 1. Milestones
Each milestone has an automatic check with a plant (a fault put in on purpose that the check must catch), as every Linux step so far.
"big" = build and headless run (nice 10, at most 14 threads). "A40" = GPU, offscreen only (NVIDIA cannot present to Xvfb), in `~/bsp_farm`, nice 19.
Real screens (owner, 22.12): **big (RTX 3080)** and **pctest (RTX 2080 Ti, reached through big)** both have a monitor; nobody is logged in to
a desktop session there yet. A check that needs a real window asks the coordinator first, who asks the owner to log in. Until then every
check stays headless or offscreen.

**Owner rule for big (22.12, binding for L1–L6):** big's desktop is logged in, but every run there stays hidden: no visible window or popup (headless, Xvfb, or offscreen GPU only) and audio off (`SDL_AUDIODRIVER=dummy`, null sound device). A visible window or real sound only with the owner's explicit permission, asked through the coordinator. The "Real screen" column below means: after that permission.

Machines per milestone:
| Milestone | Automatic check (now) | Real screen (after a desktop login) |
|---|---|---|
| M1 boot | big headless | - |
| M2 menu picture | A40 offscreen vs the Windows golden; big lavapipe under Xvfb | big RTX 3080: window + present (SDL2 swap chain) |
| M3 input | big Xvfb (SDL_PushEvent) | big or pctest: keyboard, mouse, pad by hand |
| M4 sound, films | big null device (hash) | big/pctest: Pulse/ALSA device, the owner listens |
| M5 mission | A40 offscreen + big lavapipe | pctest RTX 2080 Ti: 5 minutes of IJN11 on screen, fps |
| M6 save/load | big headless | - |
| M7 package | clean folder on A40 + big | pctest: `bsp.sh` from a fresh folder |
| M8 owner plays | - | big and/or pctest |

| # | Milestone | Done when | Automatic check | Est. h |
|---|---|---|---|---|
| M1 | **Boot to the game's main loop** (`bsp_native boot`, headless, null renderer) | the exe entry runs on Linux, guest threads start, the game reaches its first `Present` with 0 "import without shim" stops; the list of imports called during boot has a Linux answer for each | `native_check.py --boot`: line `boot: first present at N ms`, `imports: K called, 0 open`; plant = one import unbound -> CAUGHT | 40 |
| M2 | **Main menu picture** | d3d9 facade -> r4 -> DX11 host -> DXVK-native in-process; the menu frame on A40 offscreen matches the Windows golden (same options) | `r3_check.py --golden` on the menu shot; plant: empty shader cache -> CAUGHT | 24 |
| M3 | **Input reaches the game** | scripted SDL events (keys, mouse, text) walk the menu to a mission start | log until-text `mission load` within 60 s of boot; plant NATIVE_INPUT_PLANT=key -> no mission -> CAUGHT | 10 |
| M4 | **Sound and films in the boot** | imp_fmod / imp_films on Linux: the intro film's pictures and the menu's mix hash equal the Windows lists (null device on servers, ALSA/Pulse on a desktop) | film_hash_test + au_mix_test through the import layer; plants as today | 12 |
| M5 | **Play a mission** | IJN11 from the menu, 5 minutes, no stop, ships move and fire, frames > 4000 | the flights judge (`a40_run.sh` verdict rules) on the native log; big lavapipe window + A40 offscreen | 24 |
| M6 | **Save and load** | save in the mission, quit, boot, load; saves and profile in `~/.local/share/bsp` (case-blind game folder, read-only install) | game digest of frame N+1 after load = before save (same build); save file format = Windows (a Windows-made save loads on Linux) | 12 |
| M7 | **Package for the owner** | one folder: `bsp.sh` launcher, bsp_native (static libstdc++, glibc <= 2.35), libbink64.so, dxvk .so, shader cache; SDL2/Vulkan/Pulse found on the system; first-run check lists what is missing | clean folder on A40 + big: `bsp.sh --selftest` (M1 + M2 checks) PASS; `ldd`/objdump: no GLIBC_2.36+ | 8 |
| M8 | **Owner plays** | owner runs `bsp.sh` on big (RTX 3080) or pctest (RTX 2080 Ti), both with a monitor | owner's eye; log has no stop. Not blocked: only needs the owner to log in to a desktop session | - |

Total about 130 h of work; with 4–5 lanes in parallel M1–M4 take about 2–3 days, M5–M7 then about 2 days.

## 2. Jobs that can run in parallel now (no shared files)
Rules for every job: branch from `linux_p`, worktree of its own, commit there, no push. Build/run on big in `~/bsp_ci/agents/<lane>`
(LH_NAME), nice 10, `-j` at most 14, never touch other folders or jobs. A40 only in `~/bsp_farm/<lane>`, nice 19. No sudo, no pip;
a download needs the owner's yes (ask the coordinator). Windows goldens: build on the main PC (no game run there); a small test exe
that does not start the game may run on the main PC, the game itself only on win4060/Lenovo. Each job adds its own POSIX layer
file(s) (named below); nobody edits another job's files. `renderer/linux/win_shim.h` belongs to L4.

### L1 — Guest runtime + boot entry on Linux (CRITICAL PATH, M1)
- Goal: `bsp_native boot` = boot/main.cpp's order on Linux: image from `bsp_guest.exe` (file path; ELF has no resource), guest
  memory below 4 GB (`mmap` MAP_FIXED_NOREPLACE, reserved before any driver loads, see the NVIDIA fault of N2), low host stacks,
  guest threads (pthread + guest TEB, `g_fs` thread_local), TLS/FLS slots, SEH (`eh/seh.cpp` + a SIGSEGV/SIGFPE -> guest exception
  path), `bind_imports` with a list of open imports instead of a stop at bind time; stop and name the import at its first call.
- Files: `runtime/*.cpp` except paths.cpp (Linux twins `runtime/linux/*.cpp` or `#ifdef`), `runtime/space.asm`, `x87.asm` (gas twin),
  `eh/*.cpp`, `clean/linux/boot/main_linux.cpp` (new; not in boot/, which build.py compiles into boot.exe), `clean/linux/boot/boot.mk` (new), `clean/linux/boot/posix_rt.h` (new).
- First measurement: does `game_core/gen` (boot.exe's translation, lifter output) compile with g++ 13? If not, link the oracle's
  `core.a` (already g++) and note the ABI gap.
- Check: `native_check.py --boot`; unit test `rt_test` (gpages below 4 GB with a driver-like mapping at 0x40000000, 32 threads
  create/exit, TLS slots, a guest access violation caught by a guest `__try`), each with a plant.
- Machine: big (build + headless run).

### L2 — kernel32/advapi32/shell32/ole32/powrprof/winmm/ws2_32/xlive imports on POSIX
- Goal: `imp_kernel32.cpp`, `imp_system.cpp`, `imp_xlive.cpp`, `xlive_offline.cpp` build on Linux; every `done` import of these DLLs
  in IMPORTS.tsv answers as on Windows (registry -> an ini in the profile folder; process/module/env/code pages/heap/events/
  semaphores/waits on futex; sockets: loopback only, as the offline stub).
- Files: those four .cpp, `imports/imp.h`, new `imports/linux/k32_posix.h` (+ `.cpp`), new test `imports/tests/imp_k32_test.cpp`.
- Check: `imp_k32_test` runs the same call list on Windows (golden file, main PC build + run of the small test exe) and on Linux;
  every answer equal (or listed as host-dependent: ids, times); plant: one import answers wrong -> CAUGHT.
- Machine: big; Windows golden from the main PC (test exe only).

### L3 — Files, paths, saves (case-blind VFS)
- Goal: `runtime/paths.cpp` + `imports/imp_kernel32_file.cpp` on Linux: guest paths `C:\...` and `\\?\` -> the game folder, case-blind
  lookup (one directory scan cached per folder), overlay folder, writes (saves, profile, logs, ini) to `~/.local/share/bsp`,
  FindFirstFile/attributes/times, overlapped reads (pread), memory-mapped files if the game uses them.
- Files: `runtime/paths.cpp`, `imports/imp_kernel32_file.cpp`, new `imports/linux/file_posix.h/.cpp`, new test `imports/tests/path_test.cpp`.
- Check: every path the Windows game opens in a boot + IJN11 run (from a guest64.log of win4060, or `fs_known` lists) resolves on big's
  ext4 copy of the game folder to the same file (size + hash); a save written then read back is byte-equal; plant: case-sensitive
  lookup -> CAUGHT.
- Machine: big.

### L4 — D3D9 facade on Linux, in-process renderer (M2)
- Goal: `d3d9/` (facade, device, objects, ring, packet, d3dx) builds on Linux with DXVK-native's headers for numbers and structs;
  the ring in-process (render_thread mode), the r4 lib from `renderer/linux`; offscreen path without a swap chain (no
  CreateSwapChain noise), and an SDL2 swap chain (HWND = SDL_Window*) for the window; GPU choice by index for the 3 A40s.
- Files: `d3d9/*.cpp|h`, `renderer/linux/*` (owns win_shim.h), `renderer/src/host_dx11` only behind `#ifdef _WIN32` guards,
  `native_player/render_vulkan.cpp` (GPU index).
- Check: a Linux test program plays a recorded d3d9 call stream (or the snapshot frame's facade calls) into r4 records: r4null CLEAN
  with the Windows draw-list hash; then A40 offscreen picture vs the Windows golden (r3_check). Plant: one packet dropped -> CAUGHT.
- Machine: big (build, lavapipe window), A40 (offscreen compare). Real present: big's RTX 3080 or pctest's RTX 2080 Ti have monitors
  (owner, 22.12) but no desktop session yet. Ask the coordinator before any check that needs a real window (the owner logs in);
  until then offscreen/Xvfb only. Never use big's GPU for headless checks (NATIVE_GPU=llvmpipe there).

### L5 — user32, window and input imports on SDL2 (M3)
- Goal: `imp_user32.cpp` (window = SDL window, message loop from SDL events: WM_KEY*, WM_CHAR text input, WM_ACTIVATE, WM_SIZE,
  WM_CLOSE; cursor, ClipCursor -> SDL mouse grab / relative mode), `imp_input.cpp` (DirectInput8 / XInput vtables answered from
  `native_input`), rumble (XInputSetState -> SDL_GameControllerRumble).
- Files: `imports/imp_user32.cpp`, `imports/imp_input.cpp`, `imports/mouse_clip_core.h`, `native_player/native_input.*`,
  `input_test.cpp`, new `imports/linux/user_sdl.h/.cpp`.
- Check: input_test extended: scripted SDL events -> the guest-facing answers (DIK bytes, mouse state, message queue incl. WM_CHAR
  for a typed name), focus loss releases keys and grab; plant NATIVE_INPUT_PLANT=key -> CAUGHT.
- Machine: big (Xvfb).

### L6 — Sound and film imports on Linux (M4)
- Goal: `imp_fmod.cpp` (83 FMOD entry points over au_engine), `imp_films.cpp`, `live_engine.cpp`, `live_miniaudio.cpp` build on Linux
  (IMP macros, LARGE_INTEGER, wide paths -> UTF-8), miniaudio device: null on servers, Pulse/ALSA by dlopen on a desktop;
  film pictures handed as BGRX for the renderer (L4 shows them later).
- Files: `imports/imp_fmod.cpp`, `imports/imp_films.cpp`, `imports/live_*.cpp`, `imports/audio/*`, `imports/films/*`, `clean/linux/media/*`.
- Check: au_mix_test and film_hash_test driven through the import entry points (the game's call order recorded once on Windows):
  hashes = Windows; plants as today.
- Machine: big.

### Later, not parallel now
- M5/M6 (mission play, saves) need L1–L6 joined; the a40 runner gets a `boot` mode (K2 script, tools/a40) when M1 passes.
- M7 package: `tools/linux_pkg/` + `bsp.sh`, after M5.

## 3. Order
1. L1 starts now (critical path; every other job is tested by its own unit test until L1 boots).
2. L2, L3, L4, L5, L6 start now in parallel; each ends with its unit check PASS on big.
3. Join on linux_p: M1 (L1 + L2 + L3), then M2 (L4), M3 (L5), M4 (L6). Then M5–M7.

## 4. Progress
### 22.12 L1 first piece: boot.exe's guest memory on Linux (`clean/linux/boot/`)
- `inc/windows.h`: Win32 memory/locks/last error/time in POSIX calls with Windows' reserve/commit rules (MAP_FIXED_NOREPLACE reservations,
  mprotect commits, decommit = fresh pages, VirtualQuery from /proc/self/maps). `runtime/mem.cpp` builds with g++ **unchanged**.
- `rt_test` (big, `bash src/x64/clean/linux/boot/rt_run.sh`): a 16 MB "driver" mapping at 0x40000000 made first is kept and never handed
  out; 32 threads x 20000 gmalloc/grealloc/gfree (275,782 blocks) aligned, inside 0x10000000..0xE0000000, no overlap, contents kept;
  freed pages read zeros when committed again; G64_LOW_MB=300 sends blocks above 2 GB. **RT PASS, RT PASS (low)**; plant
  BOOT_RT_PLANT=blind (reservation blind to existing mappings) **CAUGHT** (9 failures).
- Finding (open, for L1/L4): once the guest space is reserved, a later `mmap(MAP_32BIT)` gets nothing (8 of 8 refused): MAP_32BIT only
  looks in 0x40000000..0x80000000, which the reservation takes whole. The NVIDIA driver maps there at start (N2). So either the renderer
  starts before the reservation (driver first, as the test's "driver" case: safe) or mem.cpp leaves a driver hole on Linux. Decide when the
  boot first starts Vulkan.
- Also measured: the translated code (`game_core/gen`, lifter output) already builds with g++ in the oracle (`fn_ora`, 304 files); its
  `x32lift.h` differs from `runtime/x32lift.h` only in the oracle's call hooks. So the boot can link boot.exe's translation built with g++.
- Next in L1: rt.cpp (log, stop, host_fn, bind_imports with an open list, load_image from a file), eh/threads.cpp + tls.cpp (pthreads,
  guest TEB), seh.cpp + a signal path, low stacks without lowstack.asm, then `boot/main_linux.cpp` to the entry point.
### 22.12 L1: driver hole + Vulkan after the reservation (coordinator: a hole in mem.cpp, not a boot order)
- Measured (`clean/linux/boot/vk_probe map`, A40, NVIDIA 595, 6 runs): Vulkan start + 64 MB device + 64 MB host memory maps 5 regions,
  2,760 KB below 4 GB, all in 0x40000000..0x42100000 (place moves each run). lavapipe and RADV (big): 0 regions below 4 GB.
- `runtime/mem.cpp` (Linux only, `#if !defined(_WIN32)`): reserve_pages holds a driver hole while it reserves and frees it after.
  Default 0x40000000 + 64 MB, `G64_DRIVER_HOLE=<hex>:<MB>` ("0" = none). Windows code unchanged.
- Without any hole the NVIDIA driver still starts (its mappings go above 4 GB), so the hole is room, not a must.
- Checks (`bash src/x64/clean/linux/boot/vk_run.sh`; big lavapipe nice 10, A40 `~/bsp_farm/linux_p_boot` nice 19):
  - `after`: guest reserved first, then Vulkan: VK PASS on A40 and lavapipe; no driver region on a guest block.
  - `before`: Vulkan first, then the reservation: the driver keeps its regions and still allocates: VK PASS.
  - Plant BOOT_RT_PLANT=blind on `before`: VK PLANT CAUGHT, 4 driver regions overwritten (the N2 fault class).
  - rt_test `late`: 8 MAP_32BIT mappings find room after the reservation; plant nohole CAUGHT.
- File ownership with L4 (C:\BSP\w\lx4, linux_l4):
  - L1 owns `runtime/*`, `eh/*`, `clean/linux/boot/*` (incl. main_linux.cpp).
  - L4 owns `d3d9/*`, `renderer/linux/*`, `native_player/render_vulkan.cpp`.
  - The boot will call the renderer only through the existing `ring.h` API.
### 22.12 L1: boot.exe's runtime and translation linked on Linux (boot_probe)
- boot.exe's translation (`game_core/gen` of w/b205 = B20.5, 305 files) builds with g++ 13 through `runtime/x32lift.h`: 304 at once,
  `g_k2dead.cpp` after 2 Win32 words. Under 1 minute at -j14 with -O1 (optimisation level for play: decide at M5).
- Linux parts so far:
  - `runtime/rt.cpp`: `#if` branches for the image (a file: G64_GUEST or bsp_guest.exe beside the program; 0x400000 mapped with
    MAP_FIXED_NOREPLACE).
  - `runtime/home.cpp`: '/' paths.
  - `clean/lowstack.h`: Linux low_stack.
  - `clean/linux/boot/`: quit_linux.cpp (quit.h on POSIX; quit_wait is L2's), x87_linux.S, lowstack_linux.S (run_on_stack, System V),
    space_linux.S (guest_space = 0x400000), inc/dbghelp.h.
  - MSVC compiles the changed files (build.py --only): 0 failed.
- `bash src/x64/clean/linux/boot/boot_run.sh`: core rebuilt on big, boot_probe linked at 0x70000000. With the runtime and no imports,
  only 1 symbol is left undefined: `x32::cur()` (eh/threads).
- Result: image mapped, entry 00BFD2BD translated, 69,697 translated functions (a Windows guest64.log of an older install: 69,716, same
  entry), "imports: 0 with a shim, 443 open". **BOOTP PASS**. Plant (an image whose base is not 0x400000) **CAUGHT** (STOP in load_image).
- Hazard for L2/L5/L6 (imports on Linux): `long` is 64 bits on Linux (32 on Windows). Guest structs written with `long` (e.g. G_CS in
  imp_kernel32.cpp) change size. Use int32_t / u32 there; the existing static_asserts catch it at compile time.
- Next in L1:
  - eh/threads.cpp (pthread twin), tls.cpp, eh.cpp (thread naming under #if), seh.cpp twin (SIGSEGV/SIGFPE -> guest exception; the
    translated code needs -fnon-call-exceptions so a guest __except can unwind through a fault).
  - Then boot/main_linux.cpp: run the entry and list the imports in the order the CRT calls them.
### 22.12 L1: guest threads, TLS, SEH on Linux (eh_test)
- New files in `clean/linux/boot/`:
  - `threads_linux.cpp` (eh/threads.cpp on pthreads): same TEB/stack layout, host stacks below 4 GB, CREATE_SUSPENDED, a pthread key
    destructor for borrowed threads.
  - `seh_linux.cpp` (eh/seh.cpp on signals): SIGSEGV/SIGBUS/SIGFPE/SIGILL on a signal stack below 4 GB, SA_NODEFER.
  - `kobj.h/.cpp`: the guest's kernel objects and handle table.
- `eh/eh.cpp`: thread naming under `#if`. `eh/tls.cpp`: unchanged. `core.mk`: -fnon-call-exceptions (a guest __except can unwind
  through a fault).
- **Interface for L2 and L3:** `clean/linux/boot/kobj.h` (handle_new/get/close/dup, signal/reset/wait_one). Thread handles are kobj
  "thread" objects, signaled when the thread ends.
  - L2 builds events, mutexes, semaphores and WaitForMultipleObjects on it.
  - L3's CloseHandle / WaitForSingleObject (imp_kernel32_file.cpp) must use it.
  - quit_wait (quit.h) is L2's.
- `eh_test` (big, `boot_run.sh`):
  - main TEB and stack bounds; TLS slots inside the TEB and in the expansion;
  - 32 guest threads through the CreateThread import: own TEB, TLS value, guest stack, host stack below 4 GB; the suspended one runs
    only after ResumeThread;
  - an access violation reaches a guest SEH handler, which repairs it and continues;
  - a handler that leaves by a C++ exception out of a division by zero (C0000094) and out of an access violation (C0000005).
  - Result: **EH PASS**. Plant BOOT_EH_PLANT=nosig: **CAUGHT** (exit 139). MSVC compiles eh/*.cpp.
- Open in L1:
  - SuspendThread of another thread is refused on Linux (logged once). Is it ever called in a run? Measure at M1.
  - The object of a borrowed thread is not freed when the thread ends (small leak, one per library thread).
### 22.12 L1: the exe's entry point runs on Linux (bsp_boot); M1 now waits on the imports (L2, L3)
- `clean/linux/boot/main_linux.cpp` (= boot/main.cpp's order: limit/stop watch, load_image, bind_imports, patches_gate/args, boot
  markers, the guest on a 16 MB low stack, attach("main"), the entry). No C++ rows yet (clean/replace.cpp not linked): the exe's own code.
- Run on big (`boot_run.sh`):
  - the image is the patched one ("41 places");
  - 12 imports have a Linux shim (eh/tls/threads), 431 are open;
  - the main guest thread starts and the translated CRT entry 00BFD2BD runs;
  - the run stops cleanly (exit 3 via quit_all) at the first import without a shim, named in the log.
- **M1 meter now:** `BOOT METER: import without shim: kernel32!GetSystemTimeAsFileTime` (called from 00C18199, the CRT's security
  cookie). Each import that L2/L3 give a Linux shim moves it on. Plant (G64_STOP at the entry): CAUGHT.
- L1's own part of M1 (runtime, memory, threads, TLS, SEH, low stacks, entry) is in place. Next steps need L2 (kernel32 & co.) and
  L3 (files) shims, linked into bsp_boot via boot.mk; then rows (clean/replace.cpp + the player's C++ rows, as linux_sim.mk does).
### 22.12 L1: import order for L2/L3 (from the Linux meter) and SuspendThread
- New switches in `runtime/rt.cpp`, same on Windows and Linux, off unless set:
  - `G64_IMPORT_ORDER=1`: logs the first call of every import, `IMPORT ORDER <k> <dll!name> from <VA>`.
  - `G64_IMPORT_SURVEY=1`, Linux boot only: an import without a shim logs the same line with "(no shim)", pops its words and returns 0.
- `clean/linux/boot/import_args.py` writes `import_args.inc`: the stack words of all 443 imports, read from the IMP/IMPC/IMPO/IMPN
  lines and the local macros over them. Result: 456 shims, 443 of 443 found, no conflicts.
- **Order measured on Linux** (B20.5 translation, no rows; bsp_boot with ORDER + SURVEY on big). These are the first imports the CRT
  start calls; L2 should do them first (L3: none yet):

  | # | Import | Called from |
  |---|---|---|
  | 1 | kernel32!GetSystemTimeAsFileTime | 00C18199 (security cookie) |
  | 2 | kernel32!GetCurrentProcessId | 00C181A5 |
  | 3 | kernel32!GetCurrentThreadId | 00C181AD |
  | 4 | kernel32!GetTickCount | 00C181B5 |
  | 5 | kernel32!QueryPerformanceCounter | 00C181C1 |
  | 6 | kernel32!GetStartupInfoA | 00BFD0F7 |
  | 7 | kernel32!GetProcessHeap | 00BFD10E |
  | 8 | kernel32!HeapAlloc | 00BFD115 |
  | 9 | kernel32!GetModuleFileNameA | 00C05A47 |
  | 10 | kernel32!TlsGetValue (has a shim) | 00C04F76 |
  | 11 | kernel32!GetModuleHandleA | 00C04FA6 |
  | 12 | kernel32!LoadLibraryA | 00C269CD |
  | 13 | kernel32!ExitProcess | 00BFBA67 |

  After HeapAlloc returns the survey's 0, the CRT goes to its error path (LoadLibraryA, ExitProcess), so the list ends there. It grows
  each time L2 lands real shims.
- **The full order needs one Windows run** (done 22.12, below), which has all 443 shims. It is a small test, not a gate run: on win4060, the installed
  boot.exe from this branch's runtime with `G64_IMPORT_ORDER=1` in its environment, to the main menu and one mission start. Then
  `grep "IMPORT ORDER" guest64.log`.
- **Full order measured on Windows** (22.12, win4060 hidden, flight LP_ORDER: PASS, mission IJN12 autostart, 120 s play, result screen, clean quit).
  Package: B20.51g with boot.exe relinked from the same staged tree, only `runtime/rt.cpp` (import order on) and `clean/replace.cpp`
  (rows list) changed; log `g2d_wt/out/w4060/LP_ORDER/guest64.log`. "imports: 443 with a shim, 0 open"; **217 of 443 imports are called**
  (152 before the mission starts at 2.6 s, 2 while it loads, 63 in the mission and at quit). 213 first calls on the main thread.
  By lane: L2 90 (+ CloseHandle shared with L3), L6 77 (fmodex 51, fmod_event 15, binkw32 11), L5 23 (user32 20, xinput 2, dinput8 1),
  L3 18, L4 8 (d3d9 1, d3dx9 7). From "host" = called by our own C++ code (no guest return address).
  The first 8 equal the Linux meter's list above; on Linux the CRT then took its error path after the survey's 0 from HeapAlloc. The other 226 imports were not
  called in this run (menu pages, multiplayer, other missions may still call some).

| # | Import | From | s | Phase | Lane |
|---|---|---|---|---|---|
| 1 | kernel32!getsystemtimeasfiletime | 00C18199 | 0.237 | start | L2 |
| 2 | kernel32!getcurrentprocessid | 00C181A5 | 0.237 | start | L2 |
| 3 | kernel32!getcurrentthreadid | 00C181AD | 0.237 | start | L2 |
| 4 | kernel32!gettickcount | 00C181B5 | 0.237 | start | L2 |
| 5 | kernel32!queryperformancecounter | 00C181C1 | 0.237 | start | L2 |
| 6 | kernel32!getstartupinfoa | 00BFD0F7 | 0.237 | start | L2 |
| 7 | kernel32!getprocessheap | 00BFD10E | 0.237 | start | L2 |
| 8 | kernel32!heapalloc | 00BFD115 | 0.237 | start | L2 |
| 9 | kernel32!getversionexa | 00BFD131 | 0.237 | start | L2 |
| 10 | kernel32!heapfree | 00BFD16A | 0.237 | start | L2 |
| 11 | kernel32!heapcreate | 00C119D6 | 0.237 | start | L2 |
| 12 | kernel32!getmodulehandlea | 00C053E8 | 0.237 | start | L2 |
| 13 | kernel32!getprocaddress | 00C05406 | 0.237 | start | L2 |
| 14 | kernel32!tlsalloc | 00C05481 | 0.237 | start | L2 |
| 15 | kernel32!tlssetvalue | 00C05498 | 0.237 | start | L2 |
| 16 | kernel32!tlsgetvalue | 00C04F76 | 0.237 | start | L2 |
| 17 | kernel32!interlockedincrement | 00C05175 | 0.237 | start | L2 |
| 18 | kernel32!entercriticalsection | 00C11C4F | 0.237 | start | L2 |
| 19 | kernel32!leavecriticalsection | 00C11B44 | 0.237 | start | L2 |
| 20 | kernel32!getstdhandle | 00C0D527 | 0.237 | start | L2 |
| 21 | kernel32!sethandlecount | 00C0D591 | 0.237 | start | L2 |
| 22 | kernel32!getcommandlinea | 00BFD1F0 | 0.237 | start | L2 |
| 23 | kernel32!getenvironmentstringsw | 00C18047 | 0.237 | start | L2 |
| 24 | kernel32!widechartomultibyte | 00C180BC | 0.237 | start | L2 |
| 25 | kernel32!freeenvironmentstringsw | 00C180FB | 0.237 | start | L2 |
| 26 | kernel32!getlasterror | 00C051BF | 0.237 | start | L2 |
| 27 | kernel32!setlasterror | 00C05229 | 0.237 | start | L2 |
| 28 | kernel32!getacp | 00C0CCF6 | 0.237 | start | L2 |
| 29 | kernel32!getcpinfo | 00C0CAA2 | 0.237 | start | L2 |
| 30 | kernel32!getstringtypew | 00C20608 | 0.237 | start | L2 |
| 31 | kernel32!multibytetowidechar | 00C2067B | 0.237 | start | L2 |
| 32 | kernel32!lcmapstringw | 00C03FC5 | 0.237 | start | L2 |
| 33 | kernel32!interlockeddecrement | 00C0CFB1 | 0.237 | start | L2 |
| 34 | kernel32!getmodulefilenamea | 00C17FA0 | 0.237 | start | L3 |
| 35 | kernel32!setunhandledexceptionfilter | 00C17C93 | 0.237 | start | L2 |
| 36 | kernel32!heapsize | 00C07BE4 | 0.237 | start | L2 |
| 37 | kernel32!initializecriticalsection | 00BF62C8 | 0.237 | start | L2 |
| 38 | kernel32!heaprealloc | 00BFDEA7 | 0.238 | start | L2 |
| 39 | kernel32!sleep | host | 0.238 | start | L2 |
| 40 | kernel32!initializecriticalsectionandspincount | host | 0.343 | start | L2 |
| 41 | ole32!coinitializeex | 008F8202 | 0.451 | start | L2 |
| 42 | ole32!coinitializesecurity | 008F8222 | 0.451 | start | L2 |
| 43 | ole32!cocreateinstance | 008F824B | 0.451 | start | L2 |
| 44 | ole32!couninitialize | 008F82D2 | 0.451 | start | L2 |
| 45 | kernel32!createmutexa | 008F8307 | 0.451 | start | L2 |
| 46 | kernel32!getcurrentthread | 008F8402 | 0.452 | start | L2 |
| 47 | kernel32!queryperformancefrequency | host | 0.452 | start | L2 |
| 48 | advapi32!regopenkeyexa | host | 0.452 | start | L2 |
| 49 | kernel32!getcurrentdirectorya | 0073D69D | 0.452 | start | L3 |
| 50 | kernel32!findfirstfilea | host | 0.453 | start | L3 |
| 51 | kernel32!findnextfilea | host | 0.453 | start | L3 |
| 52 | kernel32!findclose | host | 0.453 | start | L3 |
| 53 | shell32!shgetspecialfolderpatha | host | 0.453 | start | L2 |
| 54 | kernel32!createdirectorya | host | 0.456 | start | L3 |
| 55 | kernel32!setenvironmentvariablea | 00CE18D1 | 0.456 | start | L2 |
| 56 | d3d9!direct3dcreate9 | host | 0.456 | start | L4 |
| 57 | kernel32!createfilea | host | 0.457 | start | L3 |
| 58 | kernel32!getfilesizeex | host | 0.457 | start | L3 |
| 59 | kernel32!getfilesize | host | 0.457 | start | L3 |
| 60 | kernel32!readfile | host | 0.457 | start | L3 |
| 61 | kernel32!closehandle | host | 0.457 | start | L2/L3 |
| 62 | kernel32!createeventa | host | 0.457 | start | L2 |
| 63 | kernel32!createthread | 00B33DF4 | 0.457 | start | L2 |
| 64 | kernel32!setthreadpriority | 00B33E00 | 0.457 | start | L2 |
| 65 | kernel32!resumethread | 00B33E0A | 0.458 | start | L2 |
| 66 | kernel32!waitforsingleobject | host | 0.458 | start | L2 |
| 67 | kernel32!getfiletype | 00C1BD1E | 0.462 | start | L3 |
| 68 | kernel32!setfilepointer | 00C16614 | 0.462 | start | L3 |
| 69 | fmod_event!_fmod_eventsystem_create@4 | host | 0.462 | start | L6 |
| 70 | fmodex!?getnumdrivers@system@fmod@@qag?aw4fmod_result@@pah@z | host | 0.463 | start | L6 |
| 71 | fmodex!?getdrivercaps@system@fmod@@qag?aw4fmod_result@@hpaipah1paw4fmod_speakermode@@@z | host | 0.463 | start | L6 |
| 72 | fmodex!?setspeakermode@system@fmod@@qag?aw4fmod_result@@w4fmod_speakermode@@@z | host | 0.463 | start | L6 |
| 73 | fmodex!?setfilesystem@system@fmod@@qag?aw4fmod_result@@p6g?aw43@pbdhpaipapax2@zp6g?aw43@pax4@zp6g?aw43@44i14@zp6g?aw43@4i4@zh@z | host | 0.463 | start | L6 |
| 74 | fmodex!?set3dsettings@system@fmod@@qag?aw4fmod_result@@mmm@z | host | 0.463 | start | L6 |
| 75 | fmodex!?getdriver@system@fmod@@qag?aw4fmod_result@@pah@z | host | 0.463 | start | L6 |
| 76 | fmodex!?getoutput@system@fmod@@qag?aw4fmod_result@@paw4fmod_outputtype@@@z | host | 0.463 | start | L6 |
| 77 | fmodex!?getspeakermode@system@fmod@@qag?aw4fmod_result@@paw4fmod_speakermode@@@z | host | 0.463 | start | L6 |
| 78 | user32!peekmessagea | host | 0.463 | start | L5 |
| 79 | kernel32!getfileattributesa | host | 0.463 | start | L3 |
| 80 | fmodex!fmod_memory_getstats | host | 0.463 | start | L6 |
| 81 | fmodex!?createsound@system@fmod@@qag?aw4fmod_result@@pbdipaufmod_createsoundexinfo@@papavsound@2@@z | host | 0.463 | start | L6 |
| 82 | fmodex!?getlength@sound@fmod@@qag?aw4fmod_result@@paii@z | host | 0.463 | start | L6 |
| 83 | fmodex!?getnumsubsounds@sound@fmod@@qag?aw4fmod_result@@pah@z | host | 0.463 | start | L6 |
| 84 | fmodex!?getsubsound@sound@fmod@@qag?aw4fmod_result@@hpapav12@@z | host | 0.463 | start | L6 |
| 85 | fmodex!?getmode@sound@fmod@@qag?aw4fmod_result@@pai@z | host | 0.463 | start | L6 |
| 86 | fmodex!?getdefaults@sound@fmod@@qag?aw4fmod_result@@pam00pah@z | host | 0.463 | start | L6 |
| 87 | fmodex!?setvariations@sound@fmod@@qag?aw4fmod_result@@mmm@z | host | 0.463 | start | L6 |
| 88 | fmodex!?setmode@sound@fmod@@qag?aw4fmod_result@@i@z | host | 0.463 | start | L6 |
| 89 | kernel32!getfileattributesexa | host | 0.463 | start | L3 |
| 90 | kernel32!filetimetosystemtime | host | 0.463 | start | L2 |
| 91 | fmodex!?getmasterchannelgroup@system@fmod@@qag?aw4fmod_result@@papavchannelgroup@2@@z | 00A8000F | 0.463 | start | L6 |
| 92 | fmodex!?getadvancedsettings@system@fmod@@qag?aw4fmod_result@@paufmod_advancedsettings@@@z | 00A807C0 | 0.464 | start | L6 |
| 93 | fmodex!?setadvancedsettings@system@fmod@@qag?aw4fmod_result@@paufmod_advancedsettings@@@z | 00A80815 | 0.464 | start | L6 |
| 94 | fmodex!?createchannelgroup@system@fmod@@qag?aw4fmod_result@@pbdpapavchannelgroup@2@@z | host | 0.464 | start | L6 |
| 95 | fmodex!?setvolume@channelgroup@fmod@@qag?aw4fmod_result@@m@z | host | 0.464 | start | L6 |
| 96 | fmodex!?setpitch@channelgroup@fmod@@qag?aw4fmod_result@@m@z | host | 0.464 | start | L6 |
| 97 | fmodex!?createdspbytype@system@fmod@@qag?aw4fmod_result@@w4fmod_dsp_type@@papavdsp@2@@z | host | 0.464 | start | L6 |
| 98 | fmodex!?setparameter@dsp@fmod@@qag?aw4fmod_result@@hm@z | host | 0.464 | start | L6 |
| 99 | fmodex!?adddsp@channelgroup@fmod@@qag?aw4fmod_result@@pavdsp@2@papavdspconnection@2@@z | host | 0.464 | start | L6 |
| 100 | fmodex!?adddsp@system@fmod@@qag?aw4fmod_result@@pavdsp@2@papavdspconnection@2@@z | host | 0.464 | start | L6 |
| 101 | user32!loadcursora | 00BECF60 | 0.464 | start | L5 |
| 102 | user32!registerclassa | 00BECF8E | 0.464 | start | L5 |
| 103 | user32!adjustwindowrect | 00BECFB6 | 0.464 | start | L5 |
| 104 | user32!createwindowexa | 00BED004 | 0.464 | start | L5 |
| 105 | user32!getwindowlonga | host | 0.464 | start | L5 |
| 106 | user32!defwindowproca | host | 0.464 | start | L5 |
| 107 | user32!setwindowlonga | host | 0.464 | start | L5 |
| 108 | user32!setwindowpos | 00BED04A | 0.464 | start | L5 |
| 109 | user32!setfocus | host | 0.464 | start | L5 |
| 110 | user32!setforegroundwindow | host | 0.464 | start | L5 |
| 111 | user32!getdesktopwindow | 00BED0BE | 0.464 | start | L5 |
| 112 | user32!getclientrect | 00BED0C5 | 0.464 | start | L5 |
| 113 | user32!showwindow | 00BED1B7 | 0.464 | start | L5 |
| 114 | xinput1_3!#5 | host | 0.465 | start | L5 |
| 115 | winmm!timebeginperiod | 00B2B02C | 1.845 | start | L2 |
| 116 | user32!getfocus | host | 1.846 | start | L5 |
| 117 | powrprof!getactivepwrscheme | 00BED232 | 2.148 | start | L2 |
| 118 | user32!systemparametersinfoa | 00BED277 | 2.149 | start | L5 |
| 119 | kernel32!getuserdefaultlangid | host | 2.149 | start | L2 |
| 120 | xlive!#5297 | host | 2.149 | start | L2 |
| 121 | xlive!#5310 | host | 2.159 | start | L2 |
| 122 | xlive!#1 | host | 2.159 | start | L2 |
| 123 | xlive!#38 | host | 2.159 | start | L2 |
| 124 | xlive!#84 | host | 2.159 | start | L2 |
| 125 | xlive!#5270 | host | 2.159 | start | L2 |
| 126 | xlive!#651 | 00A40166 | 2.159 | start | L2 |
| 127 | kernel32!raiseexception | 008E253D | 2.160 | start | L2 |
| 128 | kernel32!virtualquery | 00C16B7A | 2.160 | start | L2 |
| 129 | kernel32!setfilepointerex | host | 2.182 | start | L3 |
| 130 | d3dx9_40!d3dxgetimageinfofromfileinmemory | host | 2.182 | start | L4 |
| 131 | d3dx9_40!d3dxcreatetexturefromfileinmemoryex | host | 2.182 | start | L4 |
| 132 | d3dx9_40!d3dxgetshaderconstanttable | 00B3AED4 | 2.183 | start | L4 |
| 133 | dinput8!directinput8create | host | 2.451 | start | L5 |
| 134 | user32!getsystemmetrics | host | 2.451 | start | L5 |
| 135 | user32!getdoubleclicktime | host | 2.451 | start | L5 |
| 136 | binkw32!_binksetsoundsystem@8 | 0073DFD2 | 2.469 | start | L6 |
| 137 | kernel32!comparestringw | 00C20DCD | 2.513 | start | L2 |
| 138 | kernel32!getusergeoid | host | 2.516 | start | L2 |
| 139 | kernel32!getgeoinfoa | host | 2.516 | start | L2 |
| 140 | xinput1_3!#2 | host | 2.521 | start | L5 |
| 141 | binkw32!_binksetsoundtrack@8 | host | 2.524 | start | L6 |
| 142 | binkw32!_binkopen@8 | host | 2.524 | start | L6 |
| 143 | binkw32!_binksetvolume@12 | host | 2.561 | start | L6 |
| 144 | binkw32!_binkgoto@12 | 00A4CC8D | 2.561 | start | L6 |
| 145 | binkw32!_binkgetrealtime@12 | 00A4CC39 | 2.563 | start | L6 |
| 146 | xlive!#5007 | host | 2.565 | start | L2 |
| 147 | binkw32!_binkwait@4 | host | 2.566 | start | L6 |
| 148 | binkw32!_binkdoframe@4 | host | 2.566 | start | L6 |
| 149 | binkw32!_binkcopytobuffer@28 | host | 2.566 | start | L6 |
| 150 | binkw32!_binknextframe@4 | host | 2.567 | start | L6 |
| 151 | fmodex!?getchannelsplaying@system@fmod@@qag?aw4fmod_result@@pah@z | 00A7E6C3 | 2.567 | start | L6 |
| 152 | xlive!#5002 | host | 2.568 | start | L2 |
| 153 | binkw32!_binkclose@4 | host | 5.534 | load | L6 |
| 154 | fmodex!?set3dminmaxdistance@sound@fmod@@qag?aw4fmod_result@@mm@z | host | 13.608 | load | L6 |
| 155 | xlive!#5262 | host | 13.970 | mission+quit | L2 |
| 156 | xlive!#5260 | host | 13.996 | mission+quit | L2 |
| 157 | xlive!#5030 | host | 17.130 | mission+quit | L2 |
| 158 | xlive!#5263 | 00A3EBF9 | 17.175 | mission+quit | L2 |
| 159 | xlive!#5261 | 00A3EC0C | 17.175 | mission+quit | L2 |
| 160 | xlive!#5277 | host | 17.175 | mission+quit | L2 |
| 161 | user32!translatemessage | host | 17.225 | mission+quit | L5 |
| 162 | user32!dispatchmessagea | host | 17.225 | mission+quit | L5 |
| 163 | xlive!#5267 | host | 21.675 | mission+quit | L2 |
| 164 | xlive!#5331 | host | 21.691 | mission+quit | L2 |
| 165 | kernel32!getsystemtime | host | 21.705 | mission+quit | L2 |
| 166 | kernel32!systemtimetofiletime | host | 21.705 | mission+quit | L2 |
| 167 | kernel32!setfiletime | host | 21.705 | mission+quit | L3 |
| 168 | xlive!#5360 | 009944AC | 21.719 | mission+quit | L2 |
| 169 | xlive!#5256 | 009944D5 | 21.719 | mission+quit | L2 |
| 170 | xlive!#5251 | 009944F8 | 21.719 | mission+quit | L2 |
| 171 | kernel32!setevent | host | 21.838 | mission+quit | L2 |
| 172 | kernel32!switchtothread | host | 21.872 | mission+quit | L2 |
| 173 | xlive!#5265 | host | 21.896 | mission+quit | L2 |
| 174 | fmod_event!?getnumparameters@event@fmod@@qag?aw4fmod_result@@pah@z | host | 21.982 | mission+quit | L6 |
| 175 | fmod_event!?getparameterbyindex@event@fmod@@qag?aw4fmod_result@@hpapaveventparameter@2@@z | host | 21.982 | mission+quit | L6 |
| 176 | fmod_event!?getrange@eventparameter@fmod@@qag?aw4fmod_result@@pam0@z | host | 21.982 | mission+quit | L6 |
| 177 | fmod_event!?getinfo@eventparameter@fmod@@qag?aw4fmod_result@@pahpapad@z | host | 21.982 | mission+quit | L6 |
| 178 | d3dx9_40!d3dxcreatevolumetexturefromfileinmemory | host | 22.310 | mission+quit | L4 |
| 179 | d3dx9_40!d3dxcreatecubetexturefromfileinmemory | host | 22.314 | mission+quit | L4 |
| 180 | fmodex!?createstream@system@fmod@@qag?aw4fmod_result@@pbdipaufmod_createsoundexinfo@@papavsound@2@@z | host | 22.684 | mission+quit | L6 |
| 181 | fmodex!?getopenstate@sound@fmod@@qag?aw4fmod_result@@paw4fmod_openstate@@paipa_n@z | host | 23.105 | mission+quit | L6 |
| 182 | fmodex!?playsound@system@fmod@@qag?aw4fmod_result@@w4fmod_channelindex@@pavsound@2@_npapavchannel@2@@z | host | 23.105 | mission+quit | L6 |
| 183 | fmodex!?setpriority@channel@fmod@@qag?aw4fmod_result@@h@z | host | 23.105 | mission+quit | L6 |
| 184 | fmodex!?getformat@sound@fmod@@qag?aw4fmod_result@@paw4fmod_sound_type@@paw4fmod_sound_format@@pah2@z | host | 23.105 | mission+quit | L6 |
| 185 | fmodex!?setspeakerlevels@channel@fmod@@qag?aw4fmod_result@@w4fmod_speaker@@pamh@z | host | 23.105 | mission+quit | L6 |
| 186 | fmodex!?setpaused@channel@fmod@@qag?aw4fmod_result@@_n@z | host | 23.105 | mission+quit | L6 |
| 187 | xlive!#75 | host | 23.105 | mission+quit | L2 |
| 188 | fmodex!?setloopcount@channel@fmod@@qag?aw4fmod_result@@h@z | host | 23.108 | mission+quit | L6 |
| 189 | fmodex!?setspeakermix@channel@fmod@@qag?aw4fmod_result@@mmmmmmmm@z | host | 23.108 | mission+quit | L6 |
| 190 | fmodex!?setfrequency@channel@fmod@@qag?aw4fmod_result@@m@z | host | 23.108 | mission+quit | L6 |
| 191 | fmodex!?setvolume@channel@fmod@@qag?aw4fmod_result@@m@z | host | 23.108 | mission+quit | L6 |
| 192 | fmodex!?getaudibility@channel@fmod@@qag?aw4fmod_result@@pam@z | host | 23.108 | mission+quit | L6 |
| 193 | fmodex!?isvirtual@channel@fmod@@qag?aw4fmod_result@@pa_n@z | host | 23.108 | mission+quit | L6 |
| 194 | fmodex!?isplaying@channel@fmod@@qag?aw4fmod_result@@pa_n@z | host | 23.108 | mission+quit | L6 |
| 195 | fmodex!?getposition@channel@fmod@@qag?aw4fmod_result@@paii@z | host | 23.599 | mission+quit | L6 |
| 196 | fmodex!?stop@channel@fmod@@qag?aw4fmod_result@@xz | host | 23.599 | mission+quit | L6 |
| 197 | fmodex!?release@sound@fmod@@qag?aw4fmod_result@@xz | host | 23.599 | mission+quit | L6 |
| 198 | d3dx9_40!d3dxloadsurfacefromsurface | host | 26.135 | mission+quit | L4 |
| 199 | fmodex!?setlooppoints@sound@fmod@@qag?aw4fmod_result@@iiii@z | host | 29.812 | mission+quit | L6 |
| 200 | d3dx9_40!d3dxfloat32to16array | host | 30.563 | mission+quit | L4 |
| 201 | fmod_event!?start@event@fmod@@qag?aw4fmod_result@@xz | host | 30.564 | mission+quit | L6 |
| 202 | fmod_event!?getchannelgroup@event@fmod@@qag?aw4fmod_result@@papavchannelgroup@2@@z | host | 30.564 | mission+quit | L6 |
| 203 | fmodex!?addgroup@channelgroup@fmod@@qag?aw4fmod_result@@pav12@@z | host | 30.564 | mission+quit | L6 |
| 204 | fmod_event!?setpitch@event@fmod@@qag?aw4fmod_result@@mw4fmod_event_pitchunits@@@z | host | 30.564 | mission+quit | L6 |
| 205 | fmod_event!?setvolume@event@fmod@@qag?aw4fmod_result@@m@z | host | 30.564 | mission+quit | L6 |
| 206 | fmod_event!?set3dattributes@event@fmod@@qag?aw4fmod_result@@pbufmod_vector@@00@z | host | 30.564 | mission+quit | L6 |
| 207 | fmod_event!?setpaused@event@fmod@@qag?aw4fmod_result@@_n@z | host | 30.564 | mission+quit | L6 |
| 208 | fmodex!?set3dpanlevel@channel@fmod@@qag?aw4fmod_result@@m@z | host | 30.564 | mission+quit | L6 |
| 209 | fmodex!?set3dattributes@channel@fmod@@qag?aw4fmod_result@@pbufmod_vector@@0@z | host | 30.564 | mission+quit | L6 |
| 210 | fmodex!?setchannelgroup@channel@fmod@@qag?aw4fmod_result@@pavchannelgroup@2@@z | host | 30.564 | mission+quit | L6 |
| 211 | fmod_event!?getstate@event@fmod@@qag?aw4fmod_result@@pai@z | host | 30.564 | mission+quit | L6 |
| 212 | fmod_event!?getparameter@event@fmod@@qag?aw4fmod_result@@pbdpapaveventparameter@2@@z | host | 30.564 | mission+quit | L6 |
| 213 | fmod_event!?stop@event@fmod@@qag?aw4fmod_result@@_n@z | host | 31.851 | mission+quit | L6 |
| 214 | fmod_event!?setvalue@eventparameter@fmod@@qag?aw4fmod_result@@m@z | host | 31.852 | mission+quit | L6 |
| 215 | kernel32!deletefilea | host | 153.353 | mission+quit | L3 |
| 216 | kernel32!writefile | host | 153.375 | mission+quit | L3 |
| 217 | kernel32!deletecriticalsection | host | 153.390 | mission+quit | L2 |

- **SuspendThread:** the guest can never call it.
  - It is not in the exe's import table (IMPORTS.tsv: 0 rows).
  - The string "SuspendThread" is nowhere in bsp_guest.exe, so GetProcAddress cannot reach it either.
  - 165 win4060 guest64.log files (`g2d_wt\out\w4060\*`) never name it.
  - Only our own tools call ::SuspendThread on the host side: clean/own/shared/retired_watch.cpp, clean/capture_calls.cpp, the
    sampler/load_prof features. On Linux those need another way (a signal to the thread) if they are ever wanted there.
  - So refusing it in threads_linux.cpp costs nothing.
### 22.12 L1: the player's C++ rows in the Linux boot (bsp_boot_rows)
- `clean/linux/boot/rows.mk` builds the rows on big, 3,215 units in about 6 minutes at -j14.
  - Same units and per-unit flags as the Linux host's player build, without the host's own 3 units (bsp_linux_sim, snapshot, harness).
  - Compiled against boot.exe's runtime headers: thread_local globals (no BSP_ORACLE_RUNTIME), -fnon-call-exceptions.
  - Plus `clean/replace.cpp` (replace_install as boot.exe does it), `clean/entry.cpp` (the wraps' row registry), `boot/engine_log.cpp`
    and the generated `o/k3_exe.o`.
- `rows_weak.cpp` holds what MSVC's /alternatename gives boot.exe: no-op installs of the instruments; `path_map` stays the identity
  until L3 lands.
- `clean/replace.cpp`: the stop note is under `#if` (no unwind table walk on Linux). New `G64_ROWS_LIST=<file>` on both platforms
  (address and module of every row that runs). MSVC compiles it.
- **Check** (`rows_run.sh`, after `boot_run.sh`):
  - The two lists match, compared with `rows_check.py`: bsp_boot_rows with G64_ROWS_LIST against the Linux host's own choice
    (`bsp_native` ROWS_LIST, same source, same replace.ini and bsp_ultra.ini).
  - **ROWS SAME: 30,096 addresses, hash 19aa402a7e94 on both.** The boot logs "30091 functions on, 191 off, 27 refused".
  - 19 rows are shown apart (18 auto_network, 1 lanec_network): the B20.5 translation the boot links no longer has those functions
    (network removed by 2b), while the rows' tree (this lane's host build) is older. They line up once the rows and the translation come
    from the same commit.
  - Plant: replace.ini with physics_port=0. **ROWS PLANT CAUGHT.**
  - Windows comparison: boot.exe writes the same list with G64_ROWS_LIST; needs one run on win4060 (with the import-order run).
- bsp_boot_rows boots like bsp_boot: rows installed, then the same M1 meter stop at kernel32!GetSystemTimeAsFileTime.

### 22.12 L1: rows compared with Windows (win4060 hidden flight LP_ORDER2)
- The same test build also writes the rows that run (`BSP64\logs\rows_list.txt`, as `G64_ROWS_LIST`); flight LP_ORDER2 PASS (IJN12, 60 s).
  Windows log: "clean C++: 30100 functions on, 169 off, 10 refused".
- `rows_check.py` Windows list (30,107) vs bsp_boot_rows (30,096): **30,087 addresses the same**; ROWS DIFFER by 20 + 9, all explained by the
  two trees not being the same version (B20.51g vs linux_p, whose replace.ini and rows date from 16.12):
  - only on Windows (20): draw_calls 10, less_draws 1, render_core 1 (renderer-side boot units, not in the Linux rows build yet: L4),
    auto_menu 2, shared_observers 2, menu_options_screen_refresh_game_rows 1, auto_ai 1, weapon_director 1 (rows newer than linux_p).
  - only on Linux (9): auto_network 5, engine_log 1, auto_mission 1, game_world 1, auto_scene 1 (rows B20.51g's translation refuses or
    switches off).
- To get ROWS SAME on both: merge the B20.5x tree into linux_p (source + replace.ini), then rerun `rows_run.sh` and one LP_ORDER-style flight.
  Lists: `g2d_wt/out/w4060/LP_ORDER2/logs/rows_list.txt`, big `~/bsp_ci/agents/linux_p_boot/x64/runr/boot_rows.txt`.
### 22.12 M1 join (linux_m1, worktree w/lxm1): the boot reaches the game's first Present on Linux
- Branch linux_m1 = linux_p + linux_l2 + linux_l6 + linux_l5 + linux_l4 + linux_l3 (d488c6011) + linux_p again. bsp_boot_rows links
  boot.exe's runtime, eh, the translation (core.a), the player's rows, the imports of L2/L3/L5/L6 (boot.mk IMP_O) and L4's d3d9 facade objects (D9_O, no r4 lib: null renderer).
- Run (big, hidden: SDL offscreen, SDL_AUDIODRIVER=dummy, live sound/window/films 0): `bash src/x64/clean/linux/boot/m1_run.sh 'bash clean/linux/boot/m1_build.sh && M1_PLANT=1 bash clean/linux/boot/m1_boot.sh 20'`.
  Game data: ~/bsp_ci/game_data_b20 on big (20 GB copy of BSP_Source/out/game without bin/logs/movies; private models: never published).
- **Result: `boot: first present at 1122-1173 ms`, `imports: 152 called, 0 open`, M1 PASS; plant G64_UNBIND=kernel32!queryperformancefrequency: stop named, no present: CAUGHT.**
- Fixes on the way: L2 on the boot's windows.h (k32_posix.h slimmed; events/semaphores/mutexes/waits on kobj + kobj change counter; quit_wait);
  row BF3A80 string block 16 bytes short (also a Windows bug; fix_bf3a80_block 655e55a6f + tools/checks/row_import_blocks.py); Windows environment
  words (NUMBER_OF_PROCESSORS); jobs.h with 0 helpers on Linux; KUSER_SHARED_DATA page at 7FFE0000 (patch CACHEGUARD reads InterruptTime);
  guest pthreads with an 8 MB stack (static TLS of the rows ~390 KB: EINVAL); user32 on SDL: class atoms, window extra bytes, WM_MOVE/WM_SIZE only
  on change, 1280x720 offscreen screen, plain window without Vulkan, SDL RTLD_GLOBAL + ring::window_of; a first-start options.txt in the test overlay.
- Open after M1: with live sound=0 (FMOD silent) the boot faults 0.3 s after frame 1 in aup::load_event_group_a83850 (a null FMOD event object);
  Windows test runs use sound=2 (mixer, no sound card). jobs.h helpers, the r4 renderer in bsp_boot (M2), rows/translation from b20rel (ROWS SAME).
### 22.12 ROWS SAME: linux_rows = linux_m1 + b20rel (B20.51/53), worktree w/lxrows
- Branch linux_rows: linux_m1 81a440751 + b20rel a28236662 (349 commits). One conflict, d3d9/ring.cpp (Linux parts kept, B20.51's perfStart, cfg_in and
  burst shots added; the core count on Linux from std::thread::hardware_concurrency). FMOD sound=0 fix f6d81c268 kept. The row sources (clean/own,
  gen_src, modules.json, config/game/replace.ini and bsp_ultra.ini) are now byte-for-byte those of b20rel.
- Lanes on big: `~/bsp_ci/agents/lxrows_host` (host tree, `linux_sim.sh` LH_EXTRA=player + bsp_native) and `~/bsp_ci/agents/lxrows` (core, rows, l4, x64).
  Translation: g2d_wt `out/core_c_w.../game_core/gen` (= the one of B20.53's boot.exe; same bytes as lxm1's core/gen), guest: B20.53's bsp_guest.exe
  (069f28fa, not lxm1's 8057f7ed). Built on big (g++ 13): the A40 has gcc 11 / glibc 2.35 only and the runs need big's game data.
- Fixes to build B20.51's tree on Linux:
  - compat_gcc.h: sprintf_s (own/weapons/parts/weapon_groups.cpp uses it without windows.h); inc/windows.h keeps its pair under BSP_COMPAT_SPRINTF_S.
  - own/weapons/torpedo_sight.cpp (new): left out of the host (wrap_fn; the oracle runtime has none), built in the boot (rows.mk BOOT_EXTRA, with
    hud_readouts, missile_map, aam_lock); rows_weak.cpp: weak no-op hud_readouts_install / torpedo_sight_install.
  - d3d9/linux/build_l4.sh: -Ix64 (b20rel e5c2289e8: d3d9/*.cpp include "clean/gen_src/...").
  - rows_run.sh links the facade (../l4) and the test driver, so one bsp_boot_rows serves ROWS, M1 and M5. m1_boot/m2_boot/m5_mission/m6_gdb take
    the lane's own replace.ini when it has one (else linux_p's, as before).
  - **Bug found (also in linux_m1):** imports/linux/k32_posix.cpp `GetPrivateProfileStringA` returned void. The rows' gen_src/dll/settings.cpp is compiled
    against native/inc/windows.h, whose inline GetPrivateProfileIntA tests that return value; the link takes k32_posix's (same mangled name), so
    ultra::IniInt read garbage and fell back to the default: every [section] switch of bsp_ultra.ini was off in bsp_boot_rows (lift_lab, physics_port,
    math_geom, last46, weapon, coord, subai, gunbot ... not installed). lxm1 boot: "29832 functions on, 444 off". Now DWORD + the header's reading
    ('\' paths, ';' lines, quotes, cut not refused), GetPrivateProfileIntA as Win32 (0x/0o/0b, else decimal).
- **Rows (big, `rows_run.sh` LB_NAME=lxrows LH_NAME=lxrows_host): boot "30089 functions on, 172 off, 8 refused"** (Windows B20.53: 30100 on, 169 off, 10 refused).
- **Linux boot vs Windows** (`rows_check.py boot_rows.txt g2d_wt/out/w4060/LP_ORDER2/rows_list.txt --refused boot.txt`): 30,094 vs 30,107, **30,093 the same**;
  - only on Windows (14): draw_calls 10 + render_core 1 (renderer-side boot units, not in the Linux rows build: L4), 005F42D0/005F58F0 auto_menu +
    005F4C90 menu_options_screen_refresh_game_rows (left_out.txt: the options-menu rows of the FPS overlay option, perf_overlay_option.cpp is windows.h);
  - only on Linux (1): 004254B0 engine_log (boot/engine_log.cpp in the rows build).
  - The Windows list is LP_ORDER2's (B20.51g test build with G64_ROWS_LIST); B20.53 flights (B2053F_usn13/tara/jm05, a28236662) log the same counts
    (30100/169/10/1102 older), and the row sources did not change after it. A list from a build of this tree needs a Windows build with G64_ROWS_LIST
    (replace.cpp has it now) and one win4060 flight.
  - Plant (physics_port=0): ROWS PLANT CAUGHT.
  - The Linux host (bsp_native ROWS_LIST, 29,772) is now the one that differs: 322 rows of lanec_shared/lanec_menu/no_xlive_pipe/lanec_save/... are on
    in the boot and on Windows, not in the host's pick. Host-side, open (rows_run.sh still prints ROWS DIFFER for boot vs host).
- **M1 (m1_boot.sh 40, hidden): first present at 1006 ms, 184 imports called, 0 open, M1 PASS; plant CAUGHT; SOUND OFF PASS (9 groups); sound plant CAUGHT.**
- **M5 (m5_mission.sh IJN11 60 s, hidden, audio off, null renderer): M5 PASS IJN11: 60 s game time in 61 s real, 3568 frames, player alive 100 %, QUIT 0.**
