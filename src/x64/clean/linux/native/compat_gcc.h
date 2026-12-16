// compat_gcc.h - the MSVC words of src/x64/clean/own spelled for gcc/clang, for the native Linux build (and its probe native_probe.sh).
// First include of every own file there (-include). Linux-only: under linux/, never on the Windows include path, so the MSVC build is unchanged.
// Each line is one MSVC-ism still found in own/; native_probe.sh counts their uses so they can be removed from the sources one by one.
#pragma once
#if !defined(_MSC_VER)
#include <algorithm>
#include <cstdarg>
#include <cstddef>
#include <cstdio>
#include <cstdint>
#include <cstring>
#include <strings.h>
#include <x86intrin.h>
// calling conventions: x64 has one
#define __fastcall
#define __cdecl
#define __stdcall
#define __thiscall
#define __vectorcall
#define __forceinline inline __attribute__((always_inline))
// __declspec(a) / __declspec(a, b)
#define BSPC_C2(a, b) a##b
#define BSPC_D1(x) BSPC_C2(BSPC_DS_, x)
#define BSPC_D2(x, y) BSPC_D1(x) BSPC_D1(y)
#define BSPC_PICK(a, b, n, ...) n
#define __declspec(...) BSPC_PICK(__VA_ARGS__, BSPC_D2, BSPC_D1)(__VA_ARGS__)
#define BSPC_DS_deprecated(x)
#define BSPC_DS_safebuffers
#define BSPC_DS_dllexport __attribute__((visibility("default")))
#define BSPC_DS_dllimport
#define BSPC_DS_selectany __attribute__((weak))
#define BSPC_DS_naked __attribute__((noinline))
#define BSPC_DS_noinline __attribute__((noinline))
#define BSPC_DS_noreturn __attribute__((noreturn))
#if defined(BSP_ORACLE_RUNTIME)
#define BSPC_DS_thread                                                       // linked with the oracle's runtime (linux_sim.mk): its globals are not per thread
#else
#define BSPC_DS_thread thread_local
#endif
#define BSPC_DS_align(n) __attribute__((aligned(n)))
#define BSPC_DS_novtable
// intrinsics and CRT names
#define __debugbreak() __builtin_trap()
#define __ud2() __builtin_trap()
#define __fastfail(x) __builtin_trap()
#define __assume(x) ((void)0)
#define _ReturnAddress() __builtin_return_address(0)
#define _AddressOfReturnAddress() ((void*)((char*)__builtin_frame_address(0) + 8))
#define _stricmp strcasecmp
#define _strnicmp strncasecmp
#define _snprintf snprintf
#define _TRUNCATE (static_cast<size_t>(-1))
template <size_t N> inline int strncpy_s(char (&to)[N], const char* from, size_t most) {   // MSVC's checked copy, _TRUNCATE form: cut, always ends with 0
    const size_t n = std::min(strnlen(from, N - 1), most == _TRUNCATE ? N - 1 : std::min(most, N - 1)); std::memcpy(to, from, n); to[n] = 0; return 0; }
// secure CRT: the forms own/ uses
inline int vsnprintf_s(char* to, size_t size, size_t most, const char* form, va_list list) {   // _TRUNCATE (or a count): cut, end with 0, -1 when cut
    if (!to || !size) return -1;
    const size_t room = most == _TRUNCATE ? size : std::min(size, most + 1);
    const int n = std::vsnprintf(to, room, form, list);
    return n < 0 || static_cast<size_t>(n) >= room ? (to[room - 1] = 0, -1) : n;
}
template <class... A> inline int sscanf_s(const char* text, const char* form, A... out) { return std::sscanf(text, form, out...); }   // own/ reads numbers only (no %s %c %[ with sizes)
#define _SH_DENYNO 0x40
inline FILE* _fsopen(const char* name, const char* mode, int /*share: Linux has no share modes*/) {   // also takes the game's "a\\b" paths
    char path[4096]; size_t i = 0;
    for (; name[i] && i + 1 < sizeof path; ++i) path[i] = name[i] == '\\' ? '/' : name[i];
    path[i] = 0;
    return std::fopen(path, mode);
}
#define _countof(a) (sizeof(a) / sizeof((a)[0]))
static inline long _InterlockedIncrement(volatile long* p) { return __atomic_add_fetch(reinterpret_cast<volatile int32_t*>(p), 1, __ATOMIC_SEQ_CST); }
static inline long _InterlockedDecrement(volatile long* p) { return __atomic_sub_fetch(reinterpret_cast<volatile int32_t*>(p), 1, __ATOMIC_SEQ_CST); }
static inline long _InterlockedExchangeAdd(volatile long* p, long v) { return __atomic_fetch_add(reinterpret_cast<volatile int32_t*>(p), static_cast<int32_t>(v), __ATOMIC_SEQ_CST); }
static inline long _InterlockedExchange(volatile long* p, long v) { return __atomic_exchange_n(reinterpret_cast<volatile int32_t*>(p), static_cast<int32_t>(v), __ATOMIC_SEQ_CST); }
static inline long _InterlockedCompareExchange(volatile long* p, long v, long c) { int32_t e = static_cast<int32_t>(c); __atomic_compare_exchange_n(reinterpret_cast<volatile int32_t*>(p), &e, static_cast<int32_t>(v), false, __ATOMIC_SEQ_CST, __ATOMIC_SEQ_CST); return e; }
static inline unsigned char _BitScanReverse(unsigned long* i, unsigned long v) { if (!v) return 0; *i = 31 - __builtin_clz(static_cast<unsigned>(v)); return 1; }
static inline unsigned char _BitScanForward(unsigned long* i, unsigned long v) { if (!v) return 0; *i = __builtin_ctz(static_cast<unsigned>(v)); return 1; }
// no __try/__except here: libstdc++ uses those names itself (bits/exception_defines.h); own/ has no SEH (native_probe.sh checks)
#endif
