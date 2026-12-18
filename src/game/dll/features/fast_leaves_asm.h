// fast_leaves_asm.h - [fast_leaves]: tiny exe functions that are called thousands of times per frame, as naked leaves the exe address
// jumps to directly (claude3 modern_algos_1312 p5, 13/12/2026). CHUA THU trong game.
// Today such a call goes E9 -> (keep-registers thunk) -> naked stub (7 pushes, 16 movups) -> run_lift / PcScope / counters -> C++ body -> back: 15-60 ns
// for 1-5 ns of work. These leaves do only the work. Rules kept:
//   - every register the exe function leaves alone is left alone (incl. xmm0-7; used ones are put back unless the exe itself changes them);
//   - EAX as the exe returns it; no x87 stack use; control words untouched;
//   - float math: the exe's operation order in single precision = identical to x87 at 24 bit (main thread), last bits may differ on a 53-bit worker;
//   - rare paths (cache miss, first call of a singleton, lock flag on) continue inside the exe's own code behind our 5-byte jump, with the registers
//     and the stack exactly as its first instructions leave them (installer checks the CRC of that code).
// No dependency on the DLL: tests include this file alone.
#pragma once
#include <cstdint>
#include <cstddef>

enum FlId : int {
    FL_WORLD_SPHERE, FL_SPHERE_XFORM, FL_VIEW_MATRIX, FL_MAT_MUL, FL_MAT_COPY, FL_ACCUM_ABS, FL_LIGHT_IS_TYPE, FL_RTGUN, FL_CRUISER,
    FL_STREAM_FREQ, FL_BIND_PS, FL_BIND_VS, FL_GET_ELEMENT, FL_AFFINE_INVERSE, FL_EFFECT_JOB, FL_EFFECT_OPTIONS, FL_NORMALIZE_FLOOR,
    FL_GROUP_SPHERE, FL_INTERP_DESC, FL_COUNT
};
extern "C" {
volatile long fl_calls[FL_COUNT];
// continue addresses inside the exe (data, so that `jmp [mem]` is a plain indirect jump)
uint32_t fl_x_b6db70 = 0x00B6DB70;        // Node_RefreshWorld (hooked address: whoever owns it)
uint32_t fl_x_b6fcbd = 0x00B6FCBD, fl_x_b8f118 = 0x00B8F118, fl_x_b24a46 = 0x00B24A46, fl_x_b21c26 = 0x00B21C26, fl_x_b21d16 = 0x00B21D16;
uint32_t fl_x_8667f6 = 0x008667F6, fl_x_51f6b6 = 0x0051F6B6, fl_x_875676 = 0x00875676, fl_x_b63d56 = 0x00B63D56;
uint32_t fl_x_sphere = 0x007C1180;        // sphere transform used by the world sphere leaves: the leaf itself when it is switched on
alignas(16) extern const uint32_t fl_k_xyz[4] = {0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0u};
alignas(16) extern const uint32_t fl_k_sign[4] = {0x80000000u, 0x80000000u, 0x80000000u, 0x80000000u};
}
#define FL_NAKED extern "C" __declspec(naked) void __cdecl
#define FL_COUNT_CALL(id) __asm { inc dword ptr [fl_calls + id * 4] }

