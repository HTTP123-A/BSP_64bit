# guest64: can the game's code run inside one 64-bit process? (14/12/2026, BSP_Source b6a4f7a)

**Short answer: yes, but not in the form proposed.** The existing LIFT + ENV code alone cannot run without the exe: it calls about **4,500 exe functions that have no C++**. The project's own lifter (`ui_menu/tools/x32lift.py`) can translate **the whole exe**, and this prototype did it: 44,932 functions, all compiled for x64, linked into one 47 MB program with no missing callee. A chain of real game code in it gives the same memory as the exe, byte for byte. I recommend it, with a 1-2 week test first (section 7).

Marks: **P** = proven here (counted or run). **E** = estimate. Nothing was run in the game. "Reference" = the exe's own bytes in Unicorn.

## 1. Coverage: what has no C++
| | functions | instructions | |
|---|---|---|---|
| Named functions in the exe | 26,111 | 3.3 M (linear count, includes data) | P |
| With C++ (hook tables of 51 flights + lifted bodies) | 4,963 | | P |
| Really called in those flights | 3,128 | | P |
| **Called by address from our C++, but no C++ exists** | **4,486** | 414,000 | P |
| Same, plus everything those call directly (closure of 5,432 addresses found in our sources) | **9,337** | 1.03 M | P, upper bound: error paths are included |
| No C++ and seen running (sampled address or real return address, 09/12 and 12/12) | 1,115 | 190,000 | P, lower bound |

- Of the 1,115: game code 752, Lua VM 152, strings/containers 114, CRT 82, Lua wrapper 15. Examples: `NativeString_Assign` (2,097 uses in our sources), `LuaObject_*`, `OceanFft_Transform`, `FrameJobPool_WorkerMain`.
- **This also hits today's plan.** Stage 16 says the 857 library functions "go with the exe". They do not: our C++ calls them. Today's plan has to replace roughly 4,500-9,000 more functions than the 4,650 it counts.
- Closing the gap by machine: x32lift translates 25,494 of 25,550 listed functions unchanged. I added ~100 lines for SSE2 doubles, `fcom` and string instructions, nearly all for CRT maths. 40 of about 2.3 M instructions are left as a trap (segment registers, odd CRT code). **P**
- About 19,000 extra code pieces are not in the name list (destructors, thunks, cleanup pieces). The lifter finds them, but some may be data read as code. **E**

## 2. Does LIFT and ENV code compile for x64?
- **LIFT: all 3,169 lifted bodies compile (63 files, both x87 precisions). P.** It needs one 60-line x64 Env (`proto/env64.h`) instead of the hand-made x86 ones, and one size check relaxed in `x32common/include/dcall.h:104`.
- **The 322 source files of bsp_ultra.dll with their x86 branch forced on for x64 (P):**

| files | result |
|---|---|
| 105 + about 24 lifted files | clean |
| 47 | generated x86 thunks and bridges: not needed any more |
| 28 | stop first at the inline asm in the module's Env header: the common Env solves that, the rest shows only after it |
| 79 | own inline asm or naked stubs (`b8_*`, `last46`, `frame_cost_calls`, `wpn`, `jetland`): rewrite or drop |
| 13 | only "pointer is 4 bytes" checks |
| ~26 | TEB (`__readfsdword`), `CONTEXT.Eip`, mixed |

- Calling conventions vanish: every function has the form `f(Cpu&)`, with registers and stack in guest memory. No `ret N`, no callee-saved registers, no naked thunk. Hand-written ENV entries (2,988 hook rows) need one generic adapter that reads their arguments from the guest stack. **E: 1-2 days**; done by hand here for one.

## 3. Calls from outside, threads, exceptions
| Obstacle | Count (P) | State |
|---|---|---|
| Virtual / indirect calls | 25,154 sites | Address -> C++ table. **Works**, about 190,000 calls in the test |
| Lua C functions, both directions | | **Work**, including a host function called by the guest's Lua |
| setjmp / longjmp | 1 function (Lua protected call) | **Works**: error, nested error, coroutine |
| C++ try/catch | 538 functions, 683 try blocks; 895 functions throw | **Not done.** Needs the same resume trick as setjmp plus our own `RtlUnwind`. 6,696 more only clean up |
| Threads | 11 functions call CreateThread | One `Cpu`, one guest stack and one small TEB each. Easy, not tested |
| Imports | 443: xlive 106, fmod 83, D3DX 14, Bink 13, user32 31, kernel32 156 | 20 done here. xlive, sound, input, files already have our own code |
| D3D9 | 1 import | Already our own null device (`r4null.cpp`, 2,456 lines; `null_device=1`). Its objects must move to guest memory with guest vtables |

