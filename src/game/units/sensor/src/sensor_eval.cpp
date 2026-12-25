// sensor_eval.cpp - port 0x8048A0 BSP_Recon_EvaluateSensors (+ 0x438B10 SubtractWrappedAngle). PC24: phep float
// theo dung thu tu listing (moi hang so deu la float dung).
#include "bsp_sensor.h"

#include <cmath>
#include <cstring>

namespace {
// 0x438B10: d = float(a - b); neu -pi >= d: lap d += 2pi khi -pi >= d; nguoc lai lap d -= 2pi khi d > pi
// (hang so double 0xCE3D18 / 0xCE3D28 / 0xCE3828 deu la float dung)
float sub_wrapped(float a, float b) {
    const float kNegPi = -3.1415927410125732f, kPi = 3.1415927410125732f, k2Pi = 6.2831854820251465f;
    float d = a - b;
    if (kNegPi >= d) {                       // FCOMI -pi, d ; JB (khong nhay)
        do d = d + k2Pi; while (kNegPi >= d);
        return d;
    }
    while (d > kPi) d = d - k2Pi;            // FCOMI d, pi ; JBE thoat ; vong JA
    return d;
}
}  // namespace

extern "C" int bsr_evaluate_ex(const BsrIn* in, const BsrEntry* e, int n, BsrAtan2Fn at, BsrHeadingFn hd, void* ctx, float* outBest, uint32_t* held) {
    if (!in->hasTable) return 0;                                       // 0x8048B8
    float sig = in->tgtKind5 ? in->tgtSig : 1.0f;                      // 0x8048D7..0x804903 -> [B+10h]
    float env = in->envOn ? in->env : 1.0f;                            // [B+14h]
    // 0x80494D..0x80497B: q = ((env*env) * sig) * (w74*w74)
    const float e2 = env * env;
    const float e2s = e2 * sig;
    const float w2 = in->w74 * in->w74;
    float q = e2s * w2;
    if (in->tgtKind8 && !in->tgtFlag922) {                             // 0x80497F..0x8049B5
        const float w78s = in->w78 * in->w78;
        q = w78s * q;
    }
    const float dx = in->tx - in->ox;                                  // 0x804A1E
    const float dz = in->tz - in->oz;
    const float dx2 = dx * dx;
    const float dz2 = dz * dz;
    const float d2q = (dx2 + dz2) / q;                                 // 0x804A53..0x804A5F
    float slot10 = q;                                                  // [B+10h]
    float best = 0.0f;                                                 // [B+14h]
    int found = 0;
    for (int i = 0; i < n; ++i) {
        const BsrEntry& en = e[i];
        if (d2q > en.rangeSq) continue;                                // 0x804AB7 FCOMPI ; JA
        if (!((1u << (en.kindBit & 31)) & in->mask)) continue;         // SHL EAX, CL
        if (en.hasArc) {
            const float h = hd ? hd(ctx) : in->obsHeading;            // 0x804AE4 observer->vt[50h](), per entry
            const float brg = at ? at(ctx, dx, dz) : (float)std::atan2((double)dx, (double)dz);   // 0xBF701A
            const float diff = sub_wrapped(brg, h);
            slot10 = diff;
            uint32_t u;
            std::memcpy(&u, &diff, 4);
            u &= 0x7FFFFFFFu;
            float ad;
            std::memcpy(&ad, &u, 4);
            if (ad > en.halfArc) continue;                             // 0x804B29 FCOMPI ; JA
        }
        found = 1;                                                     // 0x804B40
        if (held) *held |= 1u << (en.kindBit & 31);
        float r = en.rangeFactor * in->scale;                          // 0x804B32
        slot10 = r;
        const float s = in->tgtSlot + r;                               // 0x804B50 FADDP
        const float c = en.cap;
        if (s > c) {                                                   // 0x804B69 FCOMI s, c ; JBE
            const float ex = s - c;                                    // FSUBRP: st1 = s - c
            r = r - ex;                                                // FSUBP
            slot10 = r;
        }
        if (r > best) best = slot10;                                   // 0x804B85 FCOMPI ; JBE
    }
    (void)slot10;
    if (outBest) *outBest = best;
    return found;
}