// 7C1180 thiscall(sphere {xyz, r}, out, M) ret 8 -> eax = out: centre * M, r * sqrt(longest row squared)
FL_NAKED fl_7c1180() {
    FL_COUNT_CALL(FL_SPHERE_XFORM)
    __asm {
        mov eax, dword ptr [esp + 8]          // M
        sub esp, 64
        movups xmmword ptr [esp], xmm0
        movups xmmword ptr [esp + 16], xmm1
        movups xmmword ptr [esp + 32], xmm2
        movups xmmword ptr [esp + 48], xmm3
        movss xmm0, dword ptr [eax + 4]       // row 0: (y*y + x*x) + z*z
        movss xmm3, dword ptr [eax]
        mulss xmm0, xmm0
        mulss xmm3, xmm3
        addss xmm0, xmm3
        movss xmm3, dword ptr [eax + 8]
        mulss xmm3, xmm3
        addss xmm0, xmm3
        movss xmm1, dword ptr [eax + 14h]
        movss xmm3, dword ptr [eax + 10h]
        mulss xmm1, xmm1
        mulss xmm3, xmm3
        addss xmm1, xmm3
        movss xmm3, dword ptr [eax + 18h]
        mulss xmm3, xmm3
        addss xmm1, xmm3
        movss xmm2, dword ptr [eax + 24h]
        movss xmm3, dword ptr [eax + 20h]
        mulss xmm2, xmm2
        mulss xmm3, xmm3
        addss xmm2, xmm3
        movss xmm3, dword ptr [eax + 28h]
        mulss xmm3, xmm3
        addss xmm2, xmm3
        comiss xmm0, xmm1                     // the exe's order of tests (a NaN row counts as smaller)
        jb second
        comiss xmm0, xmm2
        jb third
        movaps xmm2, xmm0
        jmp third
    second:
        comiss xmm1, xmm2
        jb third
        movaps xmm2, xmm1
    third:
        sqrtss xmm2, xmm2
        mulss xmm2, dword ptr [ecx + 0Ch]
        movss xmm0, dword ptr [ecx]
        movss xmm1, dword ptr [ecx + 4]
        shufps xmm0, xmm0, 0
        shufps xmm1, xmm1, 0
        movups xmm3, xmmword ptr [eax]
        mulps xmm0, xmm3
        movups xmm3, xmmword ptr [eax + 10h]
        mulps xmm1, xmm3
        addps xmm0, xmm1
        movss xmm1, dword ptr [ecx + 8]
        shufps xmm1, xmm1, 0
        movups xmm3, xmmword ptr [eax + 20h]
        mulps xmm1, xmm3
        addps xmm0, xmm1
        movups xmm3, xmmword ptr [eax + 30h]
        addps xmm0, xmm3
        mov eax, dword ptr [esp + 68]         // out
        movlps qword ptr [eax], xmm0
        movhlps xmm0, xmm0
        unpcklps xmm0, xmm2                   // z, r
        movlps qword ptr [eax + 8], xmm0
        movups xmm0, xmmword ptr [esp]
        movups xmm1, xmmword ptr [esp + 16]
        movups xmm2, xmmword ptr [esp + 32]
        movups xmm3, xmmword ptr [esp + 48]
        add esp, 64
        ret 8
    }
}

