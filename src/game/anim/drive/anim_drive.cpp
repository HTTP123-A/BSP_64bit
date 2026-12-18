// B9 anim/actuator drive port (08/12/2026, job anim_drive). See anim_drive.h and README.md.
// Precision model: R = float reproduces x87 PC24 (each x87 op rounds to 24 bits), R = double reproduces PC53.
// A value is rounded to float with f() exactly where the asm does fstp/fst dword (or returns through xmm0).
// Comments give the asm order "a op b" as computed by the x87 stack (Intel operand order).
#include "anim_drive.h"
#include <math.h>

namespace ad {

uint8_t* Mem::trap() {
    static thread_local uint8_t scratch[64];   // the in-game shadow runs the port on several worker threads
    for (auto& b : scratch) b = 0;
    return scratch;
}

namespace {

inline float f(double v) { return static_cast<float>(v); }
inline float f(float v) { return v; }

// fimul / fiadd: exact int operand, one rounding to R.
template <class R> inline R fimul(R x, int32_t i) { return static_cast<R>(static_cast<double>(x) * static_cast<double>(i)); }
template <class R> inline R fiadd(R x, int32_t i) { return static_cast<R>(static_cast<double>(x) + static_cast<double>(i)); }

// _ftol 0xBF7420 (SSE2 path: fstp qword + cvttsd2si; x87 path fistp with RC = chop): truncation, 80000000h if invalid.
inline int32_t ftol(double v) {
    if (!(v > -2147483649.0 && v < 2147483648.0)) return INT32_MIN;
    return static_cast<int32_t>(v);
}

// ------------------------------------------------------------------------------------------------- actuator
// BSP_ActuatorChannel_Step 0x7DE1E0 thiscall(channel, dt) (same law as MOD\migrate\anim\actuator_core.cpp).
// channel: +1 target, +4 pos, +8 moving, +0Ch speed, +18h stamp; clock [0xF876A4].
template <class R> void channel_step(const Mem& m, uint32_t ch, float dt) {
    const float pos = m.at<float>(ch + 4);
    const uint8_t target = m.at<uint8_t>(ch + 1);
    if ((pos == 1.0f && target) || (pos == 0.0f && !target)) {
        m.at<uint8_t>(ch + 8) = 0;
        return;
    }
    m.at<uint8_t>(ch + 8) = 1;
    const float dir = target ? 1.0f : -1.0f;
    const float step = f(R(m.at<float>(ch + 0xC)) * dir * dt);     // fld speed; fmul dir; fmul dt; fstp
    float p = f(R(step) + pos);                                     // fld step; fadd pos; fstp [ch+4]
    if (0.0f > p) p = 0.0f;
    else if (p > 1.0f) p = 1.0f;
    m.at<float>(ch + 4) = p;
    m.at<float>(ch + 0x18) = m.at<float>(0xF876A4);
}

// 0x7DE3A0: block +28h gear, +44h wing fold, +60h bay door; +11h "something moving".
template <class R> void block_step(const Mem& m, uint32_t blk, float dt) {
    channel_step<R>(m, blk + 0x44, dt);
    // gear moves unless the wing fold is enabled (+0) and not yet at 1.0 (ucomiss/jp: NaN counts as "not at 1")
    if (!m.at<uint8_t>(blk + 0x44) || m.at<float>(blk + 0x48) == 1.0f) channel_step<R>(m, blk + 0x28, dt);
    // bay door moves unless the gear is enabled and not yet at 0.0
    if (!m.at<uint8_t>(blk + 0x28) || m.at<float>(blk + 0x2C) == 0.0f) channel_step<R>(m, blk + 0x60, dt);
    if (!m.at<uint8_t>(blk + 0x4C) && !m.at<uint8_t>(blk + 0x30) && !m.at<uint8_t>(blk + 0x68))
        m.at<uint8_t>(blk + 0x11) = 0;
}

// Force a channel (+off) of the block to target 1 at full position (0x7C6AE3.. / 0x7C6B7F..).
inline void force_open(const Mem& m, uint32_t c, uint32_t off) {
    if (!(m.at<uint8_t>(c + off + 1) == 1 && m.at<float>(c + off + 4) == 1.0f)) {   // jnp: skip only if ordered-equal
        m.at<float>(c + off + 4) = 1.0f;
        m.at<uint8_t>(c + off + 1) = 1;
        m.at<uint8_t>(c + off + 8) = 1;
    }
    if (m.at<uint8_t>(c + off + 8)) m.at<uint8_t>(c + 0x11) = 1;
}
inline void set_target(const Mem& m, uint32_t c, uint32_t off, uint8_t tgt) {
    if (m.at<uint8_t>(c + off + 1) != tgt) {
        m.at<uint8_t>(c + off + 1) = tgt;
        m.at<uint8_t>(c + off + 8) = 1;
    }
    if (m.at<uint8_t>(c + off + 8)) m.at<uint8_t>(c + 0x11) = 1;
}

// 0x7C6820 BSP_Plane_DriveActuatorChannels.
template <class R> void drive(const Mem& m, uint32_t p, float dt, const AdDriveHooks& h) {
    h.base_update(h.ctx, p, dt);                                                     // 0x956600
    if (const uint32_t e80 = m.at<uint32_t>(p + 0xE80)) h.e80_update(h.ctx, e80, dt); // 0x7E27B0
    if (!m.at<uint8_t>(p + 0xC0C)) {
        if (h.vcall_72c_38(h.ctx, p + 0x72C) || m.at<int32_t>(p + 0x900) == 6) m.at<uint8_t>(p + 0xC0C) = 1;
    }
    if (m.at<uint8_t>(p + 0xA9D)) {
        // 0x7C6882..0x7C68D6 computes A18h/A24h from the 42E740 block (+84h..) but 0x7C68DC zeroes both right after:
        // dead stores. Only the call is kept.
        (void)h.get_42e740(h.ctx);
    }
    m.at<float>(p + 0xA24) = 0.0f;
    m.at<float>(p + 0xA18) = 0.0f;
    // first-order lag of A1Ch toward A18h (k = min(dt/A20h, 1)) and of A28h toward A24h (k = min(dt/A2Ch, 1))
    float k = f(R(dt) / m.at<float>(p + 0xA20));
    if (k > 1.0f) k = 1.0f;                                                          // fcomi; jbe keeps (NaN too)
    {
        const float a1c = m.at<float>(p + 0xA1C);
        m.at<float>(p + 0xA1C) = f(R(a1c) + (R(m.at<float>(p + 0xA18)) - a1c) * k);  // (A18-A1C)*k + A1C in ST
    }
    float k2 = f(R(dt) / m.at<float>(p + 0xA2C));
    if (k2 > 1.0f) k2 = 1.0f;
    {
        const float a28 = m.at<float>(p + 0xA28);
        m.at<float>(p + 0xA28) = f(R(a28) + (R(m.at<float>(p + 0xA24)) - a28) * k2);
    }
    // stall-ish level: x = clamp(1 - s*|G.0C / max(vz, 0.01)|, 0, 1); C48h = G'.08 > x
    const uint32_t o360 = m.at<uint32_t>(p + 0x360);
    const uint32_t q = o360 ? m.at<uint32_t>(o360 + 0x160) : 0;
    const uint32_t esi = m.at<uint32_t>(q + 0xC);
    const uint32_t r1 = h.get_b70490(h.ctx, m.at<uint32_t>(m.at<uint32_t>(0xE188A8) + 0x19FC));
    const uint32_t obj = h.vcall_48(h.ctx, esi);
    float buf[4] = {0, 0, 0, 0};
    h.f_7c1180(h.ctx, obj, buf, r1);
    const uint32_t g2 = h.get_42e740(h.ctx);
    const float v = buf[2] > 0.01f ? buf[2] : 0.01f;                                 // comiss; jbe -> 0.01 (NaN too)
    float r = f(R(m.at<float>(g2 + 0xC)) / v);
    r = fabsf(r);                                                                     // and 7FFFFFFFh
    const float s = m.at<float>(m.at<uint32_t>(m.at<uint32_t>(0xE188A8) + 0x19FC) + 0x4C);
    float x = f(R(1) - R(s) * r);                                                     // fld s; fmul |r|; fld1; fsubrp
    if (0.0f > x) x = 0.0f;
    else if (x > 1.0f) x = 1.0f;
    const uint32_t g3 = h.get_42e740(h.ctx);
    const uint8_t al = m.at<float>(g3 + 8) > x ? 1 : 0;
    const uint32_t dec = m.at<uint32_t>(p + 0xDEC);
    m.at<uint8_t>(p + 0xC48) = al;
    if (dec) h.act_select_7de9a0(h.ctx, dec);
    if (m.at<uint8_t>(p + 0x520)) return;
    // bay door (+60h of the actuator block)
    uint8_t bl = 0;
    if (m.at<uint8_t>(p + 0xDF0) || m.at<uint8_t>(p + 0xC25) || m.at<int32_t>(p + 0xC20))
        bl = m.at<uint8_t>(p + uint32_t(m.at<uint16_t>(0xF876B8)) * 8 + 0x9C3);
    if (h.has_2f_7b91c0(h.ctx, p, &bl)) force_open(m, m.at<uint32_t>(p + 0xDEC), 0x60);
    else set_target(m, m.at<uint32_t>(p + 0xDEC), 0x60, bl);
    // gear (+28h)
    bool force = false;
    if (!h.vcall_72c_38(h.ctx, p + 0x72C)) {
        if (m.at<int32_t>(p + 0x900) != 6) force = true;
        else force = m.at<float>(m.at<uint32_t>(p + 0x538) + 0x198) == 0.0f;         // jp: NaN / != 0 -> no force
    }
    if (force) {
        const uint32_t c = m.at<uint32_t>(p + 0xDEC);
        m.at<uint8_t>(p + 0xC1C) = 1;
        force_open(m, c, 0x28);
    } else {
        const uint8_t cl = m.at<uint8_t>(p + 0xC1C);
        set_target(m, m.at<uint32_t>(p + 0xDEC), 0x28, cl);
    }
    h.f_7c4dd0(h.ctx, p, dt);
    if (!m.at<uint8_t>(p + 0xC8)) h.f_414db0(h.ctx, p);
    if (30.0 > static_cast<double>(m.at<float>(p + 0x100))) {                        // fld qword 30; fcompi
        h.f_7c3700(h.ctx, p);
        return;
    }
    if (!m.at<uint8_t>(p + 0xC34)) m.at<uint8_t>(p + 0xC34) = 1;
}

// ------------------------------------------------------------------------------------------------- anim track
// Key (28h bytes): +0 type, +4 value, +8 time, +0Ch/+10h/+14h TCB (a, c, b), +18h/+1Ch in (w, slope),
// +20h/+24h out (w, slope). Track: +14h pre-infinity mode, +18h post mode, +1Ch keys, +20h count.
struct Key {
    const Mem& m;
    uint32_t a;
    float F(uint32_t o) const { return m.at<float>(a + o); }
    int32_t type() const { return m.at<int32_t>(a); }
    float v() const { return F(4); }
    float t() const { return F(8); }
};

// 0xB75820 outgoing tangent (eax key, ecx prev or 0, edx next) -> xmm0
template <class R> float tan_out(const Mem& m, uint32_t key, uint32_t prev, uint32_t next) {
    const Key k{m, key}, n{m, next}, p{m, prev};
    switch (static_cast<uint32_t>(k.type())) {
    case 0: {
        const float c = k.F(0x10), a = k.F(0xC), b = k.F(0x14);
        const R oma = R(1) - a;
        const float A = f(((R(1) - c) * oma) * (R(1) - b));
        const float vk = k.v();
        const float d = f(R(n.v()) - vk);
        if (!prev) return f(R(d) * A);
        const float tn = n.t();
        const R Y = oma * (R(c) + R(1));
        const float B = f((R(1) + b) * Y);
        const R S = (R(vk) - p.v()) * B + R(d) * A;
        const float sc = f((R(tn) - k.t()) / (R(tn) - p.t()));
        return f(S * sc);
    }
    case 1:
    case 2: {
        const float w = k.F(0x1C);
        if (!prev) return w;
        const float tn = n.t();
        return f((R(tn) - k.t()) / (R(tn) - p.t()) * w);
    }
    case 3: {
        const float vk = k.v();
        const float d = f(R(n.v()) - vk);
        if (!prev) return d;
        const float tn = n.t();
        const float sc = f((R(tn) - k.t()) / (R(tn) - p.t()));
        return f(((R(vk) - p.v()) + d) * sc);
    }
    case 5: {
        const float slope = f((R(n.t()) - k.t()) * k.F(0x24));
        const float w = k.F(0x20);
        if (fabsf(w) > 9.99999975e-06f) return f(R(slope) / w);
        return f(R(slope) * R(100000.0));
    }
    default: return 0.0f;
    }
}

// 0xB75A20 incoming tangent (eax key, ecx after or 0, edx before) -> xmm0
template <class R> float tan_in(const Mem& m, uint32_t key, uint32_t after, uint32_t before) {
    const Key k{m, key}, a{m, after}, b{m, before};
    switch (static_cast<uint32_t>(k.type())) {
    case 0: {
        const float c = k.F(0x10), ta = k.F(0xC), bb = k.F(0x14);
        const R oma = R(1) - ta;
        const float A = f(((R(1) - c) * oma) * (R(bb) + R(1)));
        const float vk = k.v();
        const float d = f(R(vk) - b.v());
        if (!after) return f(R(A) * d);
        const float tb = b.t();
        const R Y = oma * (R(c) + R(1));
        const float B = f((R(1) - bb) * Y);
        const R S = (R(a.v()) - vk) * B + R(A) * d;
        const float sc = f((R(k.t()) - tb) / (R(a.t()) - tb));
        return f(S * sc);
    }
    case 1:
    case 2: {
        const float w = k.F(0x18);
        if (!after) return w;
        const float tb = b.t();
        return f((R(k.t()) - tb) / (R(a.t()) - tb) * w);
    }
    case 3: {
        const float vk = k.v();
        const float d = f(R(vk) - b.v());
        if (!after) return d;
        const float tb = b.t();
        const float sc = f((R(k.t()) - tb) / (R(a.t()) - tb));
        return f(((R(a.v()) - vk) + d) * sc);
    }
    case 5: {
        const float slope = f((R(k.t()) - b.t()) * k.F(0x1C));
        const float w = k.F(0x18);
        if (fabsf(w) > 9.99999975e-06f) return f(R(slope) / w);
        return f(R(slope) * R(100000.0));
    }
    default: return 0.0f;
    }
}

// 0xB75580 cubic Bezier, stdcall(p0, p1, p2, p3, s) -> ST0 (float-rounded)
template <class R> float bezier(float p0, float p1, float p2, float p3, float s) {
    const float s2 = f(R(s) * s);
    const float c = f((R(p1) - p0) * R(3));
    const float b = f(R(3) * (R(p2) - p1) - c);
    const float a = f(((R(p3) - p0) - c) - b);
    const float s3 = f(R(s2) * s);
    return f(R(p0) + (R(s) * c + (R(b) * s2 + R(a) * s3)));
}

// 0xB75610 bisection (esi &lo, edx &hi): s with |target - x(s)| <= 1e-4. The exe has no iteration limit (it would
// spin forever if the tolerance is unreachable); the port stops after 1e6 rounds (only intentional difference).
template <class R> float bezier_solve(float& lo, float& hi, float p0, float p1, float p2, float p3, float tg) {
    for (int it = 0;; ++it) {
        const float mid = f((R(lo) + hi) * R(0.5));
        const float x = bezier<R>(p0, p1, p2, p3, mid);
        const float e = fabsf(f(R(tg) - x));
        if (!(static_cast<double>(e) > 9.999999747378752e-05) || it >= 1000000) return mid;
        if (x > tg) hi = mid;
        else lo = mid;
    }
}

// 0xB75720 Bezier segment (eax key, edi next, t) -> ST0
template <class R> float bezier_segment(const Mem& m, uint32_t key, uint32_t next, float t) {
    const Key k{m, key}, n{m, next};
    const bool t5 = k.type() == 5;
    const float tk = k.t(), tn = n.t();
    const float h1t = t5 ? f(R(k.F(0x20)) + tk) : f(R(tk) + (R(tn) - tk) / R(3));
    const float h2t = f(R(tn) + n.F(0x18));
    float lo = 0.0f, hi = 1.0f;
    const float s = bezier_solve<R>(lo, hi, tk, h1t, h2t, tn, t);
    const float vk = k.v();
    const R h = t5 ? R(k.F(0x24)) : R(k.F(0x1C)) / R(3);
    const float h1v = f(h + vk);
    const float vn = n.v();
    const float h2v = f(R(vn) + n.F(0x1C));
    return bezier<R>(vk, h1v, h2v, vn, s);
}

// 0xB75450 wrap (t, start, end, esi int* cycles or 0) -> xmm0. Note the exe's formula: start + t - floor(t/len)*len.
template <class R> float wrap(float t, float start, float end, int32_t* cyc) {
    const float len = f(R(end) - start);
    if (len == 0.0f) {                                  // fucompi; jp: NaN takes the computing path
        if (cyc) *cyc = 0;
        return start;
    }
    const double L = static_cast<double>(R(start) + t);              // fstp qword
    const double x = static_cast<double>(R(t) / len);                // fstp qword -> floor 0xBF85B0
    const float nturn = f(floor(x));
    const float res = f(R(L) - R(nturn) * len);
    if (cyc) {
        const R half = res > t ? R(0.5) : R(-0.5);
        const R w = (R(res) - t) / len + half;
        *cyc = static_cast<int32_t>(0u - static_cast<uint32_t>(ftol(static_cast<double>(w))));
    }
    return res;
}

// 0xB75C10 find segment (ecx keys, edx count, t) -> eax
template <class R> int32_t find_key(const Mem& m, uint32_t keys, int32_t n, float t) {
    auto T = [&](int32_t i) { return m.at<float>(keys + uint32_t(i) * 0x28 + 8); };
    int32_t lo = 0, hi = n - 1;
    if (hi - 1 <= 0) return 0;
    do {
        const float tlo = T(lo);
        const R q = (R(t) - tlo) / (R(T(hi)) - tlo);
        const int32_t c = ftol(static_cast<double>(fiadd<R>(fimul<R>(q, hi - lo), lo)));
        if (t > T(c)) {
            if (m.at<float>(keys + uint32_t(c) * 0x28 + 0x30) >= t) return c;   // keys[c+1].time >= t (jae)
            lo = c + 1;
        } else {
            hi = c;
        }
        const int32_t mid = (hi + lo) >> 1;
        if (t > T(mid)) lo = mid;
        else hi = mid;
    } while (lo < hi - 1);
    return lo;
}

// 0xB76CE0 BSP_AnimTrack_Sample thiscall(track, t) -> ST0
template <class R> float track_sample(const Mem& m, uint32_t trk, float t) {
    const int32_t n = m.at<int32_t>(trk + 0x20);
    if (n == 0) return 0.0f;
    const uint32_t keys = m.at<uint32_t>(trk + 0x1C);
    if (n == 1) return m.at<float>(keys + 4);
    const Key first{m, keys};
    const uint32_t last = keys + uint32_t(n) * 0x28 - 0x28;
    const Key L{m, last};
    float off = 0.0f;
    const float t0 = first.t();
    uint32_t mode;
    bool before;
    if (t0 > t) {
        before = true;
        mode = static_cast<uint32_t>(m.at<int32_t>(trk + 0x14));
    } else {
        before = false;
        mode = 0xFFFFFFFFu;                              // inside: search
        if (t > L.t()) mode = static_cast<uint32_t>(m.at<int32_t>(trk + 0x18));
    }
    switch (mode) {
    case 0: return 0.0f;
    case 1: return before ? first.v() : L.v();
    case 2: t = wrap<R>(t, t0, L.t(), nullptr); break;
    case 3: {
        const float tl = L.t();
        int32_t cyc = 0;
        const float res = wrap<R>(t, t0, tl, &cyc);
        t = res;
        if (cyc % 2) t = f((R(tl) - t0) - res);
        break;
    }
    case 4: {
        int32_t cyc = 0;
        t = wrap<R>(t, t0, L.t(), &cyc);
        off = f(fimul<R>(R(L.v()) - first.v(), cyc));
        break;
    }
    case 5:
        if (before) {
            const uint32_t k1 = keys + 0x28;
            const float tan = tan_out<R>(m, keys, 0, k1);
            const float slope = f(R(tan) / (R(m.at<float>(k1 + 8)) - t0));
            return f((R(t) - t0) * slope + first.v());
        } else {
            const uint32_t pr = last - 0x28;
            const float tl = L.t();
            const float tan = tan_in<R>(m, last, 0, pr);
            const float slope = f(R(tan) / (R(tl) - m.at<float>(pr + 8)));
            return f((R(t) - tl) * slope + L.v());
        }
    default: break;
    }
    const int32_t i = find_key<R>(m, keys, n, t);
    const uint32_t key = keys + uint32_t(i) * 0x28, next = key + 0x28;
    const uint32_t prev = key == keys ? 0 : key - 0x28;
    const uint32_t after = next == last ? 0 : next + 0x28;
    const Key K{m, key}, N{m, next};
    if (t == K.t()) return f(R(K.v()) + off);
    const float tn = N.t();
    if (t == tn) return f(R(N.v()) + off);
    const float tk = K.t();
    const float s = f((R(t) - tk) / (R(tn) - tk));
    switch (static_cast<uint32_t>(N.type())) {
    case 0:
    case 1:
    case 2: {
        // 0xB75520 Hermite basis
        const float s2 = f(R(s) * s);
        const float s3 = f(R(s2) * s);
        const float h1 = f((R(3) * s2 - s3) - s3);
        const float h0 = f(R(1) - h1);
        const float h3 = f(R(s3) - s2);
        const float h2 = f(R(s) + (R(h3) - s2));
        const float to = tan_out<R>(m, key, prev, next);
        const double acc = static_cast<double>(R(to) * h2 + (R(K.v()) * h0 + R(N.v()) * h1));   // fstp qword
        const float ti = tan_in<R>(m, next, after, key);
        return f((R(ti) * h3 + R(acc)) + off);
    }
    case 3: {
        const float vk = K.v();
        return f((R(vk) + (R(N.v()) - vk) * s) + off);
    }
    case 4: return f(R(K.v()) + off);
    case 5: return f(R(bezier_segment<R>(m, key, next, t)) + off);
    default: return off;
    }
}

// 0xB77220 BSP_AnimationChannelGroup_SamplePose: 9 tracks at [group+10h] -> pos xyz, rot xyz, scale xyz.
template <class R> void sample_pose(const Mem& m, uint32_t grp, uint32_t pos, uint32_t rot, uint32_t scl, float t) {
    const uint32_t arr = m.at<uint32_t>(grp + 0x10);
    const uint32_t outs[3] = {pos, rot, scl};
    for (int i = 0; i < 9; ++i) {
        const uint32_t trk = m.at<uint32_t>(arr + 4u * i);
        if (trk) {
            const float v = track_sample<R>(m, trk, t);
            m.at<float>(outs[i / 3] + 4u * (i % 3)) = v;
        }
    }
}

inline Mem mk(const Region* r, int n) {
    Mem m;
    m.r = r;
    m.n = n;
    return m;
}

inline bool x87_pc53() {
#if defined(_M_IX86) && defined(_MSC_VER)
    unsigned short cw;
    __asm fnstcw cw
    return (cw & 0x300) != 0;
#elif defined(__i386__)
    unsigned short cw;
    __asm__ volatile("fnstcw %0" : "=m"(cw));
    return (cw & 0x300) != 0;
#else
    return false;
#endif
}

}  // namespace
}  // namespace ad

