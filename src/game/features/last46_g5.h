// last46 g5: ocean, once per frame / per ocean (claude2 last46_1312, worker of group 5, 13/12/2026). CHUA THU trong game.
// Rows: last46_g5_rows.inc. Notes and proof: work\g5_notes.md. Data layouts: modules\ocean (bsp_ocean.h, ocean_host.cpp).
//   B95750 OceanSpectrum_BuildInitial  thiscall(sim), ret: h0 65x65 (+10h), 1/k 64x64 (+60h), omega 64x64 (+50h), then vt+10h(sim)
//   B9D7B0 RefreshGridTiles            thiscall(field), ret: level 0 + 4 maxima + mip pyramid (+2B0h), then jmp vt+0Ch(field)
// Exe children called as they are (same results bit for bit): B94CA0 Phillips, BF0DF0 normal(mean, sigma) of the tr1 Mersenne twister
// (log / sqrt of the exe's CRT inside), B9A990 mip cell (average + normal). Plain float maths are done here: float ops on float values
// equal the x87 ones at 24, 53 and 64 bit. The two double constants D638E8h (2 pi) and CF9058h (g = 9.81) hold float values, so every
// product / quotient below is of two floats: rounding to double first and then to float gives the x87 result at 24, 53 and 64 bit.
#pragma once
#include <cmath>
#include <cstring>
#include <float.h>