// cache miss of the world sphere: refresh the world matrix if needed, transform the local sphere (+8) into +13C, mark it valid
FL_NAKED fl_sphere_refresh() {
    __asm {
        push ecx
        test byte ptr [ecx + 5Ch], 2
        jnz world
        sub esp, 128                          // like the old bridge: the callee is C++ and may use any xmm
        movups xmmword ptr [esp], xmm0
        movups xmmword ptr [esp + 16], xmm1
        movups xmmword ptr [esp + 32], xmm2
        movups xmmword ptr [esp + 48], xmm3
        movups xmmword ptr [esp + 64], xmm4
        movups xmmword ptr [esp + 80], xmm5
        movups xmmword ptr [esp + 96], xmm6
        movups xmmword ptr [esp + 112], xmm7
        call dword ptr [fl_x_b6db70]
        movups xmm0, xmmword ptr [esp]
        movups xmm1, xmmword ptr [esp + 16]
        movups xmm2, xmmword ptr [esp + 32]
        movups xmm3, xmmword ptr [esp + 48]
        movups xmm4, xmmword ptr [esp + 64]
        movups xmm5, xmmword ptr [esp + 80]
        movups xmm6, xmmword ptr [esp + 96]
        movups xmm7, xmmword ptr [esp + 112]
        add esp, 128
        mov ecx, dword ptr [esp]
    world:
        lea eax, [ecx + 0F0h]
        push eax
        lea eax, [ecx + 13Ch]
        push eax
        add ecx, 8
        call dword ptr [fl_x_sphere]
        pop ecx
        or dword ptr [ecx + 138h], 30h
        lea eax, [ecx + 13Ch]
        ret
    }
}
// B6E8C0 thiscall(node) -> eax = &node->worldSphere (+13C), valid while flags +138 & 30
FL_NAKED fl_b6e8c0() {
    FL_COUNT_CALL(FL_WORLD_SPHERE)
    __asm {
        test byte ptr [ecx + 138h], 30h
        jz miss
        lea eax, [ecx + 13Ch]
        ret
    miss:
        jmp fl_sphere_refresh
    }
}
// B8F100: the same for a group; a group with its own bounds (+175) rebuilds them in the exe (B8EBE0)
FL_NAKED fl_b8f100() {
    FL_COUNT_CALL(FL_GROUP_SPHERE)
    __asm {
        test byte ptr [ecx + 138h], 30h
        jz miss
        lea eax, [ecx + 13Ch]
        ret
    miss:
        cmp byte ptr [ecx + 175h], 0
        jne own
        jmp fl_sphere_refresh
    own:
        sub esp, 10h
        push esi
        mov esi, ecx
        jmp dword ptr [fl_x_b8f118]
    }
}
// B6FCB0 thiscall(camera) -> eax = &view matrix (+60), valid while +5C & 8
FL_NAKED fl_b6fcb0() {
    FL_COUNT_CALL(FL_VIEW_MATRIX)
    __asm {
        mov eax, dword ptr [ecx + 5Ch]
        test al, 8
        jz miss
        lea eax, [ecx + 60h]
        ret
    miss:
        sub esp, 40h
        push esi
        mov esi, ecx
        jmp dword ptr [fl_x_b6fcbd]           // test al, 2 ...
    }
}
// 413920 thiscall(left, dst, right) ret 8 -> eax = dst, edx = right (ecx stays): dst = left * right; dst may be left or right
FL_NAKED fl_413920() {
    FL_COUNT_CALL(FL_MAT_MUL)
#define FL_MUL_ROW(off) \
    __asm { movss xmm4, dword ptr [ecx + off] } \
    __asm { movss xmm5, dword ptr [ecx + off + 4] } \
    __asm { shufps xmm4, xmm4, 0 } \
    __asm { shufps xmm5, xmm5, 0 } \
    __asm { mulps xmm4, xmm0 } \
    __asm { mulps xmm5, xmm1 } \
    __asm { addps xmm4, xmm5 } \
    __asm { movss xmm5, dword ptr [ecx + off + 8] } \
    __asm { shufps xmm5, xmm5, 0 } \
    __asm { mulps xmm5, xmm2 } \
    __asm { addps xmm4, xmm5 } \
    __asm { movss xmm5, dword ptr [ecx + off + 12] } \
    __asm { shufps xmm5, xmm5, 0 } \
    __asm { mulps xmm5, xmm3 } \
    __asm { addps xmm4, xmm5 } \
    __asm { movups xmmword ptr [eax + off], xmm4 }
    __asm {
        mov eax, dword ptr [esp + 4]
        mov edx, dword ptr [esp + 8]
        sub esp, 96
        movups xmmword ptr [esp], xmm0
        movups xmmword ptr [esp + 16], xmm1
        movups xmmword ptr [esp + 32], xmm2
        movups xmmword ptr [esp + 48], xmm3
        movups xmmword ptr [esp + 64], xmm4
        movups xmmword ptr [esp + 80], xmm5
        movups xmm0, xmmword ptr [edx]
        movups xmm1, xmmword ptr [edx + 16]
        movups xmm2, xmmword ptr [edx + 32]
        movups xmm3, xmmword ptr [edx + 48]
    }
    FL_MUL_ROW(0)
    FL_MUL_ROW(16)
    FL_MUL_ROW(32)
    FL_MUL_ROW(48)
    __asm {
        movups xmm0, xmmword ptr [esp]
        movups xmm1, xmmword ptr [esp + 16]
        movups xmm2, xmmword ptr [esp + 32]
        movups xmm3, xmmword ptr [esp + 48]
        movups xmm4, xmmword ptr [esp + 64]
        movups xmm5, xmmword ptr [esp + 80]
        add esp, 96
        ret 8
    }
#undef FL_MUL_ROW
}
// 4134F0 thiscall(dst, src) ret 4 -> eax = dst, ecx = src (as the exe)
FL_NAKED fl_4134f0() {
    FL_COUNT_CALL(FL_MAT_COPY)
    __asm {
        mov eax, ecx
        mov ecx, dword ptr [esp + 4]
        sub esp, 16
        movups xmmword ptr [esp], xmm0
        movups xmm0, xmmword ptr [ecx]
        movups xmmword ptr [eax], xmm0
        movups xmm0, xmmword ptr [ecx + 16]
        movups xmmword ptr [eax + 16], xmm0
        movups xmm0, xmmword ptr [ecx + 32]
        movups xmmword ptr [eax + 32], xmm0
        movups xmm0, xmmword ptr [ecx + 48]
        movups xmmword ptr [eax + 48], xmm0
        movups xmm0, xmmword ptr [esp]
        add esp, 16
        ret 4
    }
}
// 722C20 thiscall(acc, x, y, z, w) ret 10h: acc += |v| * w (the exe changes eax, edx, xmm0)
FL_NAKED fl_722c20() {
    FL_COUNT_CALL(FL_ACCUM_ABS)
    __asm {
        mov eax, dword ptr [esp + 4]
        and eax, 7FFFFFFFh
        movd xmm0, eax
        mulss xmm0, dword ptr [esp + 10h]
        addss xmm0, dword ptr [ecx]
        movss dword ptr [ecx], xmm0
        mov edx, dword ptr [esp + 8]
        and edx, 7FFFFFFFh
        movd xmm0, edx
        mulss xmm0, dword ptr [esp + 10h]
        addss xmm0, dword ptr [ecx + 4]
        movss dword ptr [ecx + 4], xmm0
        mov eax, dword ptr [esp + 0Ch]
#ifndef FL_PLANT                              // planted fault of the test: the sign of z is kept
        and eax, 7FFFFFFFh
#endif
        movd xmm0, eax
        mulss xmm0, dword ptr [esp + 10h]
        addss xmm0, dword ptr [ecx + 8]
        movss dword ptr [ecx + 8], xmm0
        ret 10h
    }
}
// B7C6D0 thiscall(type) ret 4 -> al = type is one of the four ids at 109019C (written by static constructors)
FL_NAKED fl_b7c6d0() {
    FL_COUNT_CALL(FL_LIGHT_IS_TYPE)
    __asm {
        mov eax, dword ptr [esp + 4]
        cmp eax, dword ptr ds:[0109019Ch]
        je yes
        cmp eax, dword ptr ds:[010901A0h]
        je yes
        cmp eax, dword ptr ds:[010901A4h]
        je yes
        cmp eax, dword ptr ds:[010901A8h]
        je yes
        mov eax, 1090100h                     // the exe's eax: table pointer with al = result
        ret 4
    yes:
        mov eax, 1090101h
        ret 4
    }
}
// IsKindOf(type): type is in the class chain or equals this->type (+C4). ecx, edx stay. Chain as a bit mask: types 0..3F.
#define FL_KIND(name, id, lo, hi) \
    FL_NAKED name() { \
        FL_COUNT_CALL(id) \
        __asm { push edx } \
        __asm { mov eax, dword ptr [esp + 8] } \
        __asm { mov edx, lo } \
        __asm { cmp eax, 32 } \
        __asm { jb bits } \
        __asm { cmp eax, 64 } \
        __asm { jae other } \
        __asm { mov edx, hi } \
        __asm bits: \
        __asm { bt edx, eax } \
        __asm { jc yes } \
        __asm other: \
        __asm { cmp eax, dword ptr [ecx + 0C4h] } \
        __asm { je yes } \
        __asm { xor eax, eax } \
        __asm { pop edx } \
        __asm { ret 4 } \
        __asm yes: \
        __asm { mov eax, 1 } \
        __asm { pop edx } \
        __asm { ret 4 } \
    }
