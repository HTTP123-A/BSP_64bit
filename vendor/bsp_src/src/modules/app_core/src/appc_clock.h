// appc_clock.h - app_core: Timestamp {i64 ticks; i64 freq} and FrameClock (vtable D68D50).
// port_app_core_1211 (claude3, 11/12/2026). CHUA THU trong game. Translated from bsp_vanilla.exe (capstone, asm\*.asm).
//
// FrameClock layout (from 0BEDC30/0BEE080/0BEDDC0/0BEDBD0/0BEDFB0):
//   +00 vtable  +04 float  +08 u64 frame counter  +10 Timestamp start  +20 Timestamp current  +30 Timestamp previous
//   +40 Timestamp interval  +50 Timestamp pausedAt  +60 i64 QPC frequency  +68 u8 paused  +69 u8 fixedStep
//   +70 i64 fixed step ticks  +78 i64 fixed-step tick accumulator
// 64-bit integer math = MSVC CRT _allmul (0xBF7DF0, low 64 bits) / _alldiv (0xBF7D40, signed, truncating, computed on
// magnitudes: INT64_MIN / -1 = INT64_MIN, no trap). Division by zero traps (#DE) in both, like the exe.
// Exact integer port (no tolerance needed). The only float op (BEDC30 sign test of ticks/freq) is reduced to the sign
// of a double division, which is the same at PC24 and PC53 (no underflow possible: |ticks| >= 1, |freq| <= 2^63).
#pragma once
#include "appc_env.h"