using namespace ad;

AD_API void ad_block_step(const Region* r, int n, uint32_t b, float dt) { block_step<float>(mk(r, n), b, dt); }
AD_API void ad_block_step_pc53(const Region* r, int n, uint32_t b, float dt) { block_step<double>(mk(r, n), b, dt); }
AD_API void ad_drive(const Region* r, int n, uint32_t p, float dt, const AdDriveHooks* h) { drive<float>(mk(r, n), p, dt, *h); }
AD_API void ad_drive_pc53(const Region* r, int n, uint32_t p, float dt, const AdDriveHooks* h) {
    drive<double>(mk(r, n), p, dt, *h);
}
AD_API float ad_track_sample(const Region* r, int n, uint32_t trk, float t) { return track_sample<float>(mk(r, n), trk, t); }
AD_API float ad_track_sample_pc53(const Region* r, int n, uint32_t trk, float t) {
    return track_sample<double>(mk(r, n), trk, t);
}
AD_API void ad_sample_pose(const Region* r, int n, uint32_t g, uint32_t pos, uint32_t rot, uint32_t scl, float t) {
    sample_pose<float>(mk(r, n), g, pos, rot, scl, t);
}
AD_API void ad_sample_pose_pc53(const Region* r, int n, uint32_t g, uint32_t pos, uint32_t rot, uint32_t scl, float t) {
    sample_pose<double>(mk(r, n), g, pos, rot, scl, t);
}
AD_API void ad_block_step_auto(uint32_t b, float dt) {
    if (x87_pc53()) block_step<double>(Mem{}, b, dt);
    else block_step<float>(Mem{}, b, dt);
}
AD_API void ad_drive_auto(uint32_t p, float dt, const AdDriveHooks* h) {
    if (x87_pc53()) drive<double>(Mem{}, p, dt, *h);
    else drive<float>(Mem{}, p, dt, *h);
}
AD_API float ad_track_sample_auto(uint32_t trk, float t) {
    return x87_pc53() ? track_sample<double>(Mem{}, trk, t) : track_sample<float>(Mem{}, trk, t);
}
AD_API void ad_sample_pose_auto(uint32_t g, uint32_t pos, uint32_t rot, uint32_t scl, float t) {
    if (x87_pc53()) sample_pose<double>(Mem{}, g, pos, rot, scl, t);
    else sample_pose<float>(Mem{}, g, pos, rot, scl, t);
}