FL_KIND(fl_730ed0, FL_RTGUN, 40000017h, 0Dh)        // 0 1 2 4 1E 20 22 23
FL_KIND(fl_6fb3d0, FL_CRUISER, 477h, 0h)            // 0 1 2 4 5 6 A
#undef FL_KIND
// B732C0 thiscall(i) ret 4 -> eax = this->elements (+54)[i]; ecx = i as the exe
FL_NAKED fl_b732c0() {
    FL_COUNT_CALL(FL_GET_ELEMENT)
    __asm {
        mov eax, dword ptr [ecx + 54h]
        mov ecx, dword ptr [esp + 4]
        mov eax, dword ptr [eax + ecx * 4]
        ret 4
    }
}
// B24A40 thiscall(renderer, stream, freq) ret 8: SetStreamSourceFreq only when it changed. Unchanged and no thread lock (108D6DC) -> done.
FL_NAKED fl_b24a40() {
    FL_COUNT_CALL(FL_STREAM_FREQ)
    __asm {
        cmp byte ptr ds:[0108D6DCh], 0
        jne slow
        mov edx, dword ptr [esp + 4]
        lea eax, [edx + 178h]
        shl eax, 4
        mov eax, dword ptr [eax + ecx]
        cmp eax, dword ptr [esp + 8]
        jne slow
        ret 8
    slow:
        mov eax, fs:[0]
        jmp dword ptr [fl_x_b24a46]
    }
}
// B21C20 / B21D10 thiscall(renderer, shader) ret 4: bind when the native shader (+8) changed
#define FL_BIND(name, id, slot, cont) \
    FL_NAKED name() { \
        FL_COUNT_CALL(id) \
        __asm { cmp byte ptr ds:[0108D6DCh], 0 } \
        __asm { jne slow } \
        __asm { mov eax, dword ptr [esp + 4] } \
        __asm { cmp dword ptr [ecx + slot], 0 } \
        __asm { je none } \
        __asm { test eax, eax } \
        __asm { jz slow } \
        __asm { mov edx, dword ptr [ecx + slot] } \
        __asm { mov edx, dword ptr [edx + 8] } \
        __asm { cmp edx, dword ptr [eax + 8] } \
        __asm { jne slow } \
        __asm { ret 4 } \
        __asm none: \
        __asm { test eax, eax } \
        __asm { jnz slow } \
        __asm { ret 4 } \
        __asm slow: \
        __asm { mov eax, fs:[0] } \
        __asm { jmp dword ptr [cont] } \
    }
