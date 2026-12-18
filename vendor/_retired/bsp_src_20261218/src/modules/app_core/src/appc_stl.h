// appc_stl.h - app_core: MSVC STL uninitialized_copy / uninitialized_fill_n instantiations used by the game.
// port_app_core_1211 (claude3, 11/12/2026). CHUA THU trong game. Translated from bsp_vanilla.exe (capstone, asm\*.asm).
// Calling convention of the exe instantiations: ECX / EDX + 4 stack dwords (only [esp+4] used, `ret 10h`), except
// 00457F00 (stdcall, 3 args). Element copies are done field by field in exe order (read, write, read, write...) so
// overlapping ranges behave the same; a null destination element is skipped but still advanced (placement new).
// FLD/FSTP copies (00801340, 00486BE0, 00457F00) quiet signalling NaNs (x87copy).
#pragma once
#include "appc_env.h"

namespace appc {

// 00555000 (1 dword) / 00715AF0 (2 dwords): ecx = first, edx = last, [esp+4] = dest -> eax = dest end
template <int ND, class E>
u32 uninit_copy_dw(E& e, u32 first, u32 last, u32 dest) {
    while (first != last) {
        if (dest)
            for (int k = 0; k < ND; ++k) e.w32(dest + 4u * (u32)k, e.r32(first + 4u * (u32)k));
        first += 4u * ND;
        dest += 4u * ND;
    }
    return dest;
}

// 00542200 pair<int, bool> (stride 8: dword + byte)
template <class E>
u32 uninit_copy_intbool_542200(E& e, u32 first, u32 last, u32 dest) {
    while (first != last) {
        if (dest) {
            e.w32(dest, e.r32(first));
            e.w8(dest + 4, e.r8(first + 4));
        }
        first += 8;
        dest += 8;
    }
    return dest;
}

// fill_n, ecx = dest, edx = n (unsigned), [esp+4] = value*. Kind: 0 = dwords, 1 = dword + word (stride 6),
// 2 = x87 float copies. eax: value* when n > 0 (the exe leaves the caller's EAX when n == 0: void function).
template <int KIND, int NF, int STRIDE, class E>
u32 uninit_fill_n(E& e, u32 dest, u32 n, u32 val) {
    if (n == 0) return 0;
    do {
        if (dest) {
            if (KIND == 1) {
                e.w32(dest, e.r32(val));
                e.w16(dest + 4, e.r16(val + 4));
            } else {
                for (int k = 0; k < NF; ++k) {
                    const u32 v = e.r32(val + 4u * (u32)k);
                    e.w32(dest + 4u * (u32)k, KIND == 2 ? x87copy(v) : v);
                }
            }
        }
        --n;
        dest += STRIDE;
    } while (n);
    return val;
}

// 00446AE0 fill_n of 32-byte PODs (rep movsd): eax = dest + n*32
template <class E>
u32 uninit_fill_pod32_446ae0(E& e, u32 dest, u32 n, u32 val) {
    u32 a = dest;
    while (n) {
        if (a)
            for (u32 k = 0; k < 32; k += 4) e.w32(a + k, e.r32(val + k));
        --n;
        a += 0x20;
    }
    return a;
}

// 00457F00 fill of floats (stdcall dest, n, value*), no null check -> eax = dest + n*4
template <class E>
u32 uninit_fill_float_457f00(E& e, u32 dest, u32 n, u32 val) {
    u32 c = dest;
    for (u32 k = n; k; --k) {
        e.w32(c, x87copy(e.r32(val)));
        c += 4;
    }
    return dest + n * 4u;
}

}  // namespace appc
