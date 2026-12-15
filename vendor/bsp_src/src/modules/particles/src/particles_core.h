#pragma once
#include "guns_env.h"
#include <algorithm>
#if defined(_M_IX86) && (!defined(_M_IX86_FP) || _M_IX86_FP < 2)
#error "curve_x87 needs SSE2 doubles (/arch:SSE2): x87 double ops would round at the game's precision"
#endif
namespace guns {
// Inclusive signed frame interval. The wrapped path uses x86 signed remainder.
template<class E> u32 frame_index(E& e, u32 self, u32 frame) {
    u32 lo = e.r32(self + 0x50), hi = e.r32(self + 0x54);
    if (e.r8(self + 0x62)) {
        i32 count = i32(hi - lo + 1);
        return count > 0 ? lo + i32(frame - lo) % count : lo;
    }
    return i32(frame) < i32(lo) ? lo : i32(frame) > i32(hi) ? hi : frame;
}

template<int Fn, class E> float curve(E& e, u32 self, float t) {
    constexpr bool cubic = Fn == 3 || Fn == 5;
    u32 key = e.r32(self + 4);
    while (t > e.rf(key + 4)) key += cubic ? 28 : 20;
    float origin = e.rf(key);
    if constexpr (Fn == 4 || Fn == 5)
        if (t == origin) return e.rf(key + 8);
    float x = t - origin;
    // Coefficients start at +0x0c. The integral tracks carry a separate constant.
    float v = e.rf(key + 12) * x;
    if constexpr (Fn == 2)
        return (v * 0.5f + e.rf(key + 8)) * x + e.rf(key + 16);
    if constexpr (Fn == 3) {
        v = v * 0.25f + e.rf(key + 16) * (1.0f / 3.0f);
        v = v * x + e.rf(key + 20) * 0.5f;
        v = v * x + e.rf(key + 24);
        return v * x + e.rf(key + 8);
    }
    if constexpr (Fn == 4) return v + e.rf(key + 8);
    v = v + e.rf(key + 16);
    v = v * x + e.rf(key + 20);
    return v * x + e.rf(key + 24);
}

// review_b15b16_regs (09/12): tracks 2..5 as the x87 runs them, for PC24 and PC53 (in game both: worker threads are
// PC53). Every x87 op rounds to the control word's precision with the 15-bit exponent; only fstp dword makes a float
// (0xAFFD20 / 0xAFFCB0 / 0xAFFA70 / 0xAFFAE0 store x = t - origin and the result). curve<Fn> above rounds every step to
// float: differs from the exe at PC53 (11-36 % of calls in game) and on denormals. Used by hook\fxshadow.cpp.
template<bool Pc53> double x87_round(double v) {
    if constexpr (Pc53) return v;
    else {
        uint64_t b; std::memcpy(&b, &v, 8);
        const uint64_t ex = (b >> 52) & 0x7FF;
        if (ex == 0 || ex == 0x7FF) return v;              // 0, inf, NaN
        b += 0x0FFFFFFFull + ((b >> 29) & 1);              // round to nearest even at 24 bits
        b &= ~0x1FFFFFFFull;
        std::memcpy(&v, &b, 8);
        return v;
    }
}
template<int Fn, bool Pc53, class E> float curve_x87(E& e, u32 self, float t) {
    constexpr bool cubic = Fn == 3 || Fn == 5;
    const auto r = [](double v) { return x87_round<Pc53>(v); };
    u32 key = e.r32(self + 4);
    while (t > e.rf(key + 4)) key += cubic ? 28 : 20;
    const float origin = e.rf(key);
    if constexpr (Fn == 4 || Fn == 5)
        if (t == origin) return e.rf(key + 8);
    const double x = float(r(double(t) - double(origin)));
    double v = r(double(e.rf(key + 12)) * x);
    if constexpr (Fn == 2) {
        v = r(r(v * 0.5) + double(e.rf(key + 8)));
        return float(r(r(v * x) + double(e.rf(key + 16))));
    } else if constexpr (Fn == 3) {                         // qwords 0xD7A348 = 0.25, 0xCF1450 = double(1.0f / 3.0f)
        v = r(r(v * 0.25) + r(double(e.rf(key + 16)) * double(1.0f / 3.0f)));
        v = r(r(v * x) + r(double(e.rf(key + 20)) * 0.5));
        v = r(r(v * x) + double(e.rf(key + 24)));
        return float(r(r(v * x) + double(e.rf(key + 8))));
    } else if constexpr (Fn == 4) {
        return float(r(v + double(e.rf(key + 8))));
    } else {
        v = r(v + double(e.rf(key + 16)));
        v = r(r(v * x) + double(e.rf(key + 20)));
        return float(r(r(v * x) + double(e.rf(key + 24))));
    }
}

template<class E> u32 normalize(E& e, u32 dst, u32 src) {
    float x = e.rf(src), y = e.rf(src + 4), z = e.rf(src + 8);
    float len = std::sqrt((x*x + y*y) + z*z);
    float scale = len > 0 ? 1.0f / len : 0.0f;
    for (int i = 0; i < 12; i += 4) e.wf(dst+i, e.rf(src+i) * scale);
    return dst;
}

// These two CRT helpers take operands on the x87 stack. Expose those operands
// as bit patterns to the harness and restore the register ABI in the x86 thunk.
inline float remainder_stub(HarnessEnv& e, float x) {
    return call_f(e, 0xbf857a, 0, {bitsf(1.0f), bitsf(x)});
}
inline u32 truncate_stub(HarnessEnv& e, float x) {
    return call_i(e, 0xbf7420, 0, {bitsf(x)});
}
#if defined(_M_IX86)
// FIX HARPOON 10/12: giu XMM0-7 qua call exe (0xBF857A fmod, 0xBF7420 ftol nhanh SSE2 dung XMM0); MSVC khong biet
// "call eax" trong __asm pha XMM -> advance_frame de xmm0/xmm2 song qua loi goi (quet bsp_ultra 3B654136).
inline float remainder_stub(Game32Env&, float x) {
    float result;
    __asm {
            sub esp, 128
            movups xmmword ptr [esp], xmm0
            movups xmmword ptr [esp + 16], xmm1
            movups xmmword ptr [esp + 32], xmm2
            movups xmmword ptr [esp + 48], xmm3
            movups xmmword ptr [esp + 64], xmm4
            movups xmmword ptr [esp + 80], xmm5
            movups xmmword ptr [esp + 96], xmm6
            movups xmmword ptr [esp + 112], xmm7
            fld x
            fld1
            mov eax, 0xbf857a
            call eax
            fstp result
            movups xmm0, xmmword ptr [esp]
            movups xmm1, xmmword ptr [esp + 16]
            movups xmm2, xmmword ptr [esp + 32]
            movups xmm3, xmmword ptr [esp + 48]
            movups xmm4, xmmword ptr [esp + 64]
            movups xmm5, xmmword ptr [esp + 80]
            movups xmm6, xmmword ptr [esp + 96]
            movups xmm7, xmmword ptr [esp + 112]
            add esp, 128
    }
    return result;
}
inline u32 truncate_stub(Game32Env&, float x) {
    u32 result;
    __asm {
            sub esp, 128
            movups xmmword ptr [esp], xmm0
            movups xmmword ptr [esp + 16], xmm1
            movups xmmword ptr [esp + 32], xmm2
            movups xmmword ptr [esp + 48], xmm3
            movups xmmword ptr [esp + 64], xmm4
            movups xmmword ptr [esp + 80], xmm5
            movups xmmword ptr [esp + 96], xmm6
            movups xmmword ptr [esp + 112], xmm7
            fld x
            mov eax, 0xbf7420
            call eax
            mov result, eax
            movups xmm0, xmmword ptr [esp]
            movups xmm1, xmmword ptr [esp + 16]
            movups xmm2, xmmword ptr [esp + 32]
            movups xmm3, xmmword ptr [esp + 48]
            movups xmm4, xmmword ptr [esp + 64]
            movups xmm5, xmmword ptr [esp + 80]
            movups xmm6, xmmword ptr [esp + 96]
            movups xmm7, xmmword ptr [esp + 112]
            add esp, 128
    }
    return result;
}
#endif

template<class E> float advance_frame(E& e, u32 p) {
    u32 def = e.r32(p + 0x64);
    if (!e.r8(def + 0x4c)) return 0.0f; /* no x87 result on the disabled path */
    float life = e.rf(p + 0x44);
    float t = (e.rf(p + 0x40) * 100.0f) / life;
    if (t > 100.0f) t = 100.0f;
    u32 c = e.r32(def + 0x5c);
    u16 type = e.r16(c + 10);
    float v = type == 0 ? t * e.rf(c + 4) :
              type == 1 ? curve<2>(e,c,t) : curve<3>(e,c,t);
    float next = ((v * (life / 100.0f)) * e.rf(p + 0x3c)) + e.rf(p + 0x34);
    float previous = e.rf(p + 0x30);
    e.wf(p + 0x30, next);
    if (!e.r8(def + 0x61)) {
        e.wf(p + 0x38, next + 1.0f);
        return next;
    }
    if (remainder_stub(e, next) + (next - previous) > 1.0f) {
        float current = e.rf(p + 0x38);
        e.wf(p + 0x30, current);
        u32 lo = e.r32(def + 0x50), count = e.r32(def + 0x54) - lo + 1;
        u32 index = lo + call_i(e, 0xbd2fc0, 0, {}) % count;
        e.wf(p + 0x38, remainder_stub(e, current) + float(i32(index)));
    }
    return next - previous;
}

template<bool Integral, class E>
float sample(E& e, u32 track, float t) {
    switch (e.r16(track + 10)) {
    case 0: return Integral ? e.rf(track + 4) * t : e.rf(track + 4);
    case 1: return curve<Integral ? 2 : 4>(e, track, t);
    default: return curve<Integral ? 3 : 5>(e, track, t);
    }
}

template<bool Integral, class E>
void motion(E& e, u32 dst, u32 p, u32 def, float t, float life, u32 camera) {
    const float velocity = sample<Integral>(e, e.r32(def + 0x2c), t) * life;
    const float along_camera = sample<Integral>(e, e.r32(def + 0x30), t);
    const float along_global = (sample<Integral>(e, e.r32(def + 0x34), t) * life) * e.rf(p + 0x4c);
    for (u32 i = 0; i < 12; i += 4) {
        float v = velocity * e.rf(p + 0x18 + i);
        float offset = (along_camera * e.rf(camera + 0x10 + i)) * life;
        v += offset * e.rf(p + 0x48);
        v += along_global * e.rf(0xe13028 + i);
        e.wf(dst + i, v);
    }
}

template<class E>
u32 atlas_index(E& e, u32 def, float frame) {
    double value = frame;
    uint64_t words;
    std::memcpy(&words, &value, 8);
    float rounded = call_f(e, 0xbf85b0, 0, {u32(words), u32(words >> 32)});
    return frame_index(e, def, truncate_stub(e, rounded));
}

inline u32 color_byte(float value) {
    if (value > 255.0f) return 255;
    if (!(value > 0.0f)) return 0;
    return u32(value);
}

template<bool Sprite, class E>
u32 emit_quad(E& e, u32 def, const u32* args) {
    const u32 p = args[0], camera = args[3];
    const float t = fbits(args[1]);
    const u32 state = e.r32(p + 0x68);
    const float opacity_scale = e.rf(state + 0x24);
    if (opacity_scale < 0.004f) return 0;
    const u32 stream = e.r32(state + 8);
    const auto alternate = [&] { return e.r8(e.r32(p + 0x64) + 0x65) != 0; };
    u32 vertex = e.r32(stream + (alternate() ? 0x1d0 : 0x1c0));
    const float life = e.rf(p + 0x44) / 100.0f;
    auto value = [&](u32 field) { return sample<false>(e, e.r32(def + field), t); };
    auto integral = [&](u32 field) { return sample<true>(e, e.r32(def + field), t); };

    float rotation = 0;
    if constexpr (Sprite) {
        rotation = integral(0x84) * 0.017453288659453392f;
        rotation *= e.rf(p + 0x54);
        rotation = rotation * life + e.rf(p + 0x50);
    }
    motion<true>(e, p, p, def, t, life, camera);
    if constexpr (Sprite) {
        if (e.r32(def + 0x48)) {
            float extra = integral(0x48) * life;
            for (u32 i = 0; i < 12; i += 4)
                e.wf(p + i, e.rf(p + i) + extra * e.rf(p + 0x24 + i));
        }
    }
    for (u32 i = 0; i < 12; i += 4)
        e.wf(p + i, e.rf(p + i) + e.rf(p + 0x0c + i));
    if (e.r8(def + 0x4c)) advance_frame(e, p);

    float alpha = (e.rf(p + 0x5c) * value(0x38)) * opacity_scale;
    float angle[4]{}, horizontal[2]{}, vertical[2]{}, axis[3]{};
    const u32 blend = e.r32(def + 0x7c);
    if constexpr (Sprite) {
        const float size = e.rf(p + 0x58) * value(0x88);
        const u32 matrix = call_i(e, 0xb6fcb0, e.r32(e.r32(0xf8c274) + 0x1c), {});
        const u32 mark = e.local_mark(), copy = e.local(64), transformed = e.local(16);
        for (u32 i = 0; i < 64; i += 4) e.w32(copy + i, e.r32(matrix + i));
        const u32 point = call_i(e, 0x4142e0, p, {transformed, copy});
        float ratio = (size * fbits(args[4])) / e.rf(point + 8);
        e.local_release(mark);
        ratio = std::clamp(ratio, 0.0f, 1.0f);
        float base = 1.0f - ratio;
        float fade = base;
        if (base > 0.0f) {
            // fyl2x, frndint, f2xm1 and fscale, with PC24 rounding on fsub and fadd.
            double power = 2.0 * std::log2(double(base));
            double whole = std::nearbyint(power);
            float fraction = float(power - whole);
            float mantissa = float((std::exp2(double(fraction)) - 1.0) + 1.0);
            fade = std::scalbn(mantissa, int(whole));
        }
        if (!alternate() && alpha * fade < 0.007f) return 0;
        constexpr float pi = 3.1415927410125732f, half = pi / 2, quarter = pi / 4;
        angle[0] = (rotation - pi) + quarter;
        angle[1] = (rotation - half) + quarter;
        angle[2] = (half + rotation) + quarter;
        angle[3] = quarter + rotation;
        for (float& v : axis) v = 1.0f;
        horizontal[0] = horizontal[1] = size;
        vertical[0] = vertical[1] = rotation;
    } else if (alpha < 0.004f) return 0;

    alpha *= 255.0f;
    float rgb[3] = {value(0x3c), value(0x40), value(0x44)};
    if constexpr (Sprite) {
        u32 attached = e.r32(p + 0x60);
        if (attached) {
            bool translated = e.r8(stream + 0x1b0) != 0;
            if (translated && !(e.r8(stream + 0x5c) & 2)) {
                call_v(e, 0xb6db70, stream, {});
                attached = e.r32(p + 0x60);
            }
            for (u32 i = 0; i < 12; i += 4) {
                float position = e.rf(p + i);
                if (translated) position += e.rf(stream + 0x120 + i);
                e.wf(attached + 0x1ec + i, position);
            }
            const u32 mark = e.local_mark(), color = e.local(16);
            for (u32 i = 0; i < 3; ++i) e.wf(color + 4*i, rgb[i]);
            e.wf(color + 12, 1);
            call_v(e, 0x4b62e0, e.r32(p + 0x60), {color});
            e.local_release(mark);
            e.wf(e.r32(p + 0x60) + 0x1f8, horizontal[0] > 0.01f ? horizontal[0] : 0.01f);
        }
    } else {
        if (e.r8(def + 0x80)) {
            const u32 mark = e.local_mark(), direction = e.local(12), unit = e.local(12);
            motion<false>(e, direction, p, def, t, life, camera);
            normalize(e, unit, direction);
            for (int i = 0; i < 3; ++i) axis[i] = e.rf(unit + i*4);
            e.local_release(mark);
        } else {
            for (int i = 0; i < 3; ++i) axis[i] = e.rf(def + 0x94 + i*4);
        }
        horizontal[0] = e.rf(p + 0x58) * value(0x8c);
        vertical[0] = e.rf(p + 0x58) * value(0x90);
        switch (e.r32(def + 0xa0)) {
        case 0: horizontal[1] = -horizontal[0]; vertical[1] = -vertical[0]; break;
        case 1: horizontal[0] += horizontal[0]; vertical[1] = -vertical[0]; break;
        case 2: horizontal[1] = -horizontal[0] - horizontal[0]; horizontal[0] = 0;
                vertical[1] = -vertical[0]; break;
        }
    }

    const float current = e.rf(p + 0x30);
    const u32 first = atlas_index(e, def, current);
    const u32 second = atlas_index(e, def, e.rf(p + 0x38));
    const float mix = remainder_stub(e, current);
    const u32 atlas = e.r32(def + 0x68);
    const u32 color = color_byte(rgb[2] * alpha) | (color_byte(rgb[1] * alpha) << 8)
                    | (color_byte(rgb[0] * alpha) << 16) | ((blend == 1 ? 1 : color_byte(alpha)) << 24);
    // Stream layout: position, angle, BGRA, axis, frame mix, two UV pairs,
    // two corner parameters, and two binary16 flags.
    for (int i = 0; i < 4; ++i, vertex += 56) {
        for (u32 j = 0; j < 3; ++j) e.wf(vertex + 4*j, e.rf(p + 4*j));
        e.wf(vertex + 12, angle[i]);
        e.w32(vertex + 16, color);
        for (u32 j = 0; j < 3; ++j) e.wf(vertex + 20 + 4*j, axis[j]);
        e.wf(vertex + 32, mix);
        const u32 u = (i & 1) ? 20 : 16, v = ((i < 2) == Sprite) ? 22 : 18;
        e.w16(vertex + 36, e.r16(atlas + first*28 + u));
        e.w16(vertex + 38, e.r16(atlas + first*28 + v));
        e.w16(vertex + 40, e.r16(atlas + second*28 + u));
        e.w16(vertex + 42, e.r16(atlas + second*28 + v));
        e.wf(vertex + 44, horizontal[i/2]);
        e.wf(vertex + 48, vertical[i%2]);
        e.w16(vertex + 52, Sprite ? 0 : 0x3c00);
        e.w16(vertex + 54, blend == 1 ? 0x3c00 : 0);
    }
    const bool alt = alternate();
    const u32 cursor = stream + (alt ? 0x1d0 : 0x1c0), count = stream + (alt ? 0x1cc : 0x1b8);
    e.w32(cursor, e.r32(cursor) + 224);
    e.w32(count, e.r32(count) - 1);
    return 1;
}

template<class E> u32 particle_sprite_emit_b09510(E& e, u32 self, const u32* args) {
    return emit_quad<true>(e, self, args);
}
template<class E> u32 particle_axial_emit_b06b10(E& e, u32 self, const u32* args) {
    return emit_quad<false>(e, self, args);
}
} // namespace guns



