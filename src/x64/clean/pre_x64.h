// pre_x64.h - first include of every ported module file: system headers with the true compiler macros, then the 32-bit branch of our own sources.
#pragma once
#define NOMINMAX
#if defined(_WIN32)
#include <intrin.h>
#else
// Match port.py flags for both wrap discovery and compilation. BSP_X86 below
// selects guest layouts independently of the native owners.
#define X64_PORT 1
#define DCALL_ENABLE 0
#include <immintrin.h>
#endif
#include <algorithm>
#include <array>
#include <atomic>
#include <cmath>
#include <cstdarg>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <functional>
#include <initializer_list>
#include <map>
#include <memory>
#include <mutex>
#include <string>
#include <tuple>
#include <type_traits>
#include <unordered_map>
#include <span>
#include <utility>
#include <vector>
#include "entry.h"
#include "win_long.h"   // WinLong (B20.9: in its own header, so the runtime units without this PCH have it too)
#include "guestfn.h"
#undef A
#undef AP
#undef AF
#undef RET32
#undef RET64
#undef IMP
#undef REPLACE
#undef ST
#undef RET
#undef LD_
#undef SV_
#undef REGS_
#define BSP_X86 600      // port.py writes BSP_X86 for _M_IX86 in our sources: their 32-bit branch is the one we want, windows.h keeps its own
// an asm block port.py could not translate: compiles, stops the program when reached (list: out_asm_open.json)
#define X64_ASM_OPEN(w) (x32::gstop(x32::cur(), "asm without translation: " w))
// __declspec(naked) does not exist in x64: an ordinary function that stops when reached; port.py still sees the word and gives it no adapter row
#define naked noinline, deprecated("naked")
// the names of the game's addresses (src/game/exe/exe.tsv): vendor/bsp_src and own write ::game::exe::fn / var / vtable names (tools/build/name_generated.py)
#include "own/exe/addresses.h"
