<!-- status: done (archived 2026-12-22, finished work) -->
# Step 10: one clean C++ tree, no translated code, no 32-bit layout — measurement and plan

Measured 15/12/2026 20:55-21:10 on the main PC. Read-only, one thread, idle priority: no build, no install, no game run.
Data: the installed B10.11 (`out\game`), `out\gen` (the lifter output that `build.py` makes), `out\bsp_guest.exe`, the autotrain_x tree
(`MOD\agents\sub\autotrain_x\clean`), and the Lenovo run `MOD\agents\sub\autotrain\obj\tour\G17_plain` (B10.11, 20:54, `count_calls.txt` = `*`).
Scripts and lists are in `docs/proposals/step10/` (they can be re-run; `reach_scan.py OUT.json` first, then `reach_refine.py OUT.json.pkl OUT2.json`).

## Tóm tắt (tiếng Việt)

- Bản chơi B10.11 vẫn mang **71.342 hàm dịch máy** (69.716 trong bảng chính + 1.626 bảng phụ; 2,9 triệu dòng C++ sinh ra). 24.560 địa chỉ đã có C++ bật
  (11.954 dòng ADDRESS=1 trong replace.ini, phần còn lại bật theo tên phần); thân dịch máy của chúng (2,0 triệu dòng, 69 %) chỉ còn chạy khi tắt công tắc
  (dòng `=0`), qua 24 chỗ `core_fn`, hoặc trong 4 đảo + ~1.912 hàm dịch máy nhúng trong module (ui_menu, physics_port, camera_input, scene_data).
- 46.782 hàm dịch máy KHÔNG có C++. Đo tĩnh: **~6.900 hàm còn tới được** (2.384 trong số đó là CRT/thư viện ở 0xBF0000+), **~39.900 hàm không ai gọi tới**
  (0,55 triệu dòng) -> xoá được, sau khi một lượt đếm trên Lenovo xác nhận 0 lần gọi. Mô hình đo bắt được 96,8 % số hàm C++ thật sự chạy trên Lenovo (thiếu 248).
- Đường vào mã dịch máy còn lại: bảng hàm ảo/bảng con trỏ trong .rdata (8.602 chỗ `callVirtual` đi qua bảng của game), 14.320 dòng C++ gọi thẳng
  1.383 hàm dịch máy theo địa chỉ, 78.951 dòng C++ gọi 9.879 hàm đã có C++ nhưng vẫn qua bộ chuyển địa chỉ (x32::call), 2.293 lệnh gọi gián tiếp trong mã dịch máy còn sống.
- Ràng buộc 32 bit: ảnh exe 32 bit nạp ở 0x400000 (biến toàn cục, bảng hàm ảo, chuỗi), boot.exe ghim /BASE 0x3F0000 /FIXED, heap khách dưới 4 GB,
  cấu trúc 32 bit trong C++ (102 nghìn `m32(`, 19 nghìn `Ref<`, 24,5 nghìn `static_assert(sizeof`, 5.509 `global<>(địa chỉ)`), x87 giả lập (Cpu.st/cw).
  Khuyên: giữ "con trỏ 32 bit trong vùng dưới 4 GB" như thiết kế cố ý (giống compressed pointers); chỉ bỏ ảnh exe, Cpu, x87 và bộ chuyển.
- Gộp exe: start.exe (launcher) + boot.exe + bsp_guest.exe (dữ liệu, nhúng làm resource) + bsp_r4.dll (đã có cờ BSP_R4_LIB, link tĩnh) -> một exe; bink64.dll
  (ffmpeg, LGPL) nên để riêng. Công cụ thử (bin\test) không vào bản chơi.
- Thứ tự: G0 đếm trên Lenovo -> G1 xoá ~39.900 hàm không ai gọi -> G2 một cây nguồn (BSP_Source build ra bản chơi) -> G3 khoá công tắc, xoá thân dịch máy của
  hàm đã có C++ -> G4 6.900 hàm còn lại + đảo + mã nhúng -> G5 bỏ bộ chuyển địa chỉ -> G6 một exe -> G7 (tuỳ chọn, rất lớn) bố cục 64 bit thật.

## 0. What builds the player program today (important for every stage)

There are two trees:

| Tree | What it links | Modules | Lifted |
|---|---|---|---|
| `C:\BSP\BSP_Source` (`build.py`, git main) | `out/bin/bsp64.exe` (91 MB): 299 own objects + 304 `out/gen` objects | 210 in `src/game/modules.json` | 69,716 + 1,626 (`out/gen`) |
| `MOD\agents\sub\autotrain_x` (`build.py`, agent ad7c) | **`boot.exe` of the player build** (116 MB, B10.11 = `d91006c6ccd5`, `obj\b1011_build.out`) | 2,482 (`clean\modules.json`), `clean\own` 7,027 files 54 MB, `clean\gen_src` 1,363 files 72 MB | `game_core.lib`, 71,417 functions |

