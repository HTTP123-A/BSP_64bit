// bsp_argchk.h (L 13/12): run-time check of the argument count of every call our hand ports make into the game.
// The call helpers push n dwords, call, then restore ESP, so a wrong count never crashed at once: the callee read (or
// wrote) a neighbouring stack slot instead (user crashes 13/12 01:44 and 02:31). Here the helper also reports `left` =
// bytes still on the stack after the call. Right: 0 (callee cleaned all) or 4*n (cdecl: the caller cleans).
//   left < 0            the callee popped MORE than we passed: an argument is missing
//   0 < left < 4*n      it popped fewer: an argument too many
//   left == 4*n, ECX!=0 thiscall target that pops nothing: the arguments belong to another call (or a cdecl target
//                       called with a leftover ECX) -> listed as "pops 0", to be checked against the exe
// Header only and self-contained (the modules' own test builds compile it too). Nothing here calls the game, allocates,
// locks or logs: src/ultra/features/argchk.cpp prints the table. Normal path: one compare.
#pragma once
#if defined(_M_IX86) && defined(_MSC_VER)
#include <cstdint>
#include <intrin.h>
extern "C" const unsigned char __ImageBase[];   // same symbol as the linker's IMAGE_DOS_HEADER
namespace bspargchk {
struct Entry { volatile long state; uint32_t target, ecx, n, ret, bt[8]; int32_t left; volatile long count; long printed; };
enum : uint32_t { kEntries = 512 };
struct Table { Entry e[kEntries]; volatile long lost; };
inline Table g_table{};
__declspec(noinline) inline void __cdecl Note(uint32_t target, uint32_t ecx, uint32_t n, int32_t left, uint32_t ret = 0) {
    if (left == (int32_t)(4 * n) && ecx == 0) return;   // plain cdecl
    if (!ret) ret = (uint32_t)(uintptr_t)_ReturnAddress();
    // slot scan: first dwords above us that point into this DLL's code (may include stale ones; read with the pdb)
    uint32_t h = (target ^ (ret >> 2) ^ (uint32_t)left * 0x9E3779B1u) * 0x9E3779B1u;
    for (uint32_t k = 0; k < 16; ++k) {
        Entry& e = g_table.e[(h + k) % kEntries];
        if (e.state == 2) {
            if (e.target == target && e.ret == ret && e.left == left) { ++e.count; return; }   // plain add: a lost count doesn't matter, a lock prefix on a hot cdecl call does
            continue;
        }
        if (e.state == 0 && _InterlockedCompareExchange(&e.state, 1, 0) == 0) {
            e.target = target; e.ecx = ecx; e.n = n; e.ret = ret; e.left = left; e.count = 1;
            const uint32_t base = (uint32_t)(uintptr_t)__ImageBase;
            const uint32_t nt = base + *(const uint32_t*)(__ImageBase + 0x3C);
            const uint32_t code = *(const uint32_t*)(uintptr_t)(nt + 0x1C);   // OptionalHeader.SizeOfCode
            const uint32_t* sp = (const uint32_t*)_AddressOfReturnAddress() + 1;
            uint32_t top = __readfsdword(4);                                  // TEB StackBase: never read past it
            if ((uint32_t)(uintptr_t)sp < __readfsdword(8) || (uint32_t)(uintptr_t)sp >= top) top = 0;   // not on the thread's own stack: no scan
            for (int i = 0, f = 0; i < 400 && f < 8 && (uint32_t)(uintptr_t)(sp + i) + 4 <= top; ++i)
                if (sp[i] - base - 0x1000u < code) e.bt[f++] = sp[i] - base;
            _InterlockedExchange(&e.state, 2);
            return;
        }
    }
    _InterlockedIncrement(&g_table.lost);
}
}   // namespace bspargchk
// for naked helpers: `ret` = return address of the helper itself (its caller = the port)
extern "C" inline void __cdecl bsp_argchk_naked(uint32_t target, uint32_t ecx, uint32_t n, int32_t left, uint32_t ret) { ::bspargchk::Note(target, ecx, n, left, ret); }
#define BSP_ARGCHK(target, ecx, n, left) do { if (left) ::bspargchk::Note((target), (ecx), (uint32_t)(n), (left)); } while (0)
#endif