extern "C" int bsr_evaluate(const BsrIn* in, const BsrEntry* e, int n, BsrAtan2Fn at, void* ctx, float* outBest) {
    return bsr_evaluate_ex(in, e, n, at, nullptr, ctx, outBest, nullptr);
}

// ---------------------------------------------------------------------------------------------------------------------
// replace mode (claude2 replace_act_sensor 09/12/2026). Proof in MOD\agents\claude2\replace_act_sensor\tools\
// act_sensor_selftest.cpp: the real exe bytes of 0x8048A0 (+ 0x438B10, CRT atan2) against these cores at PC24 / PC53.
namespace {
bool fin(float f) { return f - f == 0.0f; }                     // not NaN, not inf
// exact product / quotient (double) in the float denormal range: the x87 PC24 result is rounded twice (24 bits, then the
// denormal grid on fstp), SSE once
bool tiny(double v) { return v != 0.0 && v > -2.0 * 1.1754943508222875e-38 && v < 2.0 * 1.1754943508222875e-38; }
}  // namespace

extern "C" int bsr_plain_exact(const BsrIn* in, const BsrEntry* e, int n) {
    if (!in->hasTable) return 1;
    const float sig = in->tgtKind5 ? in->tgtSig : 1.0f, env = in->envOn ? in->env : 1.0f;
    const bool w78 = in->tgtKind8 && !in->tgtFlag922;
    if (!fin(sig) || !fin(env) || !fin(in->w74) || (w78 && !fin(in->w78)) || !fin(in->tx) || !fin(in->tz) || !fin(in->ox) ||
        !fin(in->oz) || !fin(in->scale))
        return 0;
    // q chain and d2q exactly as bsr_evaluate_ex computes them, each product / quotient checked on its exact value
    if (tiny(double(env) * env)) return 0;
    const float e2 = env * env;
    if (tiny(double(e2) * sig)) return 0;
    const float e2s = e2 * sig;
    if (tiny(double(in->w74) * in->w74)) return 0;
    const float w2 = in->w74 * in->w74;
    if (tiny(double(e2s) * w2)) return 0;
    float q = e2s * w2;
    if (w78) {
        if (tiny(double(in->w78) * in->w78)) return 0;
        const float w78s = in->w78 * in->w78;
        if (tiny(double(w78s) * q)) return 0;
        q = w78s * q;
    }
    const float dx = in->tx - in->ox, dz = in->tz - in->oz;
    if (tiny(double(dx) * dx) || tiny(double(dz) * dz)) return 0;
    const float sum = dx * dx + dz * dz;
    if (tiny(double(sum) / double(q))) return 0;
    for (int i = 0; i < n; ++i) {
        const BsrEntry& en = e[i];
        if (!fin(en.rangeSq) || !fin(en.rangeFactor) || !fin(en.cap) || (en.hasArc && !fin(en.halfArc))) return 0;
        if (tiny(double(en.rangeFactor) * in->scale)) return 0;
        const float r = en.rangeFactor * in->scale;
        if (!fin(in->tgtSlot)) return 0;
        const float s = in->tgtSlot + r;
        const double ex = double(s) - double(en.cap);                  // 0x804B6D stays in the x87 register
        if (s > en.cap && (ex > 3.4028234663852886e38 || ex < -3.4028234663852886e38)) return 0;
    }
    return 1;
}

