// mgf_rand.h - clean random generator of the math_geom cluster (job stage11_math_1412, 14/12/2026). CHUA THU trong game.
//
// RandomState = the exe's MT19937 state object, as a plain struct; pure functions over it (state by reference, no Env,
// no exe globals). What stays with exe memory (per-thread state table, critical section, Win32 calls through the IAT,
// the deliberate crash write to address 0) is in the Env adapters of mg_rand.h; the pure parts of those walks are here
// (find_thread_slot, first_free_thread_slot, claim_thread_slot).
// R = float <=> x87 PC24, R = double <=> PC53; F() = the exe's `fstp dword`.
#pragma once
#include "mg_fast.h"

namespace mgf {

#ifndef MGF_X87_QUIET_DEFINED   // shared by mgf_geom.h / mgf_rand.h (mg_fast.h is not ours to edit)
#define MGF_X87_QUIET_DEFINED
// x87 `fld dword`: the same value, a signalling NaN comes out quiet
MGF_INLINE float x87_quiet(float v) { return float_of(x87_copy_bits(bits_of(v))); }
#endif

// BSP_RandomState (0x9C8 bytes): +0 index, +4 mt[624], +9C4h "owner ok", +9C5h "checked"
struct RandomState {
    u32 index;
    u32 mt[624];
    uint8_t owner_ok;
    uint8_t checked;
    uint8_t pad[2];
};
static_assert(sizeof(RandomState) == 0x9C8 && offsetof(RandomState, mt) == 4 && offsetof(RandomState, owner_ok) == 0x9C4 &&
                  offsetof(RandomState, checked) == 0x9C5, "RandomState layout");
constexpr u32 kMtSize = 624;

// the exe's state check (inlined in every draw): checked && !owner -> it writes 3 to address 0 (deliberate crash).
// The flags never change inside a draw, so the adapter checks once, before any state change.
inline bool rng_check_fails(uint8_t checked, uint8_t owner_ok) { return checked != 0 && owner_ok == 0; }
inline bool rng_check_fails(const RandomState& s) { return rng_check_fails(s.checked, s.owner_ok); }

// one MT19937 twist step: (upper bit of cur | lower 31 of next) -> shifted, xor far, xor the matrix when odd
MGF_INLINE u32 mt_twist(u32 cur, u32 next, u32 far_word) {
    const u32 y = ((next ^ cur) & 0x7FFFFFFFu) ^ cur;
    return (far_word ^ ((y & 1u) ? 0x9908B0DFu : 0u)) ^ (y >> 1);
}
// 00BF0D20 BSP_RandomState_Refill: twist all 624 words in place (exe order), index = 0
inline void rng_refill(RandomState& s) {
    u32 k = 0;
    for (; k < kMtSize - 397; ++k) s.mt[k] = mt_twist(s.mt[k], s.mt[k + 1], s.mt[k + 397]);
    for (; k < kMtSize - 1; ++k) s.mt[k] = mt_twist(s.mt[k], s.mt[k + 1], s.mt[k - 227]);
    s.mt[623] = mt_twist(s.mt[623], s.mt[0], s.mt[396]);
    s.index = 0;
}
// MT19937 tempering (inlined in 00BA2C20 and 00BF0DF0)
MGF_INLINE u32 mt_temper(u32 y) {
    y ^= y >> 11;
    y ^= (y & 0xFF3A58ADu) << 7;
    y ^= (y & 0xFFFFDF8Cu) << 15;
    return y ^ (y >> 18);
}
// 00BA2C20 BSP_RandomState_NextU32: refill when index >= 624, take mt[index++], tempered (state check: caller)
inline u32 rng_next_u32(RandomState& s) {
    if (s.index >= kMtSize) rng_refill(s);
    const u32 y = s.mt[s.index];
    s.index = s.index + 1;
    return mt_temper(y);
}
// fild u32-as-int (+2^32 when negative) * 2^-32 -> float: one rounding at PC24 and PC53 (the 2^-32 step is exact)
inline float rng_unit_float(u32 u) {
    double x = static_cast<double>(static_cast<int32_t>(u));
    if (static_cast<int32_t>(u) < 0) x += 4294967296.0;
    return static_cast<float>(x * 2.3283064365386963e-10);
}

// 00BD2E60 BSP_RandomState_UniformFloatRange, arithmetic after the draw: lo + (hi - lo) u (one store)
template <class Rin, template <class> class Ops> inline float uniform_from_unit_with(float lo, float hi, float u) { using R = ::mgf::reg_t<Rin>;
    using O = Ops<R>;
    const float l = x87_quiet(lo);
    return F(O::add(O::mul(O::sub(x87_quiet(hi), l), u), l));
}
template <class Rin> inline float uniform_from_unit(float lo, float hi, float u) { using R = ::mgf::reg_t<Rin>;
    const float r = uniform_from_unit_with<R, FastOps>(lo, hi, u);
    return r == r ? r : uniform_from_unit_with<R, X87Ops>(lo, hi, u);
}
// 00BD2E60 on a state (one draw); the state check is the caller's
template <class Rin> inline float rng_uniform(RandomState& s, float lo, float hi) { using R = ::mgf::reg_t<Rin>;
    return uniform_from_unit<R>(lo, hi, rng_unit_float(rng_next_u32(s)));
}

// CRT log / exp as called by the exe (00BFA910 / 00BFEEEC) on a float, result stored as float right after the call.
// NaN in -> that NaN, quiet; log(x < 0) -> default NaN. (NaN behaviour of the exe CRT not measured: see NOTES_geom.md.)
// Only the float result is defined: the x86 and x64 UCRT doubles differ in the last bits for some inputs
// (2M random floats: log 62, exp 7353 doubles differ, 0 floats differ).
inline float crt_log_float(float x) {
    if (x != x) return static_cast<float>(quiet_nan_of(x));
    if (x < 0.0f) return static_cast<float>(default_nan());
    return static_cast<float>(std::log(static_cast<double>(x)));
}
inline float crt_exp_float(float x) {
    if (x != x) return static_cast<float>(quiet_nan_of(x));
    return static_cast<float>(std::exp(static_cast<double>(x)));
}

// 00BF0DF0 BSP_RandomState_NormalFloat (Marsaglia polar), the part after the loop: mean + sigma * a * sqrt(-2 ln s / s)
template <class Rin, template <class> class Ops> inline float normal_tail_with(float a, float s, float mean, float sigma) { using R = ::mgf::reg_t<Rin>;
    using O = Ops<R>;
    const float lg = crt_log_float(s);
    const float q = F(O::div(O::mul(lg, static_cast<R>(-2.0)), s));
    const float m = crt_sqrt_float(q);
    const float ma = F(O::mul(m, a));
    return F(O::add(O::mul(ma, sigma), mean));   // fmul dword sigma, fadd dword mean: raw memory operands
}
template <class Rin> inline float normal_tail(float a, float s, float mean, float sigma) { using R = ::mgf::reg_t<Rin>;
    const float r = normal_tail_with<R, FastOps>(a, s, mean, sigma);
    return r == r ? r : normal_tail_with<R, X87Ops>(a, s, mean, sigma);
}
// 00BF0DF0 with any u32 source (next() = one MT draw): a, b = 2u - 1 until s = a^2 + b^2 < 1. Never a NaN in the loop.
template <class Rin, class NextU32> inline float normal_polar(NextU32&& next, float mean, float sigma) { using R = ::mgf::reg_t<Rin>;
    float a, s;
    do {
        a = F(static_cast<R>(rng_unit_float(next())) * static_cast<R>(2) - static_cast<R>(1));
        const float b = F(static_cast<R>(rng_unit_float(next())) * static_cast<R>(2) - static_cast<R>(1));
        s = F(static_cast<R>(a) * static_cast<R>(a) + static_cast<R>(b) * static_cast<R>(b));
    } while (s >= 1.0f);
    return normal_tail<R>(a, s, mean, sigma);
}
template <class Rin> inline float rng_normal(RandomState& st, float mean, float sigma) { using R = ::mgf::reg_t<Rin>;
    return normal_polar<R>([&st]() { return rng_next_u32(st); }, mean, sigma);
}

// 00B4CEA0 BSP_GaussianDistribution: exp(-(x^2 + y^2) / (2 s^2)) / sqrt(2 pi s^2)
template <class Rin, template <class> class Ops> inline float gaussian_with(float x, float y, float s) { using R = ::mgf::reg_t<Rin>;
    using O = Ops<R>;
    const float xq = x87_quiet(x), yq = x87_quiet(y), sq = x87_quiet(s);
    const float q = F(-O::div(O::add(O::mul(yq, yq), O::mul(xq, xq)), O::mul(sq, O::add(sq, sq))));
    const float ex = crt_exp_float(q);
    const float v = F(O::mul(O::mul(static_cast<R>(kTwoPi), sq), sq));
    const float r = crt_sqrt_float(v);
    const float ir = F(O::div(static_cast<R>(1), r));
    return F(O::mul(ir, ex));
}
template <class Rin> inline float gaussian(float x, float y, float s) { using R = ::mgf::reg_t<Rin>;
    const float r = gaussian_with<R, FastOps>(x, y, s);
    return r == r ? r : gaussian_with<R, X87Ops>(x, y, s);
}

// ------------------------------------------------------------------ per-thread states (walks stay in the adapters)
// 00BD2ED0 BSP_RandomThreads_GetState: first i < count (signed) with tid_at(i) == tid, else -1.
// tid_at(i) reads the exe table (count may exceed 10: the exe reads on past the table, so does the reader).
template <class TidAt> inline int find_thread_slot(u32 tid, int32_t count, TidAt&& tid_at) {
    for (int32_t i = 0; i < count; ++i)
        if (tid == tid_at(i)) return i;
    return -1;
}
// state of slot i for a stream: (stream + 2 i)-th RandomState of the exe's array (wraps like the exe's u32 math)
inline u32 thread_state_number(u32 stream, int slot) { return stream + 2u * static_cast<u32>(slot); }

// 00BD2FE0 BSP_RandomThreads_RegisterCurrent: the table of 10 thread ids + count (exe 01090AC4 / 01090AEC)
struct RandomThreadTable {
    u32 tids[10];
    int32_t count;
};
static_assert(sizeof(RandomThreadTable) == 44, "RandomThreadTable layout");
inline int first_free_thread_slot(const RandomThreadTable& t) {
    for (int i = 0; i < 10; ++i)
        if (t.tids[i] == 0) return i;
    return -1;
}
// store tid in slot; count = max(count, slot + 1) (signed). Returns true when count changed.
inline bool claim_thread_slot(RandomThreadTable& t, int slot, u32 tid) {
    t.tids[slot] = tid;
    if (slot + 1 > t.count) { t.count = slot + 1; return true; }
    return false;
}

}  // namespace mgf
