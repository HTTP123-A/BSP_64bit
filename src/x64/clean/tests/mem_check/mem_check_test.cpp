// mem_check_test.cpp - test program of the checked-memory build (tools/checks/mem_check_check.py builds it twice: plain, and with the switches of
// player.py --checked + src/x64/watch/mem_check.cpp). One case per run (argument):
//   good          guest-like memory below 4 GB read and written through x32lift.h m32 / mf, a struct pointer, memcpy, strlen: no MEMCHECK line
//   null_m32      m32(0x10) = 1 in plantNullM32 (how the translated exe writes)                    -> "null write 4 bytes at 00000010", then the fault
//   null_field    a struct at address 0, field +8 read in plantNullField (how our C++ reads)         -> "null read 4 bytes at 00000008", then the fault
//   null_strcmp   strcmp(name, 0) in plantNullStrcmp (9F89F0 classFromName with an unknown name)   -> "null read 1 bytes at 00000000"
//   null_memcpy   memcpy to address 0x20 in plantNullMemcpy                                       -> "null write 16 bytes at 00000020"
//   wild_write    a write where nothing is mapped below 4 GB, in plantWildWrite                    -> "wild write"
//   freed_write   guest pages given out and taken back (as gpages / gpages_free), then written     -> "freed write"
//   bench N       a translated-style loop over 4 MB of guest memory, N rounds: prints the time (the checker compares plain and checked)
// Every plant must still fault after its line (exit C0000005): the check names the place, it never skips the access.
#define NOMINMAX
#include <windows.h>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <chrono>
#include "runtime/x32lift.h"
namespace x32 { __declspec(thread) u32 g_fs; }
#if defined(BSP_MEM_CHECK)
extern "C" void mem_check_reserved(std::uint32_t from, std::uint32_t bytes);
extern "C" void mem_check_given(std::uint32_t from, std::uint32_t bytes, int on);
#endif
using x32::u32; using x32::u64;
static const u32 kGuest = 0x20000000u, kBytes = 0x400000u;      // the test's guest memory (as the guest reservation lies at 10000000 .. E0000000)
struct Thing { u32 vtable, count, value; };
template <class T> static T* pointer(u32 a) { return reinterpret_cast<T*>(static_cast<uintptr_t>(a)); }
static volatile u32 g_zero = 0;                                   // keeps the compiler from seeing the null

__declspec(noinline) void plantNullM32() { x32::m32(g_zero + 0x10) = 1; }
__declspec(noinline) u32 plantNullField() { return pointer<Thing>(g_zero)->value; }
__declspec(noinline) int plantNullStrcmp(const char* name) { const char* table[2] = {"CARGO", reinterpret_cast<const char*>(static_cast<uintptr_t>(g_zero))}; int k = 0; for (const char* t : table) { if (std::strcmp(name, t) == 0) return k; ++k; } return -1; }
__declspec(noinline) void plantNullMemcpy(const void* from) { std::memcpy(pointer<void>(g_zero + 0x20), from, 16); }
__declspec(noinline) void plantWildWrite(u32 at) { x32::m32(at) = 7; }
__declspec(noinline) void plantFreedWrite(u32 at) { x32::m32(at + 0x40) = 9; }

__declspec(noinline) u32 translatedLoop(u32 rounds) {            // like lifted code: every load and store through m32 / mf
    u32 sum = 0;
    for (u32 r = 0; r < rounds; ++r)
        for (u32 a = kGuest; a < kGuest + kBytes; a += 16) {
            u32 v = x32::m32(a); x32::m32(a + 4) = v + r; sum += x32::m32(a + 8);
            x32::mf(a + 12) = x32::mf(a + 12) * 0.5f + 1.0f;
        }
    return sum;
}

static u32 freeBelow4G() {                                         // an address where nothing is mapped
    MEMORY_BASIC_INFORMATION m;
    for (u64 a = 0x30000000; a < 0xF0000000ull; a = reinterpret_cast<u64>(m.BaseAddress) + m.RegionSize)
        if (!VirtualQuery(reinterpret_cast<void*>(a), &m, sizeof m)) break; else if (m.State == MEM_FREE && m.RegionSize >= 0x20000) return static_cast<u32>(a + 0x10000);
    return 0;
}

int main(int argc, char** argv) {
    SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX);
    if (argc < 2) return 2;
    const char* what = argv[1];
    if (!VirtualAlloc(pointer<void>(kGuest), kBytes, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE)) { std::printf("no guest memory at %08X\n", kGuest); return 3; }
    if (!std::strcmp(what, "good")) {
        x32::m32(kGuest) = 5; x32::mf(kGuest + 4) = 2.5f; Thing* t = pointer<Thing>(kGuest + 0x100); t->count = 3; t->value = x32::m32(kGuest) + t->count;
        char text[32]; std::strcpy(pointer<char>(kGuest + 0x200), "BATTLESHIP"); std::memcpy(text, pointer<void>(kGuest + 0x200), 11);
        const int k = plantNullStrcmp("CARGO");
        std::printf("good %u %zu %d\n", t->value, std::strlen(text), k); return t->value == 8 && k == 0 ? 0 : 4;
    }
    if (!std::strcmp(what, "null_m32")) { plantNullM32(); return 0; }
    if (!std::strcmp(what, "null_field")) { std::printf("%u\n", plantNullField()); return 0; }
    if (!std::strcmp(what, "null_strcmp")) { std::printf("%d\n", plantNullStrcmp("BATTLESHIPS")); return 0; }
    if (!std::strcmp(what, "null_memcpy")) { char from[16] = {1}; plantNullMemcpy(from); return 0; }
    if (!std::strcmp(what, "wild_write")) { const u32 at = freeBelow4G(); if (!at) return 5; plantWildWrite(at); return 0; }
    if (!std::strcmp(what, "freed_write")) {
        const u32 at = 0x28000000u;
        if (!VirtualAlloc(pointer<void>(at), 0x20000, MEM_RESERVE, PAGE_NOACCESS)) return 6;
#if defined(BSP_MEM_CHECK)
        mem_check_reserved(at, 0x20000);
#endif
        VirtualAlloc(pointer<void>(at), 0x10000, MEM_COMMIT, PAGE_READWRITE);
#if defined(BSP_MEM_CHECK)
        mem_check_given(at, 0x10000, 1);
#endif
        x32::m32(at) = 1;                                            // given out: fine
        VirtualFree(pointer<void>(at), 0x10000, MEM_DECOMMIT);
#if defined(BSP_MEM_CHECK)
        mem_check_given(at, 0x10000, 0);
#endif
        plantFreedWrite(at); return 0;
    }
    if (!std::strcmp(what, "bench")) {
        const u32 rounds = argc > 2 ? static_cast<u32>(std::atoi(argv[2])) : 50;
        std::memset(pointer<void>(kGuest), 0, kBytes);
        const auto t0 = std::chrono::steady_clock::now(); const u32 s = translatedLoop(rounds);
        const double ms = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t0).count();
        std::printf("bench %u rounds %.1f ms sum %u\n", rounds, ms, s); return 0;
    }
    return 2;
}