So "one clean C++ tree" first means: the player `boot.exe` is built from BSP_Source. Today the C++ that makes the game 100 % lives in autotrain_x.

## 1. Which translated functions can still run, and how

### 1.1 Counts

| Set | Functions | Generated lines |
|---|---:|---:|
| All lifted (`exe_table` 69,716 + `more_table` 1,626) | 71,342 | 2,908,449 |
| C++ on at run time (`calls.txt` of G17_plain, all are lifted VAs) | 24,560 | 2,016,990 (their lifted bodies) |
| of these called at least once in that run | 7,863 | |
| Lifted, no C++ | 46,782 | 891,459 |
| ... reachable (refined static model, below) | **6,904** | 338,747 |
| ... of which CRT / libraries at 0xBF0000-0x122F000 | 2,384 | 113,328 |
| ... of which in our patch sections `.ultra/.ultra2` | 47 | |
| ... **not reachable: deletable after a run check** | **39,878** | **552,712** |

Size of the reachable 6,904: 694 have <=3 lines, 2,037 <=20, 3,881 <=200, 292 >200 lines.
Of the 39,878: 31,034 have <=20 lines (thunks, destructors, vtable slots of classes never built), 271 >200.
1,532 of the 1,626 `more_table` functions are not reachable.

`replace.ini` of B10.11: 11,954 `ADDRESS=1` lines (12,435 distinct addresses listed), 0 `ADDRESS=0`, 253 part switches `=1`, `all=0` plus 9 parts `=0`
(argcheck, convex_file, crt_slow, frame_jobs, luab, mission_archive_text, mission_awards, mission_checkpoint, mission_flow; address lines win over them).
The boot log says 24,549 functions on, 134 off, 12 refused, 792 older versions not used.

### 1.2 The model and how sound it is

