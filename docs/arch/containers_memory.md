# Containers and memory

## What it does
This subsystem is the shared foundation that lets the 64-bit C++ port read and modify the original 32-bit game's data without breaking compatibility with code that is still translated. Whenever a ship, plane, weapon, UI screen, or mission script stores a list of objects, allocates a text label, acquires a lock, or runs math and string formatting, it goes through these containers, pools, and C runtime helpers using the exact 32-bit memory layouts the game expects.

It also hosts the cross-cutting plumbing that keeps the port fast and maintainable: named struct views and centralized engine limits so modders can find and raise caps safely, a lock-light worker dispatcher (`frame_jobs`) that cuts OS wait overhead during frame updates, direct C++-to-C++ call bindings (`k3_direct`) that skip the runtime lookup table, an adapter (`PortMem`) for templated AI ports, and a small set of low-level lifted "islands" for functions that cannot yet be written as plain C++.

## Main files and classes
| Path | Role |
|---|---|
| `src/x64/clean/own/shared/game.h` | 32-bit pointer bridge (`Ref<T>`), typed calls into game/translated code (`call`, `callRegisters`, `callFloat`, `callVirtual`), and replacement macros (`GAME_MEMBER`, `GAME_METHOD`, `GAME_REGISTERS`, `GAME_STDCALL`, `GAME_CDECL`, `install`). |
| `src/x64/clean/own/shared/views.h` | `FIELD` union macro for zero-overhead views of game structs at fixed disassembly offsets. |
| `src/x64/clean/own/shared/limits.h` | Central catalog (`game::limits`) of engine caps (`kInlineVertexStreams`, `kMaxVertexStreams`, `kLevelsInMesh`, `kMostFrameJobs`, `kMissilesInFlight`, `kWeaponGroups`, etc.), noting which are fixed by memory layout. |
| `src/x64/clean/own/shared/memory.h`, `src/x64/clean/own/shared/memory.cpp` | Game heap wrappers (`allocate`, `release`), critical-section locks (`Lock`, `Guard`), `Singletons`, and the small-block `Pool` / `FreeRing` (`poolAllocate`, `poolRelease`) serving blocks under 150 bytes (used by every `String`). |
| `src/x64/clean/own/shared/strings.h`, `src/x64/clean/own/shared/strings.cpp` | 8-byte game `String`, RAII `OwnedString`, `NumberText`, `TextBuilder`, and case-insensitive name comparisons (`compareNames`, `sameName`) backed by the small-block pool. |
| `src/x64/clean/own/shared/containers.h`, `src/x64/clean/own/shared/tree_core.h` | Layout-exact containers (`Array<T>`, `Vector<T>`, `List<T>`, `Tree<T>`, `Counted<T>`, `CountedObject`, `Element<T>`) and shared red-black tree balancing/walking (`TreeNode`, `TreeObject`, `link`, `unlink`). |
| `src/x64/clean/own/shared/library_arrays.h`, `src/x64/clean/own/shared/library_arrays.cpp`, `src/x64/clean/own/shared/library_arrays.inc` | Deduplicated template bodies (`VectorObject`, `ListObject`, `Words`) replacing thousands of duplicated `std::vector`, `std::list`, and growing-array routines in the exe. |
| `src/x64/clean/own/shared/library_objects.h`, `src/x64/clean/own/shared/library_objects.cpp`, `src/x64/clean/own/shared/library_objects.inc` | Shared `deleteObject`, singleton creation/teardown (`getSingleton`, `getStateless`), and fixed-size `ObjectPool` allocation (`takeObject`, `giveBack`, `freeEmptyBlocks`). |
| `src/x64/clean/own/shared/library_trees.h`, `src/x64/clean/own/shared/library_trees.cpp`, `src/x64/clean/own/shared/library_trees.inc` | Shared `std::map` / `std::set` routines (`lowerBound`, `insertUnique`, `insertHint`, `eraseOne`, `eraseRange`, `copyTree`) built on `tree_core.h`. |
| `src/x64/clean/own/shared/observers.cpp`, `src/x64/clean/own/shared/tick_order.cpp` | Bidirectional observer links (`Endpoint`, `Link`, `detach`, `find`) and the ordered per-frame tick hierarchy (`Node`, `moveUnder`, `remove`). |
| `src/x64/clean/own/shared/mesh_levels.h`, `src/x64/clean/own/shared/mesh_streams.h`, `src/x64/clean/own/shared/mesh_streams.cpp` | Side tables extending 32-bit mesh objects past 4 LOD levels (`MeshLevels`, `LongLevelLists`) and 6 inline vertex streams (`Slots`, `at`, `put`, `releaseAll`). |
| `src/x64/clean/own/shared/vectors.h`, `src/x64/clean/own/shared/geometry.h`, `src/x64/clean/own/shared/geometry.cpp` | Shared math types (`Turn`, `Pose`, `Matrix`, `Box`, `Exact`) and helpers (`inverseOf`, `viewFrom`, `enterBox`, `squareToUp`). |
| `src/x64/clean/own/shared/frame_jobs.cpp`, `src/x64/clean/own/shared/os_sync.h` | Replacement for the game's `JobList` (`start`, `worker`, `takeJobs`, `waitForJobs`) using atomic `Board` counters and `os::WaitOnAddress` / `os::WakeByAddressAll` (Windows sync API or Linux futex). |
| `src/x64/clean/own/shared/k3_direct.h`, `src/x64/clean/own/shared/k3_direct.cpp` | Generated direct C++-to-C++ call wrappers (`callVia`, `callRegistersVia`, `callFloatVia`) and startup consistency check (`x32::k3_check`). |
| `src/x64/clean/own/portmem.h` | `x32::PortMem` and `port_return`: memory, guest-stack `local()`, and call adapter for templated AI ports. |
| `src/x64/clean/own/crt.cpp`, `src/x64/clean/own/crt/crt2008_shim.h`, `src/x64/clean/own/crt/crt2008_math.h`, `src/x64/clean/own/shared/va_places.h` | x64 shim for the pure C runtime (`crt2008` memory, string, ctype, `qsort_ctx`, `sprintf`/`sscanf`, x87/SSE2 math, 64-bit integer ops) plus cross-ABI `VaPlaces` for guest varargs. |
| `src/x64/clean/own/legacy/islands.cpp`, `src/x64/clean/own/legacy/lift_macros.h` | Four lifted low-level "island" functions (`Weapons_FireGroupLoop_Island`, `Function_90CB40_Island`, `XLiveTaskStubPair_ResetToBase_Island`, `MovieDecoder_Open_VtordispThunk_Island`) using `CALLF`/`TAILF`/`RET` macros. |
| `src/x64/clean/own/CONVENTIONS.md` | Rules for keeping game addresses in `src/game/exe/exe.tsv` and naming all other values/offsets in decimal with units. |

