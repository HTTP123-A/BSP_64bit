// frame_cost_calls_rr.h - [frame_cost] calls_p1 bodies (part 1, rows 7-15): render_rest / game_world (claude2 frame_cost_1312, 13/12/2026). CHUA THU trong game.
// Included once by frame_cost_calls_core.h (DLL: frame_cost_calls.cpp; offline test: test_fc.cpp).
#pragma once

extern "C" {
using fcc::u8; using fcc::u16; using fcc::u32; using fcc::M; using fcc::A; using fcc::X87Copy;

// mode 2 of a thiscall row with one stack argument whose effects are all in children: the exe code runs once, its EAX is given back
void fcc_check_old4(fcc::Frame& f) {
    f.eax = fcc::OldThis<u32>(f.id, f.ecx, f.edx, f.a[0]);
    f.ok = true;
}

// A8FCF0 thiscall SystemShadowMap_GetDepthTexture() -> the system shadow map's depth texture (F8BBF0 +18) when that map is on (+C and +D),
// else this one's (+384). Callers keep EDX (keepregs.inc): naked, the exe's instructions (the tail jump to A8FDB0 `mov eax, [ecx + 18h]` inline).
__declspec(naked) void fcc_a8fcf0() {
    __asm {
        mov eax, dword ptr ds:[0F8BBF0h]
        cmp byte ptr [eax + 0Ch], 0
        je own
        cmp byte ptr [eax + 0Dh], 0
        je own
        mov ecx, eax
        mov eax, dword ptr [ecx + 18h]
        ret
    own:
        mov eax, dword ptr [ecx + 384h]
        ret
    }
}

// 875B90 thiscall StepJobWave2_Run(element) ret 4: TickElement_RunSubNodes(element, step D0DE84) (8759B0, game_world's hook).
u32 __fastcall fcc_875b90(u32, u32, u32 element) {
    return fcc::ExeThis<u32>(0x8759B0, element, X87Copy(M<u32>(0xD0DE84)));
}

// 874FE0 thiscall StepJobWave3_Run(job) ret 4: job slot 8 (step D0DE84), then EntityPose_RefreshWorld(job +28) (414DB0, last46 body).
void __fastcall fcc_874fe0(u32, u32, u32 job) {
    fcc::VCall<u32>(job, 8, X87Copy(M<u32>(0xD0DE84)));
    fcc::ExeThis<u32>(0x414DB0, M<u32>(job + 0x28));
}

// 8750A0 thiscall StepJobWave1_Run(job) ret 4: job slots 4 (step D0DE84) and C, refresh the pose (+28); the first time (+10C clear) also
// refresh again, mark it and build the inverse (B63D50 fastcall(+110, +CC), fast_leaves' leaf).
void __fastcall fcc_8750a0(u32, u32, u32 job) {
    fcc::VCall<u32>(job, 4, X87Copy(M<u32>(0xD0DE84)));
    fcc::VCall<u32>(job, 0xC);
    fcc::ExeThis<u32>(0x414DB0, M<u32>(job + 0x28));
    const u32 pose = M<u32>(job + 0x28);
    if (M<u8>(pose + 0x10C)) return;
    fcc::ExeThis<u32>(0x414DB0, pose);
    M<u8>(pose + 0x10C) = 1;
    reinterpret_cast<void(__fastcall*)(u32, u32)>(static_cast<uintptr_t>(0xB63D50))(pose + 0x110, pose + 0xCC);
}

// 875160 thiscall StepJobInterpolation_Run(job) ret 4: job slot 4 with this one's step (+8). EAX = the slot's.
u32 __fastcall fcc_875160(u32 self, u32, u32 job) {
    return fcc::VCall<u32>(job, 4, X87Copy(M<u32>(self + 8)));
}

// BF02F0 thiscall StructuredReader_ReadRawBytesDebitActual(buf, n, u32* budget) ret 0Ch: the stream (*this) slot 24 reads (buf, n, &got),
// then *budget -= got. EAX = budget.
u32 __fastcall fcc_bf02f0(u32 self, u32, u32 buf, u32 n, u32 budget) {
    u32 got = n;                                     // the exe hands the address of its own argument slot (n)
    fcc::VCall<u32>(M<u32>(self), 0x24, buf, n, A(&got));
    M<u32>(budget) -= got;
    return budget;
}
void fcc_check_bf02f0(fcc::Frame& f) {
    f.eax = fcc::OldThis<u32>(fcc::FCC_BF02F0, f.ecx, f.edx, f.a[0], f.a[1], f.a[2]);
    f.ok = f.eax == f.a[2];
}

// ADC5F0 thiscall TerrainBlockU16_Sample(float* out, x, y) ret 0Ch: u16 cell (+40)[y * width(+38) + x]; FFFF = no data -> D7A240, else
// cell * scale(+34) + offset(+2C). EAX = out. Callers keep ECX (keepregs.inc): naked, the exe's instructions (x87 identical at PC24 / PC53).
__declspec(naked) void fcc_adc5f0() {
    __asm {
        mov eax, dword ptr [ecx + 38h]
        imul eax, dword ptr [esp + 0Ch]
        add eax, dword ptr [esp + 8]
        mov edx, dword ptr [ecx + 40h]
        movzx eax, word ptr [edx + eax * 2]
        cmp ax, 0FFFFh
        jne cell
        mov eax, dword ptr [esp + 4]
        movss xmm0, dword ptr ds:[0D7A240h]
        movss dword ptr [eax], xmm0
        ret 0Ch
    cell:
        fld dword ptr [ecx + 34h]
        movzx edx, ax
        mov eax, dword ptr [esp + 4]
        mov dword ptr [esp + 0Ch], edx
        fild dword ptr [esp + 0Ch]
        fmulp st(1), st
        fadd dword ptr [ecx + 2Ch]
        fstp dword ptr [eax]
        ret 0Ch
    }
}
void fcc_check_adc5f0(fcc::Frame& f) {
    const u32 cell = M<u16>(M<u32>(f.ecx + 0x40) + 2 * (M<u32>(f.ecx + 0x38) * f.a[2] + f.a[1]));
    f.eax = fcc::OldThis<u32>(fcc::FCC_ADC5F0, f.ecx, f.edx, f.a[0], f.a[1], f.a[2]);
    double want = M<float>(0xD7A240), size = 0;     // PC24 rounds the product to 24 bits: limit relative to the terms (they may cancel)
    if (cell != 0xFFFF) {
        const double p = static_cast<double>(cell) * M<float>(f.ecx + 0x34), o = M<float>(f.ecx + 0x2C);
        want = static_cast<float>(p + o);
        size = (p < 0 ? -p : p) + (o < 0 ? -o : o);
    }
    const double got = M<float>(f.a[0]), d = got - want;
    f.ok = f.eax == f.a[0] && (got == want || (got != got && want != want) || (d <= 1e-5 * size && -d <= 1e-5 * size));
}

// 78CF20 thiscall GameWorld_SampleWaterHeight(x, z) ret 8 -> float: wave height (78C890) * coverage (B9CF50) of the wave field (+A8).
// Both children return in st0 at the caller's precision: taken as double (fstp qword as the exe), product rounded to float as the exe's
// fstp dword. PC53: identical; PC24: the exe rounds the product once to 24 bits, here 53 then 24 (last bit at most).
float __fastcall fcc_78cf20(u32 self, u32, u32 x, u32 z) {
    using Sample = double(__fastcall*)(u32, u32, u32, u32);
    const u32 xq = X87Copy(x), zq = X87Copy(z);
    const double h = reinterpret_cast<Sample>(static_cast<uintptr_t>(0x78C890))(M<u32>(self + 0xA8), 0, xq, zq);
    const double m = reinterpret_cast<Sample>(static_cast<uintptr_t>(0xB9CF50))(M<u32>(self + 0xA8), 0, xq, zq);
    return static_cast<float>(m * h);
}
void fcc_check_78cf20(fcc::Frame& f) {
    f.fres = reinterpret_cast<float(__fastcall*)(u32, u32, u32, u32)>(static_cast<uintptr_t>(fcc_orig[fcc::FCC_78CF20]))(f.ecx, f.edx, f.a[0], f.a[1]);
    f.ok = true;
}

// AEE0F0 thiscall TextureAtlasItem_MatchesName(const String* s) ret 4 -> bool: equal to the item's name (+C, 435C40), or the name ends
// with "<s>/"-style prefix: s shorter, the name's char before the rest is '/', 43E9A0(name, s, rest) says the tail matches.
// EAX's upper bytes are kept as the exe leaves them (435C40's result / the name length).
u32 __fastcall fcc_aee0f0(u32 self, u32, u32 s) {
    const u32 name = self + 0xC;
    const u32 r = fcc::ExeThis<u32>(0x435C40, s, name);
    if (static_cast<u8>(r)) return (r & 0xFFFFFF00u) | 1u;
    const u32 len = M<u32>(name), sl = M<u32>(s);
    if (sl >= len) return len & 0xFFFFFF00u;
    const u32 rest = len - sl;
    if (M<u8>(M<u32>(self + 0x10) + rest - 1) == 0x2F && static_cast<u8>(fcc::ExeThis<u32>(0x43E9A0, name, s, rest))) return 1;
    return 0;
}
}  // extern "C"