namespace l46g5 {
using l46::u8; using l46::u32; using l46::M;
// std::vector<T> {first, last} at `v`: first != 0 and indexes 0..n-1 valid (the exe: (int)(last - first) >> log2(size), unsigned compare)
__forceinline bool VecHas(u32 v, u32 sizeLog2, u32 n) {
    const u32 first = M<u32>(v);
    return first && n <= (u32)((int)(M<u32>(v + 4) - first) >> sizeLog2);
}
__forceinline bool SpectrumVectorsOk(u32 sim) {
    return VecHas(sim + 0x10, 3, 0x1081) && VecHas(sim + 0x60, 2, 0x1000) && VecHas(sim + 0x50, 2, 0x1000);
}
// write (body) or compare with what is there (mode-2 check)
template <bool kCheck> __forceinline void Put(float* p, float v, bool& ok) {
    if (kCheck) { u32 a, b; memcpy(&a, p, 4); memcpy(&b, &v, 4); ok &= a == b; }
    else *p = v;
}

// B95750 without the bounds checks and the final vt+10h call.
// L = t*t / g (t = wind speed +74h, g = [CF9058h]) -> +78h, L * [+8Ch] -> +7Ch. std::tr1::mt19937 seeded 1105h (BF0CF0), the exe's
// normal_distribution BF0DF0(mean 0, sigma 1). h0 (+10h, 65x65 complex): row i = kx, column j = ky (-32..32, k = n * [D638E8h]):
// g1 = N, g2 = N, s = sqrt(Phillips(ky, kx)) * [109048Ch], h0 = (g2 * s, g1 * s). 64x64 (-32..31): k = |(kx, ky)|,
// [+60h] = 1 / max(k, [CF7FE8h]), [+50h] = sqrt(k * g).
template <bool kCheck> bool Spectrum(u32 sim) {
    bool ok = true;
    const double kStep = M<double>(int(::game::exe::var::rdata::rdata_D638E8)), kGrav = M<double>(int(::game::exe::var::rdata::rdata_CF9058));
    float kv[65];   // (float)(n * kStep): x87 fild + fmul qword + fstp dword (exact product in double; checked offline for n = -32..32)
    for (int n = 0; n < 65; ++n) kv[n] = (float)((double)(n - 32) * kStep);

    // L: at 24 bit the x87 rounds t*t to float before the divide; at 53 / 64 bit t*t stays exact (48 bits)
    const float t = M<float>(sim + 0x74);
    const bool pc24 = (_control87(0, 0) & _MCW_PC) == _PC_24;
    const float len = pc24 ? (float)((double)(t * t) / kGrav) : (float)((double)t * t / kGrav);
    Put<kCheck>(&M<float>(sim + 0x78), len, ok);
    Put<kCheck>(&M<float>(sim + 0x7C), len * M<float>(sim + 0x8C), ok);

    alignas(8) u8 eng[0x9C8];   // the exe's local: [0] index, [1..270h] state, byte 9C4h = 1 / 9C5h = 0 (no debug checks)
    u32* const mt = reinterpret_cast<u32*>(eng);
    mt[1] = 0x1105u | 1u;
    for (u32 i = 1; i < 0x270; ++i) mt[i + 1] = mt[i] * 0x10DCDu;
    mt[0] = 0x270;
    eng[0x9C4] = 1; eng[0x9C5] = 0;
    const u32 rng = l46::A(eng);
    const float amp = M<float>(int(::game::exe::var::data::data_109048C));
    float* h0 = &M<float>(M<u32>(sim + 0x10));
    for (int i = 0; i < 65; ++i)
        for (int j = 0; j < 65; ++j, h0 += 2) {
            const float g1 = l46::ExeThis<float>(int(::game::exe::fn::other::BSP_RandomState_NormalFloat_00bf0df0), rng, 0.0f, 1.0f);
            const float g2 = l46::ExeThis<float>(int(::game::exe::fn::other::BSP_RandomState_NormalFloat_00bf0df0), rng, 0.0f, 1.0f);
            const double p = l46::ExeThis<double>(int(::game::exe::fn::ocean::BSP_OceanSpectrum_PhillipsTerm), sim, kv[j], kv[i]);   // st0 = a float value
            const float s = (float)std::sqrt(p) * amp;                              // _CIsqrt(double) -> float
            Put<kCheck>(h0, g2 * s, ok);
            Put<kCheck>(h0 + 1, g1 * s, ok);
        }

    const float kMin = M<float>(int(::game::exe::var::rdata::rdata_CF7FE8));
    float* inv = &M<float>(M<u32>(sim + 0x60));
    float* omega = &M<float>(M<u32>(sim + 0x50));
    for (int i = 0; i < 64; ++i) {
        const float kx2 = kv[i] * kv[i];
        for (int j = 0; j < 64; ++j, ++inv, ++omega) {
            const float k = std::sqrt(kv[j] * kv[j] + kx2);
            Put<kCheck>(inv, 1.0f / (kMin > k ? kMin : k), ok);
            Put<kCheck>(omega, std::sqrt((float)((double)k * kGrav)), ok);   // k * g: float x float (checked offline on the grid)
        }
    }
    return ok;
}

// B9D7B0 level-0 / mip constants: factor handed to B9A990 for level k (k = 0: +0.0, 1..4: constants, >= 5: the exe reads past its
// table into its own frame: [esp+54h] = local never written, then the return address and the caller's stack)
__forceinline u32 MipFactor(u32 k, const u32* old) {
    static constexpr u32 kAt[5] = {0, int(::game::exe::var::rdata::rdata_CE54A0), int(::game::exe::var::rdata::rdata_CE3800), int(::game::exe::var::rdata::rdata_CE3860), int(::game::exe::var::rdata::rdata_D7A24C)};
    u32 v = k == 0 ? 0u : k < 5 ? M<u32>(kAt[k]) : old[k - 3];
    if ((v & 0x7F800000u) == 0x7F800000u && (v & 0x3FFFFFu) && !(v & 0x400000u)) v |= 0x400000u;   // pushed through fld / fstp
    return v;
}
}  // namespace l46g5