## Data flow
```mermaid
flowchart LR
    Own["Game modules (src/x64/clean/own/*)"] --> GameH["shared/game.h + views.h"]
    Own --> Containers["shared/containers.h + tree_core.h"]
    Own --> Strings["shared/strings.cpp"]
    Own --> PortMem["own/portmem.h (PortMem)"]
    Containers --> Mem["shared/memory.cpp (Heap + Pool)"]
    Strings --> Mem
    Lib["shared/library_*.cpp"] --> Containers
    Lib --> Mem
    GameH --> K3["shared/k3_direct.h (callVia)"]
    GameH --> Dispatch["Runtime dispatcher (x32::call / asm_call)"]
    PortMem --> Dispatch
    K3 --> Own
    Dispatch --> CRT["own/crt.cpp + own/crt/*"]
    Dispatch --> Jobs["shared/frame_jobs.cpp + os_sync.h"]
    Dispatch --> Legacy["own/legacy/islands.cpp"]
```

## How it is tested
- **Fault sim and ABI gates (`tools/faultsim`)**: `tools/faultsim/gate/gate.py` runs `tools/faultsim/abi/abi_check.py --strict` (checking struct layout, pointer widths, and by-value structs across `src/x64/clean/own` and `src/game`) and `tools/faultsim/abi/conv_check.py` (calling conventions against `bsp_hybrid.exe`), then runs guarded-heap sweeps and replays flight captures ingested by `tools/faultsim/faultsim.py`.
- **Linux test host (`src/x64/clean/linux`)**: `src/x64/clean/linux/linux_sim.sh` compiles `own/shared/{geometry,library_arrays,library_objects,library_trees,memory,observers,strings,tick_order}.cpp` directly into the Linux `sim` host (where `K3_VIA_DISPATCHER` routes direct calls through the dispatcher and `os_sync.h` maps to futex) and runs `ships`, `captain`, `gunnery`, `integrate`, `lead`, `snap`, `snapframe`, `r4null`, and `msl_step`.
- **Unit, parity, and build checks**: `src/x64/clean/tests/writer/{strings_test,library_arrays_test,library_trees_test,geometry_test}.cpp` compare containers, strings, pool, and geometry against the exe; `src/x64/clean/tests/crttest.cpp` checks `own/crt.cpp` registers, `st0`, `errno`, and memory bytes against the translated CRT; `src/x64/clean/tests/limits/run.py` tests `mesh_streams.cpp` at both 6 and 16 streams; `tools/build/exe_names.py check`, `tools/build/k3_names_check.py`, and `tools/build/mesh_streams_check.py` enforce address conventions, K3 call/target consistency, and model stream limits.
- **Short flights on a real PC**: `tools/_retired/old_build_20261219/run.py` (e.g., `mission=IJN11 play=60`) and `tools/_retired/old_build_20261219/gate.py` (five missions at 60 s and 300 s) verify end-to-end runs; `src/x64/k3/k3_gate.sh` checks flights for `K3: ... 0 bypass`, zero `K2_DEAD_CALL`, and no `STOP` lines in `guest64.log`.