namespace appc {

inline u64 allmul_bf7df0(u64 a, u64 b) { return a * b; }
inline u64 alldiv_bf7d40(u64 a, u64 b) {
    int neg = 0;
    if ((int64_t)a < 0) { a = 0 - a; neg ^= 1; }
    if ((int64_t)b < 0) { b = 0 - b; neg ^= 1; }
    const u64 q = a / b;
    return neg ? 0 - q : q;
}

template <class E> inline u64 r64(E& e, u32 a) { return (u64)e.r32(a) | ((u64)e.r32(a + 4) << 32); }

// 00530890 BSP_Timestamp_Subtract (thiscall lhs, (out, rhs), ret 8) -> out. out = lhs - rhs in lhs frequency.
template <class E>
u32 timestamp_sub_530890(E& e, u32 self, u32 out, u32 rhs) {
    const u32 rfl = e.r32(rhs + 8), sfl = e.r32(self + 8), sfh = e.r32(self + 0xC), rfh = e.r32(rhs + 0xC);
    u64 d;
    if (sfl == rfl && sfh == rfh) {
        const u64 a = r64(e, self), b = r64(e, rhs);
        d = a - b;
    } else {
        const u64 rt = r64(e, rhs);
        const u64 q = alldiv_bf7d40(allmul_bf7df0(rt, ((u64)sfh << 32) | sfl), ((u64)rfh << 32) | rfl);
        d = r64(e, self) - q;
        e.w32(out + 0xC, sfh);
        e.w32(out + 8, sfl);
        e.w32(out + 4, (u32)(d >> 32));
        e.w32(out, (u32)d);
        return out;
    }
    e.w32(out, (u32)d);
    e.w32(out + 4, (u32)(d >> 32));
    e.w32(out + 8, sfl);
    e.w32(out + 0xC, sfh);
    return out;
}

// 00BEDB70 BSP_Timestamp_AddInPlace (thiscall, (rhs), ret 4) -> this. this.ticks += rhs (converted to this freq).
template <class E>
u32 timestamp_add_bedb70(E& e, u32 self, u32 rhs) {
    const u32 rfh = e.r32(rhs + 0xC), sfl = e.r32(self + 8), sfh = e.r32(self + 0xC), rfl = e.r32(rhs + 8);
    if (sfl == rfl && sfh == rfh) {
        const u32 lo = e.r32(rhs);
        const u32 s0 = e.r32(self);
        const u32 n0 = s0 + lo;
        e.w32(self, n0);
        const u32 hi = e.r32(rhs + 4);
        e.w32(self + 4, e.r32(self + 4) + hi + (n0 < s0 ? 1u : 0u));
        return self;
    }
    const u64 q = alldiv_bf7d40(allmul_bf7df0(r64(e, rhs), ((u64)sfh << 32) | sfl), ((u64)rfh << 32) | rfl);
    const u32 s0 = e.r32(self);
    const u32 n0 = s0 + (u32)q;
    e.w32(self, n0);
    e.w32(self + 4, e.r32(self + 4) + (u32)(q >> 32) + (n0 < s0 ? 1u : 0u));
    return self;
}

template <class E> inline void copy16(E& e, u32 dst, u32 src) {
    const u32 a = e.r32(src), b = e.r32(src + 4), c = e.r32(src + 8), d = e.r32(src + 0xC);
    e.w32(dst, a); e.w32(dst + 4, b); e.w32(dst + 8, c); e.w32(dst + 0xC, d);
}

// 00BEDC30 BSP_FrameClock_Update (thiscall, ret 0)
template <class E>
void frameclock_update_bedc30(E& e, u32 s) {
    const u32 m = e.local_mark();
    const u32 out = e.local(16);
    if (e.r8(s + 0x68)) {
        timestamp_sub_530890(e, s + 0x40, out, s + 0x40);
        copy16(e, s + 0x40, out);
        e.local_release(m);
        return;
    }
    const u32 c0 = e.r32(s + 8);
    e.w32(s + 8, c0 + 1);
    const u32 a = e.r32(s + 0x20), b = e.r32(s + 0x24), c = e.r32(s + 0x28);
    e.w32(s + 0xC, e.r32(s + 0xC) + (c0 == 0xFFFFFFFFu ? 1u : 0u));
    const u8 fixed = e.r8(s + 0x69);
    e.w32(s + 0x30, a);
    const u32 d = e.r32(s + 0x2C);
    e.w32(s + 0x34, b);
    e.w32(s + 0x38, c);
    e.w32(s + 0x3C, d);
    const u32 tmp = e.local(16);
    if (!fixed) {
        const u32 q = e.local(8);
        imp_v(e, kIatQueryPerformanceCounter, {q});
        const u32 hi = e.r32(q + 4), fl = e.r32(s + 0x60), lo = e.r32(q);
        e.w32(tmp + 4, hi);
        e.w32(tmp + 8, fl);
        e.w32(tmp, lo);
        e.w32(tmp + 0xC, e.r32(s + 0x64));
    } else {
        const u32 st = e.r32(s + 0x70);
        const u32 a0 = e.r32(s + 0x78);
        const u32 n0 = a0 + st;
        e.w32(s + 0x78, n0);
        const u32 sth = e.r32(s + 0x74);
        e.w32(s + 0x7C, e.r32(s + 0x7C) + sth + (n0 < a0 ? 1u : 0u));
        const u32 hi = e.r32(s + 0x7C), fl = e.r32(s + 0x60);
        e.w32(tmp + 4, hi);
        e.w32(tmp + 8, fl);
        e.w32(tmp, n0);   // exe: eax read from [+78h] after the add (= n0)
        e.w32(tmp + 0xC, e.r32(s + 0x64));
    }
    copy16(e, s + 0x20, timestamp_sub_530890(e, tmp, out, s + 0x10));
    copy16(e, s + 0x40, timestamp_sub_530890(e, s + 0x20, out, s + 0x30));
    const int64_t ti = (int64_t)r64(e, s + 0x40), fr = (int64_t)r64(e, s + 0x48);
    if ((double)ti / (double)fr < 0.0) {   // fild/fild/fdivp/fstp f32; fldz; fcompi; jbe
        copy16(e, s + 0x20, s + 0x30);
        copy16(e, s + 0x40, timestamp_sub_530890(e, s + 0x20, out, s + 0x30));
    }
    e.local_release(m);
}

// 00BEDDC0 BSP_FrameClock_Resume (thiscall, ret 0): start += now(vcall 20h) - pausedAt.
template <class E>
void frameclock_resume_beddc0(E& e, u32 s) {
    if (!e.r8(s + 0x68)) return;
    const u32 m = e.local_mark();
    const u32 l1 = e.local(16), l2 = e.local(16);
    const u32 fn = vfn(e, s, 0x20);
    e.w8(s + 0x68, 0);
    const u32 now = call_i(e, fn, s, {l1});
    timestamp_add_bedb70(e, s + 0x10, timestamp_sub_530890(e, now, l2, s + 0x50));
    e.local_release(m);
}

// 00BEE080 BSP_FrameClock_SampleRawTimestamp (thiscall, (out), ret 4) -> out
template <class E>
u32 frameclock_sample_bee080(E& e, u32 s, u32 out) {
    if (e.r8(s + 0x69)) {
        const u32 a = e.r32(s + 0x20), b = e.r32(s + 0x24);
        e.w32(out, a);
        const u32 c = e.r32(s + 0x28);
        e.w32(out + 4, b);
        const u32 d = e.r32(s + 0x2C);
        e.w32(out + 8, c);
        e.w32(out + 0xC, d);
        return out;
    }
    const u32 m = e.local_mark();
    const u32 q = e.local(8);
    imp_v(e, kIatQueryPerformanceCounter, {q});
    const u32 lo = e.r32(q), hi = e.r32(q + 4);
    e.w32(out, lo);
    const u32 fl = e.r32(s + 0x60);
    e.w32(out + 4, hi);
    const u32 fh = e.r32(s + 0x64);
    e.w32(out + 8, fl);
    e.w32(out + 0xC, fh);
    e.local_release(m);
    return out;
}

// 00BEDBD0 BSP_FrameClock_Initialize (thiscall, ret 0) -> eax of the 2nd vcall 8.
template <class E>
u32 frameclock_init_bedbd0(E& e, u32 s) {
    e.w8(s + 0x68, 0);
    e.w32(s + 8, 0);
    e.w32(s + 0xC, 0);
    imp_v(e, kIatQueryPerformanceFrequency, {s + 0x60});
    const u32 m = e.local_mark();
    const u32 q = e.local(8);
    imp_v(e, kIatQueryPerformanceCounter, {q});
    const u32 lo = e.r32(q), hi = e.r32(q + 4), fl = e.r32(s + 0x60), fh = e.r32(s + 0x64);
    e.w32(s + 0x10, lo);
    e.w32(s + 0x14, hi);
    e.w32(s + 0x18, fl);
    const u32 f1 = vfn(e, s, 8);
    e.w32(s + 0x1C, fh);
    call_v(e, f1, s, {});
    const u32 r = call_i(e, vfn(e, s, 8), s, {});
    e.local_release(m);
    return r;
}

// 00BEDFB0 BSP_FrameClock_Construct (thiscall, ret 0) -> this. The exe SEH frame (unwind state only, no catch) is not
// rebuilt (same as scene_lod HOOK_NOTES): the base ctor 0xBEDE00 stays in the exe.
template <class E>
u32 frameclock_construct_bedfb0(E& e, u32 s) {
    call_v(e, ::game::exe::fn::app::BSP_FrameClockBase_Construct, s, {});
    e.w32(s + 4, 0);
    e.w32(s, ::game::exe::var::rdata::rdata_D68D50);
    static const u8 zero[] = {0x08, 0x0C, 0x10, 0x14, 0x1C};
    for (u8 o : zero) e.w32(s + o, 0);
    e.w32(s + 0x18, 1);
    e.w32(s + 0x28, 1);
    e.w32(s + 0x20, 0); e.w32(s + 0x24, 0); e.w32(s + 0x2C, 0);
    e.w32(s + 0x38, 1);
    e.w32(s + 0x30, 0); e.w32(s + 0x34, 0); e.w32(s + 0x3C, 0);
    e.w32(s + 0x48, 1);
    e.w32(s + 0x40, 0); e.w32(s + 0x44, 0); e.w32(s + 0x4C, 0);
    e.w32(s + 0x58, 1);
    e.w32(s + 0x50, 0); e.w32(s + 0x54, 0); e.w32(s + 0x5C, 0);
    e.w8(s + 0x68, 0);
    e.w8(s + 0x69, 0);
    frameclock_init_bedbd0(e, s);
    return s;
}

}  // namespace appc
