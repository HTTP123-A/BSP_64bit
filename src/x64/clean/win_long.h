// win_long.h - WinLong, the 4-byte word of the MSVC Interlocked intrinsics (usn06fix LP64, 23.12). Included by pre_x64.h (the own units) and
// clean.h (the runtime units, which do not use that PCH: B20.9 first MSVC build failed in draw_calls.cpp without it).
#pragma once
#include <cstdint>
// The same numbers on Windows and Linux (owner 23.12, lp64_check.py): `long` is 4 bytes on Windows and 8 on Linux. A 32-bit word that the
// Interlocked intrinsics work on is WinLong: long for MSVC (its intrinsics take long), int32_t elsewhere (compat_gcc.h takes int32_t).
#if defined(_MSC_VER)
using WinLong = long;   // lp64-ok: MSVC, 4 bytes
#else
using WinLong = int32_t;
#endif
static_assert(sizeof(WinLong) == 4, "WinLong is the 4-byte long of Windows");
