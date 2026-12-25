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
// calling conventions: x64 has one (BSP_KEEP_CC: kept as words for linux/wraps_gen.py, which finds the entries of a wrap by them in g++ -E)
#ifndef BSP_KEEP_CC
#define __fastcall
#define __cdecl
#define __stdcall
#define __thiscall
#endif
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
#define BSPC_DS_allocate(s) __attribute__((section(s ",\"ax\",@progbits#"), used))   // the x87 code bytes of entry_x64/common/*_kernel.h (".x87t", read + execute): an executable section here too ("#" ends the assembler line)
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
// sprintf_s (both forms; B20.5 own/weapons/parts/weapon_groups.cpp uses it without windows.h). inc/windows.h has the same two under BSP_COMPAT_SPRINTF_S
#define BSP_COMPAT_SPRINTF_S 1
inline int sprintf_s(char* d, size_t n, const char* f, ...) { va_list a; va_start(a, f); const int r = std::vsnprintf(d, n, f, a); va_end(a); return r; }
template <size_t N> inline int sprintf_s(char (&d)[N], const char* f, ...) { va_list a; va_start(a, f); const int r = std::vsnprintf(d, N, f, a); va_end(a); return r; }
template <class... A> inline int sscanf_s(const char* text, const char* form, A... out) { return std::sscanf(text, form, out...); }   // own/ reads numbers only (no %s %c %[ with sizes)
#define _SH_DENYNO 0x40
inline FILE* _fsopen(const char* name, const char* mode, int /*share: Linux has no share modes*/) {   // also takes the game's "a\\b" paths
    char path[4096]; size_t i = 0;
    for (; name[i] && i + 1 < sizeof path; ++i) path[i] = name[i] == '\\' ? '/' : name[i];
    path[i] = 0;
    return std::fopen(path, mode);
}
// _wfopen (train 2, 24.12: own/planes/airgroup.cpp opens x32::path_map's wide path; the Linux rows link lost airgroupKey / airgroupPanel).
// The Linux runtime's wide paths are host paths, UTF-8 as wide (runtime/paths.cpp): back to UTF-8 here, '\\' as '/' like _fsopen.
// (renderer/linux/win_shim.h has its own _wfopen: the two headers never meet, as their _fsopen already shows)
inline void bsp_hostPath(const wchar_t* w, char* out, size_t room) {
    size_t i = 0;
    for (; w && *w; ++w) {
        const uint32_t c = static_cast<uint32_t>(*w) == L'\\' ? '/' : static_cast<uint32_t>(*w);
        const size_t n = c < 0x80 ? 1 : c < 0x800 ? 2 : c < 0x10000 ? 3 : 4;
        if (i + n + 1 > room) break;
        if (n == 1) out[i++] = static_cast<char>(c);
        else {
            out[i++] = static_cast<char>((n == 2 ? 0xC0 : n == 3 ? 0xE0 : 0xF0) | (c >> (6 * (n - 1))));
            for (size_t k = n - 1; k-- > 0;) out[i++] = static_cast<char>(0x80 | ((c >> (6 * k)) & 0x3F));
        }
    }
    out[i] = 0;
}
inline FILE* _wfopen(const wchar_t* name, const wchar_t* mode) {
    char path[4096], how[16]; bsp_hostPath(name, path, sizeof path); bsp_hostPath(mode, how, sizeof how);
    return std::fopen(path, how);
}
// a finished new file takes the place of the old one at once (MoveFileExW with MOVEFILE_REPLACE_EXISTING on Windows); false: the old one stays, the new one is removed
inline bool bsp_replaceFile(const wchar_t* from, const wchar_t* to) {
    char a[4096], b[4096]; bsp_hostPath(from, a, sizeof a); bsp_hostPath(to, b, sizeof b);
    return std::rename(a, b) == 0 || (std::remove(a), false);
}
inline void bsp_removeFile(const wchar_t* name) { char a[4096]; bsp_hostPath(name, a, sizeof a); std::remove(a); }
#define _countof(a) (sizeof(a) / sizeof((a)[0]))
#define BSP_INT32_INTERLOCKED 1   // k32_posix.h: these are here
// MSVC intrinsics with the widths of Windows: its long / unsigned long are 4 bytes (LONG, DWORD), so int32_t / uint32_t here (WinLong of
// pre_x64.h). A bare long (8 bytes on Linux) does not fit any more: the compiler stops instead of touching 8 bytes of a 4-byte game word.
static inline int32_t _InterlockedIncrement(volatile int32_t* p) { return __atomic_add_fetch(p, 1, __ATOMIC_SEQ_CST); }
static inline int32_t _InterlockedDecrement(volatile int32_t* p) { return __atomic_sub_fetch(p, 1, __ATOMIC_SEQ_CST); }
static inline int32_t _InterlockedExchangeAdd(volatile int32_t* p, int32_t v) { return __atomic_fetch_add(p, v, __ATOMIC_SEQ_CST); }
static inline int32_t _InterlockedExchange(volatile int32_t* p, int32_t v) { return __atomic_exchange_n(p, v, __ATOMIC_SEQ_CST); }
static inline int32_t _InterlockedCompareExchange(volatile int32_t* p, int32_t v, int32_t c) { __atomic_compare_exchange_n(p, &c, v, false, __ATOMIC_SEQ_CST, __ATOMIC_SEQ_CST); return c; }
// The same on 4 bytes for a long*: the oracle runtime's rt/x32lift.h (not in this tree) and the 32-bit DLL sources (src/game, their host
// counters) pass long*. Only the low 4 bytes are touched, as Windows does: the numbers stay those of Windows.
static inline int32_t _InterlockedIncrement(volatile long* p) { return __atomic_add_fetch(reinterpret_cast<volatile int32_t*>(p), 1, __ATOMIC_SEQ_CST); }   // lp64-ok: 4 bytes of a long*
static inline int32_t _InterlockedDecrement(volatile long* p) { return __atomic_sub_fetch(reinterpret_cast<volatile int32_t*>(p), 1, __ATOMIC_SEQ_CST); }   // lp64-ok: 4 bytes of a long*
static inline int32_t _InterlockedExchangeAdd(volatile long* p, int32_t v) { return __atomic_fetch_add(reinterpret_cast<volatile int32_t*>(p), v, __ATOMIC_SEQ_CST); }   // lp64-ok: 4 bytes of a long*
static inline int32_t _InterlockedExchange(volatile long* p, int32_t v) { return __atomic_exchange_n(reinterpret_cast<volatile int32_t*>(p), v, __ATOMIC_SEQ_CST); }   // lp64-ok: 4 bytes of a long*
static inline int32_t _InterlockedCompareExchange(volatile long* p, int32_t v, int32_t c) { __atomic_compare_exchange_n(reinterpret_cast<volatile int32_t*>(p), &c, v, false, __ATOMIC_SEQ_CST, __ATOMIC_SEQ_CST); return c; }   // lp64-ok: 4 bytes of a long*
static inline unsigned char _BitScanReverse(uint32_t* i, uint32_t v) { if (!v) return 0; *i = 31 - __builtin_clz(v); return 1; }
static inline unsigned char _BitScanForward(uint32_t* i, uint32_t v) { if (!v) return 0; *i = __builtin_ctz(v); return 1; }
// SEH of the DLL's feature modules as C++ try / catch(...): a fault inside is the oracle's (signal: the stay ends with a fault), not a handler's.
// __try is libstdc++'s own word (bits/exception_defines.h defines it as try too: the same definition); own/ has no SEH (native_probe.sh checks)
#define __try try
#define __except(x) catch (...)
#define GetExceptionCode() 0u
#define GetExceptionInformation() nullptr
#define EXCEPTION_EXECUTE_HANDLER 1
#define EXCEPTION_CONTINUE_SEARCH 0
#define _ReadWriteBarrier() __asm__ __volatile__("" ::: "memory")
#define _strtoui64 strtoull
// the TEB of x64 Windows: only the thread id (gs:[48h], ClientId.UniqueThread) is read (guns/fast/gun_chain.h)
#include <unistd.h>
#include <sys/syscall.h>
static inline uint32_t __readgsdword(uint32_t at) { return at == 0x48 ? static_cast<uint32_t>(syscall(SYS_gettid)) : 0; }
// string ops of MSVC (rep movsb / rep stosd): forward, byte / dword at a time as the instructions; __stosd writes 32-bit words (DWORD of Windows)
static inline void __movsb(unsigned char* d, const unsigned char* s, size_t n) { while (n--) *d++ = *s++; }
static inline void __stosb(unsigned char* d, unsigned char v, size_t n) { while (n--) *d++ = v; }
static inline void __stosd(void* d, uint32_t v, size_t n) { uint32_t* p = static_cast<uint32_t*>(d); while (n--) *p++ = static_cast<uint32_t>(v); }
static inline void __movsd(void* d, const void* s, size_t n) { uint32_t* p = static_cast<uint32_t*>(d); const uint32_t* q = static_cast<const uint32_t*>(s); while (n--) *p++ = *q++; }
#define _strtoi64 strtoll
#endif