// ---- x87 emulation. A register value is a double holding the x87 value (pc-bit significand, exponent unbounded: every
// value of this function stays far inside the double normal range); St() is fstp m32.
namespace {
struct X87 {
    int pc;
    double R(double v) const {                                          // round the significand to pc bits (RN)
        if (pc >= 53 || v == 0.0 || !(v - v == 0.0)) return v;
        int ex;
        const double m = std::frexp(v, &ex);                           // 0.5 <= |m| < 1: float holds 24 bits there
        return std::ldexp(double(float(m)), ex);
    }
    static uint64_t Bits(double v) { uint64_t b; std::memcpy(&b, &v, 8); return b; }
    // two NaN operands (x87, checked on this machine: MOD\agents\claude2\replace_act_sensor\tools\exp\nanrule.cpp):
    // a signaling NaN memory operand loses to the register NaN; otherwise the larger significand, tie -> positive.
    static double Nan(double a, double b, bool bSnanMem) {
        if (!std::isnan(a)) return b + 0.0;                             // quiet
        if (!std::isnan(b)) return a + 0.0;
        if (bSnanMem) return a + 0.0;
        const uint64_t fa = Bits(a) & 0x000FFFFFFFFFFFFFull, fb = Bits(b) & 0x000FFFFFFFFFFFFFull;
        if (fa != fb) return fa > fb ? a : b;
        return (Bits(a) >> 63) ? b : a;
    }
    double Add(double a, double b) const { return std::isnan(a) || std::isnan(b) ? Nan(a, b, false) : R(a + b); }
    double Sub(double a, double b) const { return std::isnan(a) || std::isnan(b) ? Nan(a, b, false) : R(a - b); }
    double Mul(double a, double b) const { return std::isnan(a) || std::isnan(b) ? Nan(a, b, false) : R(a * b); }
    // fmul / fdiv / fadd / fsub with a float memory operand (raw: a signaling NaN stays signaling there)
    double MulM(double a, float m) const {
        uint32_t u; std::memcpy(&u, &m, 4);
        const bool snan = (u & 0x7F800000u) == 0x7F800000u && (u & 0x007FFFFFu) && !(u & 0x00400000u);
        return std::isnan(a) || std::isnan(m) ? Nan(a, double(m), snan) : R(a * double(m));
    }
    double DivM(double a, float m) const { return std::isnan(a) || std::isnan(m) ? Nan(a, double(m), false) : R(a / double(m)); }
    double AddM(double a, float m) const { return Add(a, double(m)); }  // memory operands below are exe-written (quiet)
    double SubM(double a, float m) const { return Sub(a, double(m)); }
    static float St(double v) { return float(v); }                      // fstp m32 (RN, denormals, overflow -> inf)
    static double Ld(float f) { return double(f); }                     // fld m32 (a signaling NaN becomes quiet)
    // 0x438B10 (a = bearing, b = heading on the stack; both written by fstp)
    float Wrap(float a, float b) const {
        const double kNegPi = -3.1415927410125732, kPi = 3.1415927410125732, k2Pi = 6.2831854820251465;
        float d = St(SubM(Ld(a), b));
        if (kNegPi >= Ld(d)) {                                          // fcomi -pi, d ; jb
            do d = St(Add(Ld(d), k2Pi)); while (kNegPi >= Ld(d));       // 0x438B36 fadd st(2), st ; fstp ; fld
            return d;
        }
        while (Ld(d) > kPi) d = St(Sub(Ld(d), k2Pi));                  // 0x438B67 fsub st(1), st
        return d;
    }
};
}  // namespace

