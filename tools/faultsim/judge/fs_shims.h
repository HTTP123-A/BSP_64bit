// fs_shims.h - faultsim 17.12: g++ stand-ins for MSVC CRT words used by clean/own files (forced include of the judge build, after std_first.h).
// Library headers that use libstdc++'s own __try/__catch must come before pre_gcc.h redefines __try (water_rounds.cpp: <iomanip>, <sstream>).
#pragma once
#include <bitset>
#include <iomanip>
#include <iostream>
#include <locale>
#include <sstream>
#include <cstdarg>
#include <cstddef>
#include <cstdio>
#include <strings.h>
#ifndef _strnicmp
#define _strnicmp strncasecmp
#endif
#ifndef _strnicmp_l
#define _strnicmp_l(a, b, n, l) strncasecmp(a, b, n)
#endif
#ifndef _TRUNCATE
#define _TRUNCATE ((size_t)-1)
#endif
// MSVC vsnprintf_s(buffer, size, count, format, args): writes at most min(count, size - 1) chars and a 0; -1 when cut (with _TRUNCATE)
inline int vsnprintf_s(char* b, size_t n, size_t count, const char* f, va_list a) {
    if (!b || !n) return -1;
    const size_t room = count == _TRUNCATE || count >= n ? n : count + 1;
    const int r = vsnprintf(b, room, f, a);
    if (r < 0) { b[0] = 0; return -1; }
    if ((size_t)r >= room) { b[room - 1] = 0; return -1; }
    return r;
}
#ifndef _fsopen
inline FILE* _fsopen(const char* name, const char* mode, int) { return std::fopen(name, mode); }   // the share flag means nothing on Linux
#endif
inline FILE* _wfopen(const wchar_t* name, const wchar_t* mode) {   // ASCII paths only (planes/airgroup.cpp)
    char n[1024], m[16]; size_t i = 0; for (; name[i] && i < 1023; ++i) n[i] = (char)name[i]; n[i] = 0; for (i = 0; mode[i] && i < 15; ++i) m[i] = (char)mode[i]; m[i] = 0;
    return std::fopen(n, m);
}
#ifndef _SH_DENYNO
#define _SH_DENYNO 0x40
#endif
// 25.12: since the LP64 change of 23.12 (win_long.h: WinLong = int32_t) the own units call the Interlocked intrinsics with an int*, while the
// stand-ins of rt_gcc (pre_gcc.h, intrin.h) take long*: 613 of 3216 sources did not compile for the judge, so none of their rows was judged.
inline int _InterlockedIncrement(volatile int* p) { return __sync_add_and_fetch(p, 1); }
inline int _InterlockedDecrement(volatile int* p) { return __sync_sub_and_fetch(p, 1); }
inline int _InterlockedExchangeAdd(volatile int* p, int v) { return __sync_fetch_and_add(p, v); }
inline int _InterlockedExchange(volatile int* p, int v) { return __sync_lock_test_and_set(p, v); }
inline int _InterlockedCompareExchange(volatile int* p, int v, int c) { return __sync_val_compare_and_swap(p, c, v); }
// strncpy_s: copies at most count chars (all with _TRUNCATE) and always ends with 0; 80 (STRUNCATE) when cut, 22 (EINVAL) on a bad buffer
inline int strncpy_s(char* d, size_t n, const char* s, size_t count) {
    if (!d || !n) return 22; if (!s) { d[0] = 0; return 22; }
    size_t k = 0; const size_t lim = count == _TRUNCATE ? n - 1 : count;
    while (k < lim && k + 1 < n && s[k]) { d[k] = s[k]; ++k; }
    d[k] = 0; return (count == _TRUNCATE && s[k] && k + 1 >= n) ? 80 : 0;
}
template <size_t N> inline int strncpy_s(char (&d)[N], const char* s, size_t count) { return strncpy_s(d, N, s, count); }
// sscanf_s: the size word after a %s / %c / %[ pointer is simply not read by vsscanf; right only when such a field is the LAST one
// (every use in clean/own on 17.12: " %d" and " [%63[^]]]"). crt2008::sscanf_s (own CRT) is in its namespace and does not clash.
inline int sscanf_s(const char* in, const char* f, ...) { va_list a; va_start(a, f); const int r = vsscanf(in, f, a); va_end(a); return r; }
