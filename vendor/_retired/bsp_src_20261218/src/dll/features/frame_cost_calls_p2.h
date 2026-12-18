// frame_cost_calls_p2.h - [frame_cost] calls_p2 bodies (frame_cost2_1312, worker A, 13/12/2026): effect functions that grow with the battle.
// Included once by frame_cost_calls_core.h (DLL: frame_cost_calls.cpp; offline test: agents\claude2\frame_cost2_1312\partA\test). CHUA THU trong game.
// Float math: an x87 chain the exe keeps on the stack is computed in float when the caller runs x87 at 24 bit (main thread) and in double at 53 bit
// (pool helpers): the same roundings as the exe except denormal / overflow ranges. Every pointer / int / byte / word the exe writes is written the same.
#pragma once
#include <cmath>
#include <emmintrin.h>

extern "C" {
using fcc::u8; using fcc::u16; using fcc::u32; using fcc::M; using fcc::A; using fcc::X87Copy;

inline float fcc_p2_f(u32 bits) { float f; memcpy(&f, &bits, 4); return f; }
inline u32 fcc_p2_bits(float f) { u32 b; memcpy(&b, &f, 4); return b; }

// The exe's own CRT helpers that take their operand on the x87 stack (called the way the exe calls them).
// BF7420 _ftol2: st0 -> EAX (SSE2 path when the CRT flag 109EEA4 is set, x87 path otherwise).
__declspec(naked) u32 __cdecl fcc_p2_ftol(float) {
    __asm {
        fld dword ptr [esp + 4]
        mov eax, 0BF7420h
        call eax
        ret
    }
}
// x87 precision of the caller (main thread PC24, pool helpers PC53): only where the exe compares an x87 sum / product that it never rounds to a
// float (a branch must not depend on the precision we compute in).
__declspec(naked) u32 __cdecl fcc_p2_cw() {
    __asm {
        sub esp, 4
        fnstcw word ptr [esp]
        movzx eax, word ptr [esp]                                   // same size as the store: forwarded (a 32-bit load stalls)
        add esp, 4
        ret
    }
}
inline bool fcc_p2_pc24() { return (fcc_p2_cw() & 0x300u) == 0; }
// BF857A fmod(st1, st0) with st0 = 1 (bsp_hybrid: jmp AF1C40, an fprem loop) -> st0
__declspec(naked) float __cdecl fcc_p2_fmod1(float) {
    __asm {
        fld dword ptr [esp + 4]
        fld1
        mov eax, 0BF857Ah
        call eax
        ret
    }
}

// B099EB..B09A07 of B09510: fade = 2^(CE3958 * log2 base) with the exe's own instructions, at the caller's precision (bit-exact)
__declspec(naked) float __cdecl fcc_p2_pow(float) {
    __asm {
        fld dword ptr ds:[0CE3958h]
        fld dword ptr [esp + 4]
        fyl2x
        fld st(0)
        frndint
        fsub st(1), st(0)
        fxch st(1)
        f2xm1
        fld1
        faddp st(1), st(0)
        fscale
        fstp st(1)
        ret
    }
}

extern "C++" {   // templates (X = float / double) cannot have C linkage
// Particle tracks (def + 2Ch .. 88h): word +0Ah = type, 0 = constant (+4), 1 = linear keys, else cubic keys.
// Integral (AFFD20 linear / AFFCB0 cubic): a constant is constant * t, kept on the x87 stack unrounded by the exe -> X.
// X = float when the caller runs x87 at 24 bit (every x87 op of a chain rounds to 24 bits = a float op), double at 53 bit (a double op).
template <class X> inline X fcc_p2_integral(u32 track, float t) {
    const u16 type = M<u16>(track + 0xA);
    if (type == 0) return static_cast<X>(M<float>(track + 4)) * static_cast<X>(t);
    return fcc::ExeThis<float>(type == 1 ? 0xAFFD20u : 0xAFFCB0u, track, t);   // the exe stores the result as a float first
}
// Value (AFFA70 linear / AFFAE0 cubic): a constant is copied with movss (exact bits) -> bits.
inline u32 fcc_p2_value(u32 track, float t) {
    const u16 type = M<u16>(track + 0xA);
    if (type == 0) return M<u32>(track + 4);
    return fcc_p2_bits(fcc::ExeThis<float>(type == 1 ? 0xAFFA70u : 0xAFFAE0u, track, t));
}

// x87 NaN rule for a binary op whose result r the compiler made with SSE: when BOTH operands are NaN, SSE gives the first one,
// x87 the one with the larger significand (both come out quiet). One NaN or none: SSE and x87 agree, r is kept.
template <class X> X fcc_p2_nan2(X a, X b, X r) {
    if (a == a || b == b) return r;
    const auto mant = [](X v) {
        if constexpr (sizeof(X) == 4) { u32 w; memcpy(&w, &v, 4); return static_cast<unsigned long long>(w & 0x7FFFFFu); }
        else { unsigned long long w; memcpy(&w, &v, 8); return w & 0xFFFFFFFFFFFFFull; }
    };
    const X pick = mant(b) > mant(a) ? b : a;
    return pick + static_cast<X>(0);                                 // quiet, payload kept
}
// B0C8B0 thiscall ParticleState_AdvanceTextureFrame(p) -> st0 (today: effect's lifted l_b0c8b0 behind fx32 RunLift). Only when the type's
// byte +4Ch is set (else the exe returns with nothing on the x87 stack: naked entry fcc_b0c8b0 below; B09510 checks it before calling).
//   t = age +40h * 100 / life +44h (at most CE3D08 = 100); frame +30h = track 5Ch (integral) at t * life / 100 * +3Ch + +34h.
//   Looping type (+61h): result = frame step; when the fraction + step passes 1 the frame jumps to the next one (+38h) and the next one is a
//   random index of +50h..+54h (BD2FC0) plus its old fraction. Else +38h = frame + 1 (D7A210) and the result is the new frame.
//   The x87 chains (t, frame) run at the caller's precision: X = float (PC24) or double (PC53). Both are computed; the control word is read
//   (fnstcw, about 10 ns) only when they differ, which is rare. pc: 1 = PC24, 0 = PC53, -1 = not read yet.
template <class X> float fcc_p2_b0c_t(float age, float life) {      // age * 100 (D7A220) / life, kept in st0, stored as float
    const X a = static_cast<X>(age) * static_cast<X>(100.0);
    return static_cast<float>(fcc_p2_nan2(a, static_cast<X>(life), a / static_cast<X>(life)));
}
template <class X> float fcc_p2_b0c_frame(bool mul, float a, float b, float scale, float k, float base) {   // (a [* b]) * scale * k + base
    const X v = mul ? fcc_p2_nan2(static_cast<X>(a), static_cast<X>(b), static_cast<X>(a) * static_cast<X>(b)) : static_cast<X>(a);
    const X vs = fcc_p2_nan2(v, static_cast<X>(scale), v * static_cast<X>(scale));
    const X vsk = fcc_p2_nan2(vs, static_cast<X>(k), vs * static_cast<X>(k));
    return static_cast<float>(fcc_p2_nan2(vsk, static_cast<X>(base), vsk + static_cast<X>(base)));
}
__declspec(safebuffers) inline float fcc_b0c8b0_run(u32 p, int pc) {
    const auto pick = [&pc](float f, float d) {                      // float chain or double chain: same bits -> no cw read
        if (fcc_p2_bits(f) == fcc_p2_bits(d)) return f;
        if (pc < 0) pc = fcc_p2_pc24() ? 1 : 0;
        return pc == 1 ? f : d;
    };
    const u32 def = M<u32>(p + 0x64);
    const float life = M<float>(p + 0x44), age = M<float>(p + 0x40);
    float t = pick(fcc_p2_b0c_t<float>(age, life), fcc_p2_b0c_t<double>(age, life));
    if (t > 100.0f) t = M<float>(0xCE3D08);
    const float scale = life / 100.0f;                               // stored as float: float division is exact enough at both precisions
    const bool loop = M<u8>(def + 0x61) != 0;
    const u32 track = M<u32>(def + 0x5C);
    const u16 type = M<u16>(track + 0xA);
    const float prev = M<float>(p + 0x30);                           // read before the track (movss), as the exe
    const float a = type == 0 ? t : fcc::ExeThis<float>(type == 1 ? 0xAFFD20u : 0xAFFCB0u, track, t);
    const float b = M<float>(track + 4), k = M<float>(p + 0x3C), base = M<float>(p + 0x34);
    const float frame = pick(fcc_p2_b0c_frame<float>(type == 0, a, b, scale, k, base), fcc_p2_b0c_frame<double>(type == 0, a, b, scale, k, base));
    M<float>(p + 0x30) = frame;
    if (!loop) {
        M<float>(p + 0x38) = frame + 1.0f;                           // D7A210 (double 1.0)
        return M<float>(p + 0x30);
    }
    const float step = fcc_p2_nan2(frame, prev, frame - prev);
    const float frac = fcc_p2_fmod1(frame);
    const float reach = fcc_p2_nan2(frac, step, frac + step);
    if (reach > 1.0f) {
        const u32 next = M<u32>(p + 0x38);
        M<u32>(p + 0x30) = next;                                     // movss: exact bits
        const u32 type2 = M<u32>(p + 0x64);
        const u32 lo = M<u32>(type2 + 0x50), hi = M<u32>(type2 + 0x54);
        const u32 index = fcc::ExeThis<u32>(0xBD2FC0u, 0u) % (hi - lo + 1) + lo;
        M<float>(p + 0x38) = fcc_p2_fmod1(fcc_p2_f(next)) + static_cast<float>(static_cast<int>(index));
    }
    return step;
}
// B09510 thiscall ParticleSprite_EmitQuad(p, t, unused, camera, scale) ret 14h -> 1 when a quad was written, else 0.
//   self = particle type (def), p = particle (6Ch bytes), t = life time in per cent, camera = view object (+10h axis), scale = projection factor.
//   1. faded (state +24h below 0.004) -> 0; bsp_hybrid cave 122F430: no quad left in the stream (+1CCh / +1B8h <= 0) -> 0.
//   2. moves p (+0..8): velocity track 2Ch along +18h, camera track 30h along the camera axis * +48h, global track 34h along E13028 * +4Ch,
//      optional track 48h along +24h, then + the drift +0Ch; rotation = track 84h (degrees) * +54h * life + +50h.
//   3. byte def+4Ch: B0C8B0 advances the texture frame (result dropped).
//   4. alpha = +5Ch * track 38h * opacity, size = +58h * track 88h; screen ratio = size * scale / view depth (B6FCB0 + 4142E0), fade =
//      (1 - ratio)^2 (the exe's fyl2x / f2xm1 power with exponent CE3958 = 2.0); alpha * fade below 0.007 -> 0 (not for the alternate stream).
//   5. colour tracks 3Ch/40h/44h; an attached light (+60h) gets position (+ the stream's offset +120h when +1B0h), colour (4B62E0), size (+1F8h).
//   6. 4 vertices of 38h bytes at the stream cursor: position, corner angle, BGRA, 1 1 1, frame mix, two atlas UV pairs, size, rotation,
//      0, blend flag; cursor += E0h, quads left -= 1.
template <class X> __declspec(safebuffers) u32 fcc_b09510_run(u32 self, u32 p, u32 tbits, u32 camera, u32 scalebits) {
    const auto x = [](float v) { return static_cast<X>(v); };
    const u32 state = M<u32>(p + 0x68);
    const float opacity = M<float>(state + 0x24);
    if (0.004f > opacity) return 0;                                  // CEC178
    const u32 stream = M<u32>(state + 8);
    const bool alt = M<u8>(M<u32>(p + 0x64) + 0x65) != 0;
    if (static_cast<int>(M<u32>(stream + (alt ? 0x1CC : 0x1B8))) <= 0) return 0;   // bsp_hybrid guard (cave 122F430)
    const u32 vertex = M<u32>(stream + (alt ? 0x1D0 : 0x1C0));
    const float t = fcc_p2_f(X87Copy(tbits));                        // the exe hands t to the tracks through fld / fstp
    const float life = static_cast<float>(x(M<float>(p + 0x44)) / static_cast<X>(100.0));   // D7A220

    // rotation (track 84h, degrees -> radians by the double D5DAF8, a float value)
    const X turn = fcc_p2_integral<X>(M<u32>(self + 0x84), t) * static_cast<X>(0.017453288659453392);
    const float rotation = static_cast<float>(x(M<float>(p + 0x54)) * turn * x(life) + x(M<float>(p + 0x50)));

    // velocity along +18h
    const float velocity = static_cast<float>(fcc_p2_integral<X>(M<u32>(self + 0x2C), t) * x(life));
    for (u32 k = 0; k < 12; k += 4) M<float>(p + k) = static_cast<float>(x(M<float>(p + 0x18 + k)) * x(velocity));

    // along the camera axis (camera +10h) * +48h
    const float along = static_cast<float>(fcc_p2_integral<X>(M<u32>(self + 0x30), t));
    float axis[3];
    for (u32 k = 0; k < 3; ++k) {
        const float a = static_cast<float>(x(along) * x(M<float>(camera + 0x10 + 4 * k)));
        axis[k] = static_cast<float>(x(a) * x(life));
    }
    const float spread = M<float>(p + 0x48);
    float step[3];
    for (u32 k = 0; k < 3; ++k) step[k] = static_cast<float>(x(axis[k]) * x(spread));
    for (u32 k = 0; k < 3; ++k) M<float>(p + 4 * k) = M<float>(p + 4 * k) + step[k];

    // along the global direction E13028 (exe data) * +4Ch
    const float global = static_cast<float>(fcc_p2_integral<X>(M<u32>(self + 0x34), t) * x(life) * x(M<float>(p + 0x4C)));
    for (u32 k = 0; k < 3; ++k) step[k] = static_cast<float>(x(global) * x(M<float>(0xE13028 + 4 * k)));
    for (u32 k = 0; k < 3; ++k) M<float>(p + 4 * k) = M<float>(p + 4 * k) + step[k];

    // optional track 48h along +24h
    if (const u32 track = M<u32>(self + 0x48)) {
        const float extra = static_cast<float>(fcc_p2_integral<X>(track, t) * x(life));
        for (u32 k = 0; k < 3; ++k) step[k] = static_cast<float>(x(extra) * x(M<float>(p + 0x24 + 4 * k)));
        for (u32 k = 0; k < 3; ++k) M<float>(p + 4 * k) = M<float>(p + 4 * k) + step[k];
    }
    for (u32 k = 0; k < 3; ++k) M<float>(p + 4 * k) = M<float>(p + 4 * k) + M<float>(p + 0xC + 4 * k);   // drift

    if (M<u8>(self + 0x4C) && M<u8>(M<u32>(p + 0x64) + 0x4C)) (void)fcc_b0c8b0_run(p, sizeof(X) == 4 ? 1 : 0);   // texture frame (our body, direct); the exe drops its st0

    const float alpha = static_cast<float>(x(M<float>(p + 0x5C)) * x(fcc_p2_f(fcc_p2_value(M<u32>(self + 0x38), t))) * x(opacity));
    const u32 blend = M<u32>(self + 0x7C);
    const float size = static_cast<float>(x(M<float>(p + 0x58)) * x(fcc_p2_f(fcc_p2_value(M<u32>(self + 0x88), t))));

    // screen ratio: size * scale / depth of p in view space (the exe hands 4142E0 a copy of the view matrix)
    const u32 matrix = fcc::ExeThis<u32>(0xB6FCB0u, M<u32>(M<u32>(0xF8C274) + 0x1C));
    const X sized = x(size) * x(fcc_p2_f(scalebits));                // kept as a double by the exe, after the x87 rounding
    u32 copy[16];
    memcpy(copy, reinterpret_cast<const void*>(static_cast<uintptr_t>(matrix)), 64);
    float view[4];
    const u32 point = fcc::ExeThis<u32>(0x4142E0u, p, A(view), A(copy));
    float ratio = static_cast<float>(sized / x(M<float>(point + 8)));
    if (0.0f > ratio) ratio = 0.0f;
    else if (ratio > 1.0f) ratio = 1.0f;                             // D7A24C; NaN stays
    float base = static_cast<float>(static_cast<X>(1) - x(ratio));
    float fade = 0.0f;
    if (base != 0.0f) {                                              // 0 -> 0; NaN goes on like the exe
        if (0.0f > base) base = -0.0f - base;                        // D7A208
        fade = fcc_p2_pow(base);
    }
    if (!M<u8>(M<u32>(p + 0x64) + 0x65) && static_cast<X>(0.007000000216066837) > x(fade) * x(alpha)) return 0;   // D5E028 (a float value)

    const float alpha255 = static_cast<float>(x(alpha) * static_cast<X>(255.0));
    const u32 red = fcc_p2_value(M<u32>(self + 0x3C), t), green = fcc_p2_value(M<u32>(self + 0x40), t), blue = fcc_p2_value(M<u32>(self + 0x44), t);

    if (const u32 light = M<u32>(p + 0x60)) {
        if (M<u8>(stream + 0x1B0)) {                                 // the stream is moved: light position + its offset
            if (!(M<u8>(stream + 0x5C) & 2)) fcc::ExeThis<u32>(0xB6DB70u, stream);
            float at[3];
            for (u32 k = 0; k < 3; ++k) at[k] = M<float>(p + 4 * k) + fcc_p2_f(X87Copy(M<u32>(stream + 0x120 + 4 * k)));
            const u32 dst = M<u32>(p + 0x60) + 0x1EC;
            for (u32 k = 0; k < 3; ++k) M<float>(dst + 4 * k) = at[k];
        } else {
            for (u32 k = 0; k < 3; ++k) M<u32>(light + 0x1EC + 4 * k) = X87Copy(M<u32>(p + 4 * k));
        }
        u32 colour[4] = {red, green, blue, 0x3F800000u};
        fcc::ExeThis<u32>(0x4B62E0u, M<u32>(p + 0x60), A(colour));
        M<float>(M<u32>(p + 0x60) + 0x1F8) = size > 0.01f ? size : 0.01f;   // D7A238
    }

    // BGRA: channels * alpha * 255, clamped to 0..255, truncated (cvttss2si: NaN -> 0); blend 1 -> alpha byte 1
    const auto channel = [](float v) -> u32 {
        if (0.0f > v) return 0;
        if (v > 255.0f) return 255;
        return static_cast<u32>(_mm_cvtt_ss2si(_mm_set_ss(v))) & 0xFF;
    };
    const float r = static_cast<float>(x(fcc_p2_f(red)) * x(alpha255));
    const float g = static_cast<float>(x(fcc_p2_f(green)) * x(alpha255));
    const float b = static_cast<float>(x(fcc_p2_f(blue)) * x(alpha255));
    const u32 colour = channel(b) | channel(g) << 8 | channel(r) << 16 | (blend == 1 ? 1u : channel(alpha255)) << 24;

    // atlas frames: floor (exact) then the exe's _ftol2, B06A90 wraps / clamps the index; mix = fmod(frame, 1)
    const float frame = fcc_p2_f(X87Copy(M<u32>(p + 0x30)));
    const u32 first = fcc::ExeThis<u32>(0xB06A90u, self, fcc_p2_ftol(static_cast<float>(floor(static_cast<double>(frame)))));
    const u32 second = fcc::ExeThis<u32>(0xB06A90u, self, fcc_p2_ftol(static_cast<float>(floor(static_cast<double>(M<float>(p + 0x38))))));
    const float mix = fcc_p2_fmod1(frame);

    const u32 atlas = M<u32>(self + 0x68);
    const u32 uv1 = atlas + first * 28, uv2 = atlas + second * 28;
    const X rot = rotation, pi = static_cast<X>(3.1415927410125732), quarter = static_cast<X>(0.7853981852531433), half = static_cast<X>(1.5707963705062866);   // CE3D28 CEDCD0 CE3830 (float values)
    const float angle[4] = {static_cast<float>(rot - pi + quarter), static_cast<float>(rot - half + quarter), static_cast<float>(half + rot + quarter),
                            static_cast<float>(quarter + rot)};
    static const u8 kU[4] = {0x10, 0x14, 0x10, 0x14}, kV[4] = {0x16, 0x16, 0x12, 0x12};
    const u16 flag = blend == 1 ? 0x3C00 : 0;
    for (u32 i = 0; i < 4; ++i) {
        const u32 v = vertex + 0x38 * i;
        for (u32 k = 0; k < 3; ++k) M<u32>(v + 4 * k) = X87Copy(M<u32>(p + 4 * k));
        M<float>(v + 0xC) = angle[i];
        M<u32>(v + 0x10) = colour;
        M<u32>(v + 0x14) = 0x3F800000u; M<u32>(v + 0x18) = 0x3F800000u; M<u32>(v + 0x1C) = 0x3F800000u;   // D7A24C
        M<float>(v + 0x20) = mix;
        M<u16>(v + 0x24) = M<u16>(uv1 + kU[i]); M<u16>(v + 0x26) = M<u16>(uv1 + kV[i]);
        M<u16>(v + 0x28) = M<u16>(uv2 + kU[i]); M<u16>(v + 0x2A) = M<u16>(uv2 + kV[i]);
        M<float>(v + 0x2C) = size;
        M<float>(v + 0x30) = rotation;
        M<u16>(v + 0x34) = 0;
        M<u16>(v + 0x36) = flag;
    }
    if (M<u8>(M<u32>(p + 0x64) + 0x65)) { M<u32>(stream + 0x1D0) += 0xE0; M<u32>(stream + 0x1CC) -= 1; }
    else { M<u32>(stream + 0x1C0) += 0xE0; M<u32>(stream + 0x1B8) -= 1; }
    return 1;
}
}  // extern "C++"
float __fastcall fcc_b0c8b0_body(u32 p, u32) { return fcc_b0c8b0_run(p, -1); }
__declspec(naked) void fcc_b0c8b0() {                                // the exe's first test: type byte +4Ch clear -> return, x87 stack untouched
    __asm {
        push eax
        mov eax, dword ptr [ecx + 64h]
        cmp byte ptr [eax + 4Ch], 0
        pop eax                                                     // flags kept; eax as the exe leaves it
        je nothing
        jmp fcc_b0c8b0_body
    nothing:
        mov ecx, dword ptr [ecx + 64h]                              // the exe leaves ecx = type
        ret
    }
}
// mode 2 (entry loads fres as st0, so only for callers that checked the byte, as all three exe callers do: B06D74 B08342 B09875): the exe's
// code once; checked: the frame +30h written and, for a type without looping, +38h = +30h + 1 and the result = +30h.
void fcc_check_b0c8b0(fcc::Frame& f) {
    const u32 p = f.ecx;
    const bool on = M<u8>(M<u32>(p + 0x64) + 0x4C) != 0, loop = on && M<u8>(M<u32>(p + 0x64) + 0x61) != 0;
    f.fres = on ? reinterpret_cast<float(__fastcall*)(u32, u32)>(static_cast<uintptr_t>(fcc_orig[fcc::FCC_B0C8B0]))(f.ecx, f.edx) : 0.0f;
    if (!on || loop) { f.ok = true; return; }
    const float frame = M<float>(p + 0x30), next = M<float>(p + 0x38);
    f.ok = (fcc_p2_bits(f.fres) == fcc_p2_bits(frame) || (f.fres != f.fres && frame != frame)) &&
           (fcc_p2_bits(next) == fcc_p2_bits(frame + 1.0f) || (next != next && frame != frame));
}
u32 __fastcall fcc_b09510(u32 self, u32, u32 p, u32 tbits, u32, u32 camera, u32 scalebits) {
    return fcc_p2_pc24() ? fcc_b09510_run<float>(self, p, tbits, camera, scalebits) : fcc_b09510_run<double>(self, p, tbits, camera, scalebits);
}
// mode 2: the exe's code runs once (its children have side effects); checked: result 0 / 1 and the stream's cursor / count moved by one quad
// exactly when a quad was written (alternate stream byte read before, as the exe re-reads it at the end).
void fcc_check_b09510(fcc::Frame& f) {
    const u32 p = f.a[0];
    const u32 stream = M<u32>(M<u32>(p + 0x68) + 8);
    const u32 c0 = M<u32>(stream + 0x1C0), n0 = M<u32>(stream + 0x1B8), c1 = M<u32>(stream + 0x1D0), n1 = M<u32>(stream + 0x1CC);
    f.eax = fcc::OldThis<u32>(fcc::FCC_B09510, f.ecx, f.edx, f.a[0], f.a[1], f.a[2], f.a[3], f.a[4]);
    const bool alt = M<u8>(M<u32>(p + 0x64) + 0x65) != 0;
    const u32 dc0 = M<u32>(stream + 0x1C0) - c0, dn0 = n0 - M<u32>(stream + 0x1B8), dc1 = M<u32>(stream + 0x1D0) - c1, dn1 = n1 - M<u32>(stream + 0x1CC);
    if (f.eax == 1) f.ok = alt ? (dc1 == 0xE0 && dn1 == 1 && dc0 == 0 && dn0 == 0) : (dc0 == 0xE0 && dn0 == 1 && dc1 == 0 && dn1 == 0);
    else f.ok = f.eax == 0 && dc0 == 0 && dn0 == 0 && dc1 == 0 && dn1 == 0;
}

// 867D00 thiscall Effect_AdvanceTransform(dt, unused) ret 8 (today: effect's hand port fx::f_867d00 behind fx32_hh, PcScope + Env calls).
//   +80h += dt; a parent node +8Ch: not detached (+44h) -> world matrix of +D0h * node +F0h (413920) handed to the transform +110h (slot 34h),
//   detached -> 42D9A0 / 867B10, byte +9 = 1. With +28h or +2Ch: the step timer +48h + dt passes +4Ch -> old position +30h = +3Ch,
//   +3Ch = the transform's world position (+120h); after 2 updates (+88h > 1) and dt > 0: velocity +5Ch = delta / time (+28h), delta +68h (+2Ch);
//   timer = 0. All float ops are single ops on two floats (same at PC24 / PC53); the timer compare uses the caller's precision like the exe.
//   Bodies with local arrays are safebuffers: no /GS cookie (the arrays are written only by the exe's own children with fixed sizes).
__declspec(safebuffers) void __fastcall fcc_867d00(u32 s, u32, u32 dtbits, u32) {
    if (M<u8>(s + 0xA)) fcc::ExeThis<u32>(0x866F50u, s);
    const float dt = fcc_p2_f(dtbits);
    M<float>(s + 0x80) = dt + M<float>(s + 0x80);
    if (M<u32>(s + 0x8C)) {
        const u32 node = M<u32>(s + 0x8C);
        if (!M<u8>(node + 0x44)) {
            if (!(M<u8>(node + 0x5C) & 2)) fcc::ExeThis<u32>(0xB6DB70u, node);
            const u32 table = M<u32>(M<u32>(s + 0x110));         // read before 413920, as the exe
            u32 world[16];
            const u32 m = fcc::ExeThis<u32>(0x413920u, s + 0xD0, A(world), node + 0xF0);
            reinterpret_cast<void(__fastcall*)(u32, u32, u32)>(static_cast<uintptr_t>(M<u32>(table + 0x34)))(M<u32>(s + 0x110), 0, m);
        } else {
            fcc::ExeThis<u32>(0x42D9A0u, s + 0x8C, 0u);
            fcc::ExeThis<u32>(0x867B10u, s);
            M<u8>(s + 9) = 1;
        }
    }
    if (!M<u32>(s + 0x28) && !M<u32>(s + 0x2C)) return;
    const float timer = M<float>(s + 0x48), limit = M<float>(s + 0x4C);
    bool due = static_cast<double>(timer) + dt > limit;               // x87 sum, not stored before the compare: PC53 = the double sum,
    if ((timer + dt > limit) != due) due = fcc_p2_pc24() ? !due : due;   // PC24 = the float sum (they differ only at the edge)
    if (!due) {
        M<float>(s + 0x48) = timer + dt;
        return;
    }
    for (u32 k = 0; k < 12; k += 4) M<u32>(s + 0x30 + k) = X87Copy(M<u32>(s + 0x3C + k));
    const u32 tr = M<u32>(s + 0x110);
    if (!(M<u8>(tr + 0x5C) & 2)) fcc::ExeThis<u32>(0xB6DB70u, tr);
    u32 now[3];
    for (u32 k = 0; k < 3; ++k) now[k] = M<u32>(tr + 0x120 + 4 * k);   // movss: exact bits
    for (u32 k = 0; k < 3; ++k) M<u32>(s + 0x3C + 4 * k) = now[k];
    if (static_cast<int>(M<u32>(s + 0x88)) > 1 && dt > 0.0f) {
        if (M<u32>(s + 0x28)) {
            float delta[3];
            for (u32 k = 0; k < 12; k += 4) delta[k / 4] = M<float>(s + 0x3C + k) - M<float>(s + 0x30 + k);
            const float time = M<float>(s + 0x48) + dt;
            float speed[3];
            for (u32 k = 0; k < 3; ++k) speed[k] = delta[k] / time;
            for (u32 k = 0; k < 3; ++k) M<float>(s + 0x5C + 4 * k) = speed[k];
        }
        if (M<u32>(s + 0x2C)) {
            float delta[3];
            for (u32 k = 0; k < 12; k += 4) delta[k / 4] = M<float>(s + 0x3C + k) - M<float>(s + 0x30 + k);
            for (u32 k = 0; k < 3; ++k) M<float>(s + 0x68 + 4 * k) = delta[k];
        }
    }
    M<u32>(s + 0x48) = 0;
}
// mode 2: the exe's code once; checked: +80h = dt + old (when +0Ah is clear: 866F50 not called) and the timer is 0 or old + dt
void fcc_check_867d00(fcc::Frame& f) {
    const u32 s = f.ecx;
    const bool plain = M<u8>(s + 0xA) == 0;
    const float dt = fcc_p2_f(f.a[0]), old80 = M<float>(s + 0x80), old48 = M<float>(s + 0x48);
    const bool timed = M<u32>(s + 0x28) || M<u32>(s + 0x2C);
    f.eax = fcc::OldThis<u32>(fcc::FCC_867D00, f.ecx, f.edx, f.a[0], f.a[1]);
    const float want80 = dt + old80, want48 = old48 + dt;
    const u32 got80 = M<u32>(s + 0x80), got48 = M<u32>(s + 0x48);
    f.ok = !plain || got80 == fcc_p2_bits(want80) || (want80 != want80 && fcc_p2_f(got80) != fcc_p2_f(got80));
    if (timed && plain) f.ok = f.ok && (got48 == 0 || got48 == fcc_p2_bits(want48) || (want48 != want48 && fcc_p2_f(got48) != fcc_p2_f(got48)));
}

// 867790 thiscall Effect_UpdateChildren(dt, word) ret 8 (today: effect's hand port fx::f_867790 behind fx32_hh). The exe's SEH frame (try level
// around the child reference) is not kept, as in the hand port: no C++ exception crosses this function in the game.
//   Child slots +0Ch (count +10h), sources = (+84h)->+8: a live child that is not done (state +18h 1 / 4) gets slot 28h(dt, word); a finished one
//   (byte +0Ch -> slot 8) is stopped (slot 30h), moved to the dying list +18h (867320) and released. An empty slot asks its source (slot 8, or
//   byte +10h clear and +14h == the update count +88h) for a new child (slot 18h). Then every dying child gets slot 28h; done ones (slot 8) are
//   erased (867210). dt > 0 -> +88h += 1. References: InterlockedIncrement / Decrement through the import slots CE221C / CE2220, 0 -> slot 0.
inline void fcc_p2_release(u32 obj) {
    if (reinterpret_cast<long(__stdcall*)(u32)>(static_cast<uintptr_t>(M<u32>(0xCE2220)))(obj + 4) == 0)
        reinterpret_cast<void(__fastcall*)(u32, u32)>(static_cast<uintptr_t>(M<u32>(M<u32>(obj))))(obj, 0);
}
__declspec(safebuffers) void __fastcall fcc_867790(u32 self, u32, u32 dtbits, u32 word) {
    const u32 dt = X87Copy(dtbits);                                  // handed on through fld / fstp
    u32 source = M<u32>(M<u32>(self + 0x84) + 8);
    u32 slot = M<u32>(self + 0xC);
    const u32 end = slot + M<u32>(self + 0x10) * 4;
    for (u32 k = 0; slot != end; slot += 4, source += 4, k += 4) {
        if (const u32 c = M<u32>(slot)) {
            if (M<u32>(c + 0x18) != 1 && M<u32>(c + 0x18) != 4) fcc::VCall<u32>(c, 0x28, dt, word);
            bool finished = true;
            if (M<u8>(M<u32>(slot) + 0xC)) finished = static_cast<u8>(fcc::VCall<u32>(M<u32>(slot), 8)) != 0;
            if (finished) {
                const u32 child = M<u32>(slot);
                if (M<u8>(child + 0xC)) {
                    const u32 stop = M<u32>(M<u32>(child) + 0x30);
                    M<u8>(child + 0xC) = 0;
                    reinterpret_cast<void(__fastcall*)(u32, u32)>(static_cast<uintptr_t>(stop))(child, 0);
                }
                fcc::ExeThis<u32>(0x867320u, self + 0x18, slot);
                if (const u32 o = M<u32>(slot)) {
                    fcc_p2_release(o);
                    M<u32>(slot) = 0;
                }
                M<u32>(slot) = 0;
            }
        }
        if (M<u32>(slot) || M<u8>(self + 8)) continue;
        if (!static_cast<u8>(fcc::VCall<u32>(M<u32>(source), 8))) {
            const u32 src = M<u32>(source);
            if (M<u8>(src + 0x10) || M<u32>(src + 0x14) != M<u32>(self + 0x88)) continue;
        }
        const u32 child = fcc::VCall<u32>(M<u32>(source), 0x18, self);
        const u32 cell = M<u32>(self + 0xC) + k;
        const u32 old = M<u32>(cell);
        if (old != child) {
            M<u32>(cell) = child;
            if (child) reinterpret_cast<long(__stdcall*)(u32)>(static_cast<uintptr_t>(M<u32>(0xCE221C)))(child + 4);
            if (old) fcc_p2_release(old);
        }
        if (child) fcc_p2_release(child);
    }
    const u32 dying = self + 0x18;
    u32 it = M<u32>(dying);
    u32 stop = it + M<u32>(dying + 4) * 4;
    u32 at = it;                                                     // the exe keeps its iterator in memory too: erase gets its address
    while (it != stop) {
        fcc::VCall<u32>(M<u32>(it), 0x28, dt, word);
        if (static_cast<u8>(fcc::VCall<u32>(M<u32>(it), 8))) {
            fcc::ExeThis<u32>(0x867210u, dying, A(&at));
        } else {
            it += 4;
            at = it;
        }
        stop = M<u32>(dying) + M<u32>(dying + 4) * 4;
    }
    if (fcc_p2_f(dtbits) > M<float>(0xD7A218)) M<u32>(self + 0x88) += 1;   // comiss on the argument's own bits
}
void fcc_check_867790(fcc::Frame& f) {                               // effects through children: the exe's code once
    f.eax = fcc::OldThis<u32>(fcc::FCC_867790, f.ecx, f.edx, f.a[0], f.a[1]);
    f.ok = true;
}
}  // extern "C"