`reach_refine.py`: roots = entry `00BFD2BD`, the 30 landing owners, every lifted address named in C++ text (both trees, deduplicated, `argcount.inc` left
out as metadata), every pointer block in `.data`/`.ultra2`. A pointer block of `.rdata` (a run of dwords that point into the image, e.g. a vtable with its RTTI
locator) counts only once live code names an address inside it (the constructor's `mov [ecx], offset vtable`). Edges: `s_XXXXXXXX` slots and constant
function addresses in the lifted body. For a function that is C++ now, its original body's callees and tables stand for the C++ body's (the C++ is a
translation of the same function).

Check against the Lenovo run: of the 7,863 C++ functions that were really called through the dispatcher, the model reaches 7,615; **248 missed (3.2 %)**,
list `step10/model_miss.txt` (window procedure `00BEDFB0`, sound `00A7C740`..., the boot "mark" functions such as `00738360`). These come in through
import shims (Windows callbacks, thread starts) and addresses the runtime computes. So: expect roughly 7,100 reachable lifted functions, not 6,904;
the 39,878 list must be confirmed by a run before deletion (stage G0).

Upper bound for comparison: if every function pointer anywhere in `.rdata`/`.data` counts (37,799 distinct), 36,625 of the 46,782 are "reachable".
The difference (about 30,000) is vtables and pointer tables that no live code names.

### 1.3 Paths into lifted code (all counted from the code)

| Path | Count | Where |
|---|---:|---|
| Fallback by switch: `ADDRESS=0` / part `=0` / `all=0` makes the lifted body run | 24,560 functions | `src/game/replace/replace.cpp` (set_fn), `clean\replace.ini` |
| Dispatcher `x32::call(c, va)` → `g_dir[va]` (C++ if set_fn, else lifted) | every guest call | `src/runtime/rt.cpp:234` |
| Lifted → lifted direct calls through slots (`CALLF/TAILF s_X`) | 135,200 edges in 71,311 bodies | `out/gen/g_*.cpp` |
| Indirect calls inside lifted bodies (`CALLI/TAILI`) | 24,325 sites in 6,993 bodies; **2,293 sites in 810 reachable bodies** | `out/gen` |
| Pointers to lifted functions in the guest image data | 54,066 dwords, 37,799 distinct (`.rdata` 37,238, `.data` 573, `.ultra2` 4); 30,217 pointer blocks, 1,008 named by live code | `out/bsp_guest.exe` |
| C++ virtual calls through the game's vtables (`callVirtual`) | 8,602 sites | clean\own, gen_src |
| C++ calls by address into **lifted** code (`call<>(0x..)`, `callRegisters`, `GuestFn`, `enter(c, esp, 0x..)`, ...) | **14,320 lines → 1,383 functions** | both trees |
| C++ calls by address into functions that are C++ already (still through the dispatcher) | 78,951 lines → 9,879 functions | both trees |
| `core_fn(va)`: calls the lifted body itself, whatever is on | 24 sites, 19 addresses (12 of them have C++ on) | `texture_files.cpp`, `asmx64.h`, `hot.h` (`enter(...core_fn(function))`), replace.cpp check |
| `gcall` (host → guest callbacks) | 15 | runtime, imports |
| `GuestFn<>` typed guest pointers | 380 | gen_src (subst_guestfn.py) |
| Islands (lifter body kept as named C++, `=0` runs the plain lifter body) | 4: `007C0D90` (WPNCYCLE6 patch), `0090CB40`, `00A43030`, `00A4C800` | `clean\own\legacy\islands.cpp` |
| Lifted code embedded in modules (own copies) | ui_menu 986 fns / 145,794 lines, physics_port 514 / 90,405, camera_input 376 / 33,908, scene_data 36 / 6,001 = **1,912 fns, 276,108 lines, 25 MB** | `clean\gen_src\modules\*\lift` |
| C++ still in lifter form (`Cpu& c`, guest stack) | 1,038 functions in `clean\own`; 13,202 `enter(c, esp, ...)` calls in 128 files; 27,731 `CALLF/CALLD/CALLI` uses in 39 files | clean |
| Landing points (longjmp / catch re-entry) | 30 | `g_table.cpp` landing_table |
| 540 `ADDR:module` pins (B10.11: one C++ per address) | 540 lines | `clean\replace.ini` |

### 1.4 Deletable today
- With nothing referencing them in the model: **39,878 lifted functions, 552,712 generated lines (19 % of out/gen)**. Not yet safe to delete blind
  (3.2 % miss rate above); G0 makes it safe.
- The 24,560 lifted bodies of functions that are C++: referenced only by the switch fallback, 24 `core_fn` sites, `hot.h`, the islands. Deletable once the
  switches are frozen (G3): another 2.0 M lines (69 %).

## 2. What ties the game to the 32-bit layout

| # | Tie | Evidence | Work to remove | Recommendation |
|---|---|---|---|---|
| T1 | Guest image file: `bsp_guest.exe` (x86, 12 MB) copied to 0x400000..0x1270000; `.rdata` vtables/strings/constants, `.data` initial globals, `.rsrc`, import table bound to 443 shims, our patches `.ultra/.ultra2` | `rt.cpp load_image`, `space.asm` | embed the file (resource) 0.5 d; extract `.rdata/.data` into a generated object 3-5 d | embed in G6, extract in G7 |
| T2 | Fixed addresses: `boot.exe /BASE:0x3F0000 /FIXED /DYNAMICBASE:NO`, `space.asm` holds 0x400000..0x1270000; `x32::host_code` assumes it | `build.py link`, `guestfn.h` | ends with T1 + T5 | keep until G7 |
| T3 | Guest globals by fixed address: 5,509 `global<T>(0xADDR)` + constants in `*_calls.h` | clean | 5-10 d (generate named C++ globals placed in a below-4 GB section) | G7 |
| T4 | 32-bit pointers in game objects: `Ref<>` 19,257, `m32(` 102,316, `static_assert(sizeof` 24,529 layout checks; heap `gmalloc` below 4 GB (one reservation 0x10000000.., 1,791 + 1,536 MB in the Lenovo log) | clean, `mem.cpp` | full 64-bit layout = rewrite of every struct and every reader: months | **keep** as a deliberate "compressed pointer" arena; it is legal 64-bit C++ |
| T5 | Guest dispatch: `x32::call`, `g_dir`, `exe_table`, `set_fn`, `replace.ini`; 78,951 + 14,320 C++ call lines by address; 8,602 virtual calls through game vtables; 380 `GuestFn` | runtime, clean | 3-6 weeks, mostly mechanical (generate direct calls / C++ vtables) | G5 |
| T6 | Emulated CPU: `Cpu` (eax.., guest stack `esp`, TEB `g_fs`, per-thread `attach`), 1,038 lifter-form C++ functions, 13,202 `enter(c, esp, ...)` | runtime/eh, clean\own | with G4 / G5 | G4-G5 |
| T7 | x87 state: `Cpu.st[8]`, `cw`, `rpc/xadd/...` rounding by control word (PC24 main thread, PC53 workers, ROADMAP note), `x87.asm` for fsin/fcos/fpatan/fyl2x; 38,506 `c.st/ST(/c.cw` uses in C++ | x32lift.h | goes away with T6; keep bit-exact results by choosing float vs double per thread as in the ROADMAP note | G4-G5, then optimisation step |
| T8 | Import shims: 443 Win32/xlive/fmod imports called with the 32-bit stack ABI | runtime/imports | replace by direct calls when the callers are C++ (G5) | G5 |
| T9 | Handles: `obj_new` tokens 0xE0000000+ for 64-bit HMODULE/SOCKET/COM; `host_fn` stubs give guest addresses to host functions | rt.cpp | with T5/T8 | G5 |
| T10 | Data files and saves | the save readers (`MissionScoreRecord_ReadArchive`, `PlayerProfile_ReadArchive`, `MissionSave_EncodeLuaState`) serialise field by field through archive objects; no fixed pointer was found in the code read | to verify: a save made by the 32-bit game must load and a save of ours must load back (Lenovo) | check in G0; only matters for G7 |
| T11 | Landing points / SEH re-entry (30) | rt.cpp `run_resume` | goes with G4 | G4 |

Bottom line: the realistic end of step 10 is "no lifted code, no Cpu/x87 emulation, no guest image file, no address dispatch, one exe", while game
objects keep 32-bit offsets inside a below-4 GB arena. Full native 64-bit structs (T3+T4) is a separate project, months, little gain for players.

## 3. Executables and DLLs today

| File (player build) | Bits | Size | Role | Merge |
|---|---|---:|---|---|
| `Battlestations Pacific x64.exe` = `start.exe` (`src/start/start.cpp`) | x64 | 194 KB | launcher: checks files, reads `boot.ini`, writes `bin\boot\paths.txt`, `CreateProcess bin\boot.exe`, watches the log for renderer errors, shows Vietnamese error boxes | move this code into boot.exe's `main` (read boot.ini directly, no paths.txt, same message boxes); link as `/SUBSYSTEM:WINDOWS` |
| `bin\boot.exe` | x64 | 116 MB (+103 MB pdb) | runtime, lifted code, all C++, d3d9 front end, imports | becomes the one exe, renamed |
| `bin\bsp_guest.exe` | **x86**, data only | 12 MB | the patched game image (`assets\ref\bsp_hybrid.exe` + patches, `tools/lifter/patches/image.py`); read by `load_image`, never executed | embed as RCDATA (or a linked section) and copy from there; later (G7) generate its sections |
| `bin\renderer\bsp_r4.dll` | x64 | 1.4 MB | D3D11 renderer + ocean (`r4core.cpp` already compiled with `/DBSP_R4_LIB`, `r4dll.cpp` is the DLL shell), loaded by `ring.cpp start_lib` with `LoadLibraryExW`, own /MT CRT | link `r4core` + ocean objects as a static lib, call `init` directly; drop the `bsp_r4_againN.dll` reload copies and the `bsp_r4host.exe` ring mode |
| `bin\imports\films\bink64\bink64.dll` | x64 | 281 KB | Bink films via ffmpeg (LGPL 2.1) | keep as DLL (LGPL relink rule), or link statically only for the private build |
| `bin\renderer\analysis\*`, `bin\clean\replace.ini`, `bin\boot\{d3d9.ini, live.ini, paths.txt}` | data | | shader analysis, switches, settings | analysis: resource or keep folder; replace.ini: gone after G3 (compile-time); d3d9.ini/live.ini: fold into boot.ini |
| `bin\test\*` (55 `entry_*` exes, `save_test32/64`, `xlive_test`, input_proxy), probe.exe | x86/x64 | | test tools, not in the player package since B10.4 | stay dev-only, not merged |

Merge steps (G6): (1) embed bsp_guest.exe → boot.exe reads its own resource, start.exe's file check drops one entry; (2) renderer as static lib (one CRT,
one heap); (3) launcher code into boot.exe, `boot.ini` beside the exe; (4) rename to `Battlestations Pacific x64.exe` in the package, remove `bin\boot.exe`,
`bin\bsp_guest.exe`, `bin\renderer\bsp_r4.dll`, `start.exe`; keep `bink64.dll`. The stop event `Local\BSP_x64_stop_<pid>` and the log paths used by
probe.exe/tour.py must keep their names. Each step alone is testable and is reverted by installing the previous package.

