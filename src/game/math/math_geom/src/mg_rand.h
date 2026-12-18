// mg_rand.h - random generator of the math_geom cluster (port_math_geom_1211, 11/12/2026). CHUA THU GAME.
// Thin Env adapters (job stage11_math_1412, 14/12/2026) over mgf_rand.h (mgf::RandomState + pure MT19937 / distributions).
// RandomState = MT19937: +0 index, +4 mt[624] (to +9C0h), +9C4h byte "owner ok", +9C5h byte "checked".
// When checked && !owner the exe writes 3 to address 0 (deliberate crash / assert); the adapters do the same write
// (once, before any state change: the flags are constant during a draw, and the first write already crashes the game).
// Per-thread states: table of thread ids at 01090AC4 (10 slots), count at 01090AEC, states at 01090AF0 + 9C8h * k,
// fallback state E14748, critical section pointer 01090AC0. Win32 calls go through the exe IAT
// (CE223C GetCurrentThreadId, CE2218 EnterCriticalSection, CE2210 LeaveCriticalSection).
#pragma once
#include "mg_core.h"
#include "mgf_rand.h"

namespace mg {

constexpr u32 kIatGetCurrentThreadId = ::game::exe::var::import::kernel32_GetCurrentThreadId, kIatEnterCS = ::game::exe::var::imports::enterCriticalSection, kIatLeaveCS = ::game::exe::var::imports::leaveCriticalSection;
constexpr u32 kRngTids = ::game::exe::var::data::data_1090AC4, kRngCount = ::game::exe::var::data::data_1090AEC, kRngStates = ::game::exe::var::data::data_1090AF0, kRngFallback = ::game::exe::var::data::data_E14748,
              kRngLock = ::game::exe::var::data::data_1090AC0;
constexpr u32 kRngStateSize = sizeof(mgf::RandomState);   // 0x9C8

// ENV: the crash write to address 0 of the exe's state check
template <class E> inline void rng_assert(E& e, u32 st) {
    if (mgf::rng_check_fails(e.r8(st + 0x9C5), e.r8(st + 0x9C4))) e.w32(0, 3);
}
template <class E> inline void rng_load(E& e, u32 st, mgf::RandomState& s) {
    s.index = e.r32(st);
    for (u32 i = 0; i < mgf::kMtSize; ++i) s.mt[i] = e.r32(st + 4 + 4 * i);
}
template <class E> inline void rng_store(E& e, u32 st, const mgf::RandomState& s) {
    for (u32 i = 0; i < mgf::kMtSize; ++i) e.w32(st + 4 + 4 * i, s.mt[i]);
    e.w32(st, s.index);
}
// 00BF0D20 BSP_RandomState_Refill (ecx = state; ret 0): MT19937 twist of the 624 words, index = 0
template <class E> inline void rng_refill_bf0d20(E& e, u32 st) {
    mgf::RandomState s;
    rng_load(e, st, s);
    mgf::rng_refill(s);
    rng_store(e, st, s);
}
// draw without the state check: only the index and one word are touched unless a refill is due
template <class E> inline u32 rng_draw(E& e, u32 st) {
    if (e.r32(st) >= mgf::kMtSize) rng_refill_bf0d20(e, st);
    const u32 i = e.r32(st);
    const u32 y = e.r32(st + 4 + 4 * i);
    e.w32(st, i + 1);
    return mgf::mt_temper(y);
}
// 00BA2C20 BSP_RandomState_NextU32 (ecx = state; ret 0) -> eax
template <class E> inline u32 rng_next_ba2c20(E& e, u32 st) {
    rng_assert(e, st);
    return rng_draw(e, st);
}
// 00BD2E60 BSP_RandomState_UniformFloatRange (ecx = state, [4] = lo, [8] = hi; ret 8) -> ST0 = lo + (hi - lo) u
template <class R, class E> inline float rng_uniform_bd2e60(E& e, u32 st, float lo, float hi) {
    rng_assert(e, st);
    return mgf::uniform_from_unit<R>(lo, hi, mgf::rng_unit_float(rng_draw(e, st)));
}
// 00BD2ED0 BSP_RandomThreads_GetState (ecx = stream; ret 0) -> eax = state of the current thread (or E14748)
// ENV remains: GetCurrentThreadId through the exe IAT, exe thread table.
template <class E> inline u32 rng_get_state_bd2ed0(E& e, u32 stream) {
    const u32 tid = ci(e, e.r32(kIatGetCurrentThreadId), 0, {});
    const int slot = mgf::find_thread_slot(tid, (i32)e.r32(kRngCount), [&e](i32 i) { return e.r32(kRngTids + 4 * (u32)i); });
    return slot < 0 ? kRngFallback : mgf::thread_state_number(stream, slot) * kRngStateSize + kRngStates;
}
// 00BD2F10 BSP_Random_UniformFloatRange (ecx = stream, [4] = lo, [8] = hi; ret 8) -> ST0
template <class R, class E> inline float rng_uniform_bd2f10(E& e, u32 stream, u32 lo, u32 hi) {
    const u32 st = rng_get_state_bd2ed0(e, stream);
    return rng_uniform_bd2e60<R>(e, st, fb(xcopy(lo)), fb(xcopy(hi)));
}
// 00BD2FE0 BSP_RandomThreads_RegisterCurrent (ret 0): put the current thread id in the first free slot of 10
// ENV remains: critical section (+18h counter), GetCurrentThreadId through the exe IAT, exe thread table.
template <class E> inline void rng_register_bd2fe0(E& e) {
    const u32 cs = e.r32(kRngLock);
    if (cs) {
        cv(e, e.r32(kIatEnterCS), 0, {cs});
        e.w32(cs + 0x18, e.r32(cs + 0x18) + 1);
    }
    mgf::RandomThreadTable t;
    for (u32 i = 0; i < 10; ++i) t.tids[i] = e.r32(kRngTids + 4 * i);
    t.count = (i32)e.r32(kRngCount);
    const int slot = mgf::first_free_thread_slot(t);
    if (slot >= 0) {
        const u32 tid = ci(e, e.r32(kIatGetCurrentThreadId), 0, {});
        const bool grew = mgf::claim_thread_slot(t, slot, tid);
        e.w32(kRngTids + 4 * (u32)slot, tid);
        if (grew) e.w32(kRngCount, (u32)t.count);
    }
    if (cs) {
        e.w32(cs + 0x18, e.r32(cs + 0x18) - 1);
        cv(e, e.r32(kIatLeaveCS), 0, {cs});
    }
}
// 00BF0DF0 BSP_RandomState_NormalFloat (ecx = state, [4] = mean, [8] = sigma; ret 8) -> ST0 (Marsaglia polar)
template <class R, class E> inline float rng_normal_bf0df0(E& e, u32 st, float mean, float sigma) {
    rng_assert(e, st);
    return mgf::normal_polar<R>([&e, st]() { return rng_draw(e, st); }, mean, sigma);
}
// 00B4CEA0 BSP_GaussianDistribution (stdcall x, y, s; ret 0Ch) -> ST0 = exp(-(x^2+y^2)/(2 s^2)) / sqrt(2pi s^2)
template <class R> inline float gaussian_b4cea0(float x, float y, float s) { return mgf::gaussian<R>(x, y, s); }

}  // namespace mg