extern "C" int bsr_evaluate_x87(const BsrIn* in, const BsrEntry* e, int n, BsrAtan2Fn at, BsrHeadingFn hd, void* ctx, float* outBest,
                                int pc, uint32_t* held) {
    if (!in->hasTable) return 0;
    const X87 x{pc};
    // [B+10h] sig: movss copy (raw bits); [B+14h] env: fstp of 0x8E6430's ST0 (quiet); [B+18h] w74: fld/fstp
    const float sig = in->tgtKind5 ? in->tgtSig : 1.0f;
    const float env = in->envOn ? X87::St(X87::Ld(in->env)) : 1.0f;
    const float w74 = X87::St(X87::Ld(in->w74));
    const float e2 = X87::St(x.Mul(X87::Ld(env), X87::Ld(env)));        // 0x804953 fld st(1) ; fmulp st(2)
    const float e2s = X87::St(x.MulM(X87::Ld(e2), sig));                 // 0x804961 fmul [sig]
    const float w2 = X87::St(x.Mul(X87::Ld(w74), X87::Ld(w74)));        // 0x80496D
    float q = X87::St(x.MulM(X87::Ld(e2s), w2));                         // 0x804977 fmul [w2]
    if (in->tgtKind8 && !in->tgtFlag922) {
        const float w78 = X87::St(X87::Ld(in->w78));                    // 0x80499C fld ; fstp
        const float w78s = X87::St(x.Mul(X87::Ld(w78), X87::Ld(w78)));  // 0x8049A7 fmul st, st
        q = X87::St(x.MulM(X87::Ld(w78s), q));                           // 0x8049B1 fmul [q]
    }
    const float ox = X87::St(X87::Ld(in->ox)), oz = X87::St(X87::Ld(in->oz));   // 0x8049F5 fld ; fstp
    const float dx = X87::St(x.SubM(X87::Ld(in->tx), ox));              // 0x804A1E tx: movss copy, fld ; fsub [ox]
    const float dz = X87::St(x.SubM(X87::Ld(in->tz), oz));
    const float dx2 = X87::St(x.Mul(X87::Ld(dx), X87::Ld(dx)));         // 0x804A3F fmul st, st
    const float dz2 = X87::St(x.Mul(X87::Ld(dz), X87::Ld(dz)));         // 0x804A49 fld st(1) ; fmulp st(2)
    const float sum = X87::St(x.AddM(X87::Ld(dx2), dz2));               // 0x804A53 fadd [dz2]
    const float d2q = X87::St(x.DivM(X87::Ld(sum), q));                 // 0x804A5F fdiv [q]
    float best = 0.0f;
    int found = 0;
    for (int i = 0; i < n; ++i) {
        const BsrEntry& en = e[i];
        if (X87::Ld(d2q) > X87::Ld(en.rangeSq)) continue;              // 0x804AB7 fcompi ; ja
        if (!((1u << (en.kindBit & 31)) & in->mask)) continue;
        if (en.hasArc) {
            const float h = X87::St(X87::Ld(hd ? hd(ctx) : in->obsHeading));   // 0x804AE6 fstp [B+10h]
            const float brg = at ? at(ctx, dx, dz) : (float)std::atan2((double)dx, (double)dz);
            const float diff = x.Wrap(brg, h);
            uint32_t u;
            std::memcpy(&u, &diff, 4);
            u &= 0x7FFFFFFFu;
            float ad;
            std::memcpy(&ad, &u, 4);
            if (X87::Ld(ad) > X87::Ld(en.halfArc)) continue;              // 0x804B18 fld [halfArc] ; 0x804B29 fcompi ; ja
        }
        found = 1;
        if (held) *held |= 1u << (en.kindBit & 31);
        const float r = X87::St(x.MulM(X87::Ld(en.rangeFactor), in->scale));   // 0x804B35 fmul [scale] (raw stack argument)
        float slot10 = r;
        const float s = X87::St(x.Add(X87::Ld(in->tgtSlot), X87::Ld(r)));      // 0x804B52 faddp ; fstp [B+28h]
        const float c = X87::St(X87::Ld(en.cap));                               // 0x804B5A fld ; fstp [B+20h]
        double rv = X87::Ld(r);
        if (X87::Ld(s) > X87::Ld(c)) {                                          // 0x804B69 fcomi ; jbe
            const double ex = x.Sub(X87::Ld(s), X87::Ld(c));                    // fsubrp: register only
            slot10 = X87::St(x.Sub(X87::Ld(r), ex));                            // fsubp ; fstp [B+10h] ; fld
            rv = X87::Ld(slot10);
        }
        if (rv > X87::Ld(best)) best = slot10;                                  // 0x804B85 fcompi ; jbe
    }
    if (outBest) *outBest = best;
    return found;
}

extern "C" int bsr_evaluate_pc53(const BsrIn* in, const BsrEntry* e, int n, BsrAtan2Fn at, BsrHeadingFn hd, void* ctx, float* outBest, uint32_t* held) {
    return bsr_evaluate_x87(in, e, n, at, hd, ctx, outBest, 53, held);
}