## 4. Memory
- A fresh x64 process with d3d11, d3d12 and dxgi loaded leaves **all 4 GB below the limit free except two 4 KB pages**. 0x400000 + 14 MB and a 2 GB heap mapped in 60 of 60 starts. **P.** Normal 64-bit allocations go far above, so they do not compete.
- The game would get nearly 4 GB for itself alone; today it shares that with DLLs, thunks and buffers.
- The sized pools (0xBD1510) run unchanged on top of `HeapAlloc`. **P.** Only allocator imports need to return addresses below 4 GB.
- D3D buffers: the null device hands out plain memory, so it can come from the guest heap. Real GPU memory stays in the renderer.
- Shared sections use keys, never pointers, so they keep working. Later, inside BSP.exe, they become plain memory.

## 5. Numbers (x87)
- Lifts already compute in SSE2 doubles and round after each step to 24 or 53 bits, chosen by the guest's control word at run time. x64 does exactly the same. Both modes gave **0 differing bytes**. **P**
- Known gaps: x32lift rounds twice in rare tie cases (fxlift has the fix: copy it); `fsin`/`fcos` (about 200 sites) are not bit-equal to the x87 chip.
- Cost: Lua benchmark 3.2 s against 1.4 s for the clean native VM = **2.2 times slower** (P, busy PC). Hot functions will need clean C++. On the other side, about 200,000 bridge crossings per frame from our C++ to our C++ (`direct_calls_1312`) become plain calls.

## 6. Prototype (`guest64.exe`, 47 MB; sources `proto\`, `lifter\`, `tools\`; `build.sh`, `run.sh`)
Maps the exe at 0x400000, starts Lua 5.1.1 from the exe's code, runs `proto/script.lua`, then:
1. `LuaTable_DumpSourceText` 0x43C530 and `LuaObject_IterateNext` 0xB67190 (**lua_lift**, unchanged source);
2. pool singleton 0x419CC0 (**app_core**, hand-written ENV, unchanged);
3. `LuaSlot_WriteArchive` 0x435D30: **virtual calls through guest vtable 0xCE4104**;
4. `SceneProperty_GetValueText` 0x8F0E20 (**ui_menu**, unchanged).

| Check against the reference | Result (P) |
|---|---|
| Text output, PC24 and PC53, with and without the repo's bodies | identical, 4 of 4 |
| Guest memory: 2.7 MB data + 9.2 MB heap | **0 bytes different**, 4 of 4 |
| 69 of the 147 static constructors found | **0 bytes different** (the other 78 need imports my small test Windows lacks) |

Not shown: window, pictures, sound, threads, try/catch, any mission.

## 7. Verdict
**Do it as "whole exe translated first, clean C++ on top".** Our tested hand ports and lifts replace the machine version through the same table, one by one, in the same process.

| | Today's plan | Whole exe in x64 |
|---|---|---|
| Functions to have before the 32-bit process can go | ~4,650 + 4,500-9,000 not counted | 0 by hand |
| Work that must be done | rewrite everything, each with a process boundary | ~340 import shims without xlive, D3D objects, 538 try/catch functions, 79 asm files, the exe patches |
| Time until no 32-bit process | many months (E) | 4-8 weeks to a playable mission, ±50 % (E) |

**Order**
1. **Milestone 1, 1-2 weeks (E): translated exe runs from its entry point to the main-menu loop**, no picture, log compared with the 32-bit game. This hits imports, threads, try/catch and files at once. Cheap way to find a stopper.
2. Main menu on screen through the existing frame packet and null device.
3. One mission (USN01), then speed.
4. Afterwards: today's clean rewriting continues, without any boundary.

Keep the 32-bit game as the reference until step 3 passes. Work already in progress is not lost: clean BSP.exe services and clean libraries are used by both.

**Biggest risk: code that is changed while the game runs.** Translated code never sees byte patches. `bsp_hybrid.exe` differs from the original in 74 places (feed the lifter with it), and the DLL patches more at run time (`patch_sites.tsv`: 79 lines). Each must become a C++ change. One forgotten patch = an old bug silently back. Second risk: speed of hot code in battle.

**I would reject the idea if** milestone 1 is not reached in 3 weeks, if wrong translations keep appearing at more than about one per 1,000 functions, or if a mission runs at less than half of today's speed after the hot functions use our C++.

**Mixed variant (only Lua, menus or AI move): worse.** No group is closed:

| Group | functions | different outside functions it calls | outside functions that call in |
|---|---|---|---|
| Lua VM + bindings + mission rules | 740 | 991 | 1,569 |
| Menus | 616 | 1,541 | 1,147 |
| AI | 209 | 436 | 209 |

(P, direct calls only; virtual calls come on top.) Every one of these would cross the process boundary and need the same guest memory in both processes.