## Notes / gotchas
- **Address-space rule (`shared/game.h`, `shared/containers.h`)**: Any object seen by game code must live below 4 GB (game memory or guest stack, never 64-bit `new`/`malloc`). `List<T>` and `Tree<T>` require `alignof(T) <= 4` to match the 32-bit node layout, and structs larger than 8 bytes must be taken by reference in `GAME_*` replacements (`clean/entry.h`).
- **Intentional differences from the exe (`shared/CHANGES.md`)**: When the 7 MB small-block pool fills up, blocks spill to the heap instead of writing past the end; `String` clamps negative lengths to 0, handles self-assign/append safely, and returns on empty-pattern replace; `Tree` erase on the end node is a no-op instead of throwing; growing arrays allocate the new buffer before freeing the old; exact float-to-text ties round to even; `viewFrom` and `enterBox` resolve degenerate/grazing cases cleanly.
- **CRT shim fallbacks (`own/crt.cpp`)**: Invalid arguments, non-`"C"` locales (`[0x109DE1C] != 0`), NaN/Inf/subnormal math results, and division by zero fall back to the translated CRT so original error/exception paths stay intact. `pow` and `rand` live under a separate `crt_slow` switch because they are slower than the translated versions.
- **K3 bypass and naming checks (`shared/k3_direct.cpp`, `tools/build/k3_names_check.py`)**: If a `replace.ini` switch turns off or wraps a K3 target, `x32::k3_check()` logs `K3_BYPASS` at startup; `k3_names_check.py` fails the build if a `callVia*(k3_A, X, ...)` pair names mismatched addresses.
- **Legacy islands (`own/legacy/islands.cpp`)**: `Weapons_FireGroupLoop_Island` preserves inline jumps into the binary `WPNCYCLE6` patch until the C++ replacement takes over; the remaining three islands await replay coverage before converting to clean C++.