FL_BIND(fl_b21c20, FL_BIND_PS, 176Ch, fl_x_b21c26)
FL_BIND(fl_b21d10, FL_BIND_VS, 1770h, fl_x_b21d16)
#undef FL_BIND
// B63D50 fastcall(out, in), eax ecx edx stay: inverse of an affine matrix with orthogonal rows (each row / its length squared, transposed; -t * R)
FL_NAKED fl_b63d50() {
    FL_COUNT_CALL(FL_AFFINE_INVERSE)
    __asm {
        cmp ecx, edx
        je inplace                            // the exe reads in after writing out: keep its result
        sub esp, 80
        movups xmmword ptr [esp], xmm1
        movups xmmword ptr [esp + 16], xmm2
        movups xmmword ptr [esp + 32], xmm3
        movups xmmword ptr [esp + 48], xmm4
        movups xmmword ptr [esp + 64], xmm5
        movups xmm0, xmmword ptr [edx]
        movups xmm1, xmmword ptr [edx + 10h]
        movups xmm2, xmmword ptr [edx + 20h]
        movaps xmm3, xmm0
        unpcklps xmm0, xmm1                   // x0 x1 y0 y1
        unpckhps xmm3, xmm1                   // z0 z1 w0 w1
        movaps xmm1, xmm0
        movlhps xmm0, xmm2                    // x0 x1 x2 y2
        shufps xmm1, xmm2, 0DEh               // y0 y1 y2 w2   (2 3 | 1 3)
        shufps xmm3, xmm2, 0E4h               // z0 z1 z2 w2   (0 1 | 2 3)
        andps xmm0, xmmword ptr [fl_k_xyz]
        andps xmm1, xmmword ptr [fl_k_xyz]
        andps xmm3, xmmword ptr [fl_k_xyz]
        movaps xmm2, xmm0                     // len2 = (x*x + y*y) + z*z
        mulps xmm2, xmm2
        movaps xmm4, xmm1
        mulps xmm4, xmm4
        addps xmm2, xmm4
        movaps xmm4, xmm3
        mulps xmm4, xmm4
        addps xmm2, xmm4
        divps xmm0, xmm2
        divps xmm1, xmm2
        divps xmm3, xmm2
        andps xmm0, xmmword ptr [fl_k_xyz]    // 0 / 0 in the 4th column
        andps xmm1, xmmword ptr [fl_k_xyz]
        andps xmm3, xmmword ptr [fl_k_xyz]
        movss xmm2, dword ptr [edx + 30h]     // row 3 = ((-row0 * tx) - row1 * ty) - row2 * tz
        movss xmm4, dword ptr [edx + 34h]
        movss xmm5, dword ptr [edx + 38h]
        shufps xmm2, xmm2, 0
        shufps xmm4, xmm4, 0
        shufps xmm5, xmm5, 0
        mulps xmm2, xmm0
        mulps xmm4, xmm1
        mulps xmm5, xmm3
        xorps xmm2, xmmword ptr [fl_k_sign]
        subps xmm2, xmm4
        subps xmm2, xmm5
        movups xmmword ptr [ecx], xmm0
        movups xmmword ptr [ecx + 10h], xmm1
        movups xmmword ptr [ecx + 20h], xmm3
        movlps qword ptr [ecx + 30h], xmm2
        movhlps xmm2, xmm2
        movss dword ptr [ecx + 38h], xmm2
        movss xmm0, dword ptr ds:[00D7A24Ch]  // 1.0f, the exe's constant; xmm0 ends as in the exe
        movss dword ptr [ecx + 3Ch], xmm0
        movups xmm1, xmmword ptr [esp]
        movups xmm2, xmmword ptr [esp + 16]
        movups xmm3, xmmword ptr [esp + 32]
        movups xmm4, xmmword ptr [esp + 48]
        movups xmm5, xmmword ptr [esp + 64]
        add esp, 80
        ret
    inplace:
        sub esp, 18h
        fld dword ptr [edx + 4]
        jmp dword ptr [fl_x_b63d56]
    }
}
// singletons: the object exists after the first call
#define FL_SINGLETON(name, id, where, cont) \
    FL_NAKED name() { \
        FL_COUNT_CALL(id) \
        __asm { mov eax, dword ptr ds:[where] } \
        __asm { test eax, eax } \
        __asm { jz create } \
        __asm { ret } \
        __asm create: \
        __asm { mov eax, fs:[0] } \
        __asm { jmp dword ptr [cont] } \
    }