extern "C" {
// ---------------------------------------------------------------------------------------------------------------------------------
// B95750 OceanSpectrum_BuildInitial (sim). Vectors too short / null: the exe calls the CRT's invalid-parameter report -> the exe's code.
// EAX: void for the callers; the exe leaves vt+10h's EAX there, the body too (mode 2 compares it).
l46::u32 __fastcall l46_b95750(l46::u32 sim, l46::u32 edx) {
    using namespace l46g5;
    if (!SpectrumVectorsOk(sim)) {
        ++l46_fallback[l46::L46_B95750];
        return l46::OldThis<u32>(l46::L46_B95750, sim, edx);
    }
    Spectrum<false>(sim);
    return l46::VCall<u32>(sim, 0x10);
}

// ---------------------------------------------------------------------------------------------------------------------------------
// B9D7B0 RefreshGridTiles (field). Level 0 (w x h at [field+2B0h] = {w, h, cells of 24 bytes}): cell (x, y) from the simulation's
// grids at [field+BCh] (index (y & 63) * 64 + (x & 63)): +30h = displacement (a, b), +20h = height h:
//   cell = {a, d = c - h, b, 3 words}  (c = [D7A208h] = -0.0: d = -h), |v| = v > 0 ? v : c - v
//   maxima +104h = max(., [B8h] * |d|) (NaN: new), +108h = max(|a|), +10Ch = max(|d|), +110h = max(|b|) (NaN: old)
// The 3 words +0Ch..+14h (the normal) come from exe locals that are never written (stack left by earlier calls): the entry keeps that
// stack as it is and hands its address to the body. Mips: level k+1 cell = B9A990(2x2 cells of level k, factor), k < [field+2B4h] - 1.
// Then the exe jumps to vt+0Ch(field) (UploadHeightTexture): the body calls it and returns its EAX.
// Grids too short / null (CRT invalid-parameter report) -> the exe's code (then the 3 words come from this frame: error path only).
l46::u32 __fastcall l46_b9d7b0_body(l46::u32 f, l46::u32 stk) {
    using namespace l46g5;
    u32* const old = &M<u32>(stk);   // old[0..2] = the exe's locals [esp+4Ch..54h], old[3] = return address, old[4..] = caller
    const u32 lv = M<u32>(f + 0x2B0);
    const u32 w = M<u32>(lv), h = M<u32>(lv + 4);
    if (w && h) {
        const u32 o = M<u32>(f + 0xBC);
        const u32 last = ((h < 64 ? h : 64) - 1) * 64 + (w < 64 ? w : 64);   // highest index + 1
        if (!VecHas(o + 0x30, 3, last) || !VecHas(o + 0x20, 3, last)) {
            ++l46_fallback[l46::L46_B9D7B0];
            return l46::OldThis<u32>(l46::L46_B9D7B0, f, 0);
        }
        const float* const disp = &M<float>(M<u32>(o + 0x30));
        const float* const hgt = &M<float>(M<u32>(o + 0x20));
        const float c = M<float>(int(::game::exe::var::rdata::rdata_D7A208)), sc = M<float>(f + 0xB8);
        float e0 = M<float>(f + 0x104), e1 = M<float>(f + 0x108), e2 = M<float>(f + 0x10C), e3 = M<float>(f + 0x110);
        u32* cell = &M<u32>(M<u32>(lv + 8));
        for (u32 y = 0; y < h; ++y) {
            const u32 row = (y & 63) << 6;
            for (u32 x = 0; x < w; ++x, cell += 6) {
                const u32 i = row + (x & 63);
                const float a = disp[2 * i], b = disp[2 * i + 1], d = c - hgt[2 * i];
                const float ad = d > 0.0f ? d : c - d, aa = a > 0.0f ? a : c - a, ab = b > 0.0f ? b : c - b;
                const float m = sc * ad;
                e0 = e0 > m ? e0 : m;
                e1 = aa > e1 ? aa : e1;
                e2 = ad > e2 ? ad : e2;
                e3 = ab > e3 ? ab : e3;
                float* const cf = reinterpret_cast<float*>(cell);
                cf[0] = a; cf[1] = d; cf[2] = b;
                cell[3] = old[0]; cell[4] = old[1]; cell[5] = old[2];
            }
        }
        M<float>(f + 0x104) = e0; M<float>(f + 0x108) = e1; M<float>(f + 0x10C) = e2; M<float>(f + 0x110) = e3;
    }
    // the exe then fills its factor table: [esp+4Ch] = [CE3860h], [esp+50h] = [D7A24Ch] are 2 of the 3 words read above; they stay on
    // the stack after the return (the next call from the same depth reads them, if nothing else wrote there): leave them the same way
    old[0] = M<u32>(int(::game::exe::var::rdata::rdata_CE3860)); old[1] = M<u32>(int(::game::exe::var::rdata::rdata_D7A24C));
    const u32 n = M<u32>(f + 0x2B4) - 1;
    for (u32 k = 0; k < n; ++k) {
        const u32 l0 = M<u32>(f + 0x2B0) + 12 * k;
        const u32 w0 = M<u32>(l0), d0 = M<u32>(l0 + 8), w1 = M<u32>(l0 + 12), h1 = M<u32>(l0 + 16), d1 = M<u32>(l0 + 20);
        const u32 fac = MipFactor(k, old);
        for (u32 y = 0; y < h1; ++y)
            for (u32 x = 0; x < w1; ++x) {
                const u32 p0 = d0 + 24 * (w0 * 2 * y + 2 * x), p1 = d0 + 24 * (w0 * (2 * y + 1) + 2 * x);
                l46::ExeThis<void>(int(::game::exe::fn::ocean::BSP_OceanGrid_AverageQuad), d1 + 24 * (w1 * y + x), p0, p0 + 24, p1, p1 + 24, fac);
            }
    }
    return l46::VCall<u32>(f, 0xC);
}
// entry: keeps the 3 stack words under the return address in place (see above), ecx = field, edx = their address
__declspec(naked) void l46_b9d7b0_entry() {
    __asm {
        sub esp, 0Ch
        mov edx, esp
        call l46_b9d7b0_body
        add esp, 0Ch
        ret
    }
}

// ---- mode 2 checks: the exe's code runs once; its results are recomputed here from the same inputs (no second vt call)
void l46_check_b95750(l46::Frame& f) {
    f.eax = l46::OldThis<l46::u32>(l46::L46_B95750, f.ecx, f.edx);
    if (l46g5::SpectrumVectorsOk(f.ecx)) f.ok = l46g5::Spectrum<true>(f.ecx);
}
// level 0 (3 floats per cell) + maxima from the grids, mip cells (3 floats) through B9A990 into a scratch cell
void l46_check_b9d7b0(l46::Frame& f) {
    using namespace l46g5;
    const u32 fld = f.ecx;
    float e[4]; memcpy(e, &M<float>(fld + 0x104), 16);
    f.eax = l46::OldThis<u32>(l46::L46_B9D7B0, fld, f.edx);
    const u32 lv = M<u32>(fld + 0x2B0);
    const u32 w = M<u32>(lv), h = M<u32>(lv + 4);
    bool ok = true;
    if (w && h) {
        const u32 o = M<u32>(fld + 0xBC);
        const u32 last = ((h < 64 ? h : 64) - 1) * 64 + (w < 64 ? w : 64);
        if (!VecHas(o + 0x30, 3, last) || !VecHas(o + 0x20, 3, last)) return;
        const float* const disp = &M<float>(M<u32>(o + 0x30));
        const float* const hgt = &M<float>(M<u32>(o + 0x20));
        const float c = M<float>(int(::game::exe::var::rdata::rdata_D7A208)), sc = M<float>(fld + 0xB8);
        float* cell = &M<float>(M<u32>(lv + 8));
        for (u32 y = 0; y < h; ++y)
            for (u32 x = 0; x < w; ++x, cell += 6) {
                const u32 i = ((y & 63) << 6) + (x & 63);
                const float a = disp[2 * i], b = disp[2 * i + 1], d = c - hgt[2 * i];
                const float ad = d > 0.0f ? d : c - d, aa = a > 0.0f ? a : c - a, ab = b > 0.0f ? b : c - b;
                const float m = sc * ad;
                e[0] = e[0] > m ? e[0] : m;
                e[1] = aa > e[1] ? aa : e[1];
                e[2] = ad > e[2] ? ad : e[2];
                e[3] = ab > e[3] ? ab : e[3];
                Put<true>(cell, a, ok); Put<true>(cell + 1, d, ok); Put<true>(cell + 2, b, ok);
            }
        for (int k = 0; k < 4; ++k) Put<true>(&M<float>(fld + 0x104 + 4 * k), e[k], ok);
    }
    const u32 n = M<u32>(fld + 0x2B4) - 1;
    for (u32 k = 0; k < n && k < 16; ++k) {
        const u32 l0 = lv + 12 * k;
        const u32 w0 = M<u32>(l0), d0 = M<u32>(l0 + 8), w1 = M<u32>(l0 + 12), h1 = M<u32>(l0 + 16), d1 = M<u32>(l0 + 20);
        for (u32 y = 0; y < h1; ++y)
            for (u32 x = 0; x < w1; ++x) {
                float s[6];
                const u32 p0 = d0 + 24 * (w0 * 2 * y + 2 * x), p1 = d0 + 24 * (w0 * (2 * y + 1) + 2 * x);
                l46::ExeThis<void>(int(::game::exe::fn::ocean::BSP_OceanGrid_AverageQuad), l46::A(s), p0, p0 + 24, p1, p1 + 24, 0u);
                float* const q = &M<float>(d1 + 24 * (w1 * y + x));
                Put<true>(q, s[0], ok); Put<true>(q + 1, s[1], ok); Put<true>(q + 2, s[2], ok);
            }
    }
    f.ok = ok;
}
}