## 4. Staged plan

All stages: build at idle priority with at most 4 compilers, test on the Lenovo only (never on the main PC), install with the usual backup folder
(`_backup_game64\<previous>_<time>`) so a rollback is one copy. A stage is done when the usual Lenovo tour passes (menu, IJN01, IJN11, IJN31, USN15, Truk
map, save and load, Alt+Tab, quit code 0); re-fly only missions that fail after a fix.

| Stage | What | Size | Test | Rollback |
|---|---|---|---|---|
| **G0** measure (0.5 d, no code change) | Lenovo tours with `logs\boot\count_calls.txt` = the 46,782 lifted-only addresses (count_calls counts "whoever runs there, the translation too"); plus one save made by the 32-bit game loaded and a new save reloaded (T10). Output: `calls.txt` of lifted functions really run | tours only | the list of lifted functions with calls > 0 | nothing to roll back |
| **G1 delete unreferenced lifted functions** (1-2 d) | `tools/lifter/gen_all.py` gets a keep list = reachable (6,904) ∪ G0 hits ∪ the 24,560 with C++ (still needed as fallback) ∪ model misses; the other ~39,900 are not generated: their table entries point to one `dead_lifted(va)` stub that logs `dead lifted function %08X called` and stops. Link `/OPT:REF`. Expected: -0.55 M lines (-19 % of out/gen), faster first build | about 0.5 M lines out | Lenovo tour; grep guest64.log for `dead lifted` | previous package; or keep list = all |
| **G2 one source tree** (3-5 d, with ad7c) | BSP_Source builds the player boot.exe: bring `clean\own`, `clean\gen_src`, `clean\modules.json`, `replace.cpp`, `count_calls/time_calls`, `islands.cpp` into `src/game` (replace.cpp, pack.py, twicecheck.py stay ad7c's until handed over); one `build.py`; byte-compare behaviour with B10.11 by a tour | ~130 MB of sources moved, no logic change | tour + `replace.ini` gives the same "functions on" line as B10.11 | B10.11 package |
| **G3 freeze the switches, drop lifted bodies of C++ functions** (1 week) | resolve the 540 pins and the 530 double addresses to one C++ each; remove the 12 replaced `core_fn` uses and `hot.h`'s `core_fn(function)` path; make `replace.ini` compile-time (a generated table); stop generating the 24,560 lifted bodies. out/gen drops to ~7,000 functions (~0.34 M lines, 12 %) | 2.0 M lines out | tour; then the 4 long battles | previous package (no `=0` rescue any more after this stage: keep G2's package as the fallback build) |
| **G4 the remaining lifted code** (2-3 weeks) | (a) CRT/libraries 2,384 functions at 0xBF0000+: map to the host CRT (`crt_*` parts exist) or keep as C sources; (b) the other ~4,500 reachable: autocpp pipeline as for B10; (c) the 4 islands (WPNCYCLE6 → `game/features/wpn.h`); (d) the 1,912 functions / 276 k lines embedded in ui_menu, physics_port, camera_input, scene_data; (e) the 1,038 lifter-form `Cpu&` functions and 13,202 `enter(c, esp, ...)` calls; (f) 30 landing points | ~0.6 M lines rewritten | per part on the Lenovo, as in B10 | per-part switch still exists until G5 |
| **G5 remove the address dispatcher** (3-6 weeks) | generate direct C++ calls for the 78,951 + 14,320 call lines; game vtables in `.rdata` → C++ tables of function pointers built at start (8,602 `callVirtual` keep working, they read the table); `GuestFn` 380; import shims called directly; then delete `x32::call`, `g_dir`, `exe_table`, `set_fn`, `Cpu`, `x87.asm`, `x32lift.h` | runtime + generated changes | full tour + long battles + saves | previous package |
| **G6 one exe** (2-3 d, can run in parallel after G2) | the four merge steps of section 3 | small | start from a clean folder, films, renderer error box, quit code 0 | previous package |
| **G7 optional: real 64-bit layout** | extract the image sections (T1), named globals (T3), then struct by struct (T4) | months | | |

Order and reasons: G0 → G1 first (cheap, only deletes, shrinks every later build); G2 before G3 because the switches and pins live in the autotrain_x tree;
G6 can go any time after G2 (embedding bsp_guest.exe does not depend on the lifted code being gone); G5 only after G4, because the dispatcher is also how
lifted and C++ code reach each other.

## 5. Open points for Claude 1
- The 248 functions in `step10/model_miss.txt` show which entry paths the static model does not see (Windows callbacks through shims, boot "mark"
  hooks); G0's run list covers them.
- `bsp_test.dll` named in the task was not found in `out\bin` or `out\game\bin`; the test tools are `out\bin\test\*.exe`.
- ad7c owns `clean\replace.cpp`, `pack.py`, `twicecheck.py`; ship_wake work is separate. Nothing of theirs was changed.