FL_SINGLETON(fl_8667f0, FL_EFFECT_JOB, 0F87658h, fl_x_8667f6)
FL_SINGLETON(fl_51f6b0, FL_EFFECT_OPTIONS, 0F8C27Ch, fl_x_51f6b6)
FL_SINGLETON(fl_875670, FL_INTERP_DESC, 0F878D8h, fl_x_875676)
#undef FL_SINGLETON
// 42B260 thiscall(v): v /= len2 > [CE3820] ? sqrt(len2) : [CE3C70]
FL_NAKED fl_42b260() {
    FL_COUNT_CALL(FL_NORMALIZE_FLOOR)
    __asm {
        sub esp, 48
        movups xmmword ptr [esp], xmm0
        movups xmmword ptr [esp + 16], xmm1
        movups xmmword ptr [esp + 32], xmm2
        movss xmm0, dword ptr [ecx]
        movss xmm1, dword ptr [ecx + 4]
        movss xmm2, dword ptr [ecx + 8]
        mulss xmm0, xmm0
        mulss xmm1, xmm1
        mulss xmm2, xmm2
        addss xmm0, xmm1
        addss xmm0, xmm2
        cvtss2sd xmm1, xmm0
        comisd xmm1, qword ptr ds:[00CE3820h]
        jbe tiny                              // also NaN, like the exe
        sqrtss xmm0, xmm0
        jmp divide
    tiny:
        cvtsd2ss xmm0, qword ptr ds:[00CE3C70h]
    divide:
        movss xmm2, dword ptr [ecx + 8]
        divss xmm2, xmm0
        shufps xmm0, xmm0, 0
        xorps xmm1, xmm1
        movlps xmm1, qword ptr [ecx]
        divps xmm1, xmm0
        movlps qword ptr [ecx], xmm1
        movss dword ptr [ecx + 8], xmm2
        movups xmm0, xmmword ptr [esp]
        movups xmm1, xmmword ptr [esp + 16]
        movups xmm2, xmmword ptr [esp + 32]
        add esp, 48
        ret
    }
}

struct FlRow {
    uint32_t va;
    void(__cdecl* leaf)();
    const char* name;
    uint32_t from, to;   // exe code the rare path continues in: [from, to) must be the original (0 = no rare path in the exe)
    uint32_t crc;        // of that range
    uint8_t args;        // stack dwords popped
};
extern "C" const FlRow fl_rows[FL_COUNT] = {
    {0xB6E8C0, fl_b6e8c0, "Model_GetWorldSphere", 0, 0, 0, 0},
    {0x7C1180, fl_7c1180, "Sphere_Transform", 0, 0, 0, 2},
    {0xB6FCB0, fl_b6fcb0, "Camera_GetViewMatrix", 0xB6FCBD, 0xB6FCEA, 0xF161B772u, 0},
    {0x413920, fl_413920, "Mat4_Multiply", 0, 0, 0, 2},
    {0x4134F0, fl_4134f0, "Mat4_Copy", 0, 0, 0, 1},
    {0x722C20, fl_722c20, "Vec_AccumulateAbs", 0, 0, 0, 4},
    {0xB7C6D0, fl_b7c6d0, "DirectionalLight_IsType", 0, 0, 0, 1},
    {0x730ED0, fl_730ed0, "MRTGun_IsKindOf", 0, 0, 0, 1},
    {0x6FB3D0, fl_6fb3d0, "MCruiser_IsKindOf", 0, 0, 0, 1},
    {0xB24A40, fl_b24a40, "Renderer_SetStreamFrequency", 0xB24A46, 0xB24AF7, 0xB21BABA7u, 2},
    {0xB21C20, fl_b21c20, "Renderer_BindPixelShader", 0xB21C26, 0xB21D02, 0x750AD61Cu, 1},
    {0xB21D10, fl_b21d10, "Renderer_BindVertexShader", 0xB21D16, 0xB21DF2, 0x5A3D5BDAu, 1},
    {0xB732C0, fl_b732c0, "MeshObject_GetElement", 0, 0, 0, 1},
    {0xB63D50, fl_b63d50, "Matrix_AffineInverse", 0xB63D56, 0xB63F0A, 0x032F9B70u, 0},
    {0x8667F0, fl_8667f0, "EffectJob_GetSingleton", 0x8667F6, 0x8668BE, 0xB78B894Au, 0},
    {0x51F6B0, fl_51f6b0, "ModelEffectOptions_GetSingleton", 0x51F6B6, 0x51F766, 0x73956D69u, 0},
    {0x42B260, fl_42b260, "Vec3_NormalizeWithFloor", 0, 0, 0, 0},
    {0xB8F100, fl_b8f100, "Group_GetWorldSphere", 0xB8F118, 0xB8F12F, 0x415E3ADAu, 0},
    {0x875670, fl_875670, "StepJobInterpolation_GetDescriptor", 0x875676, 0x87573E, 0x6104924Au, 0},
};
inline uint32_t FlCrc(uint32_t from, uint32_t to) {   // FNV-1a
    uint32_t h = 2166136261u;
    for (uint32_t a = from; a < to; ++a) h = (h ^ *reinterpret_cast<const uint8_t*>(a)) * 16777619u;
    return h;
}
