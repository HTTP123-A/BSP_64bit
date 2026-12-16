// appc_stats.h - app_core: profiler end-of-frame ring + frame stats (FPS) accumulation.
// port_app_core_1211 (claude3, 11/12/2026). CHUA THU trong game. Translated from bsp_vanilla.exe (capstone, asm\*.asm).
// x87 rule: values that the exe keeps in a register between ops are computed in R (float = PC24, double = PC53);
// fild of an int64 / int32 is exact in the exe: the port divides in double first ((double)int64 exact for |x| < 2^53),
// then rounds to R -> at PC24 a rare double rounding (<= 1 ulp), inside the harness threshold (--ulp 4).
#pragma once
#include "appc_env.h"

namespace appc {

// int64 / double (fild qword; fdiv st(2)) rounded to R
template <class R> inline R qdiv(int64_t q, double f) { return (R)((double)q / f); }
// int32 / R (fidivr / fild dword + fdiv): exact int in float when |n| <= 2^24
template <class R> inline R idiv(i32 n, R d) {
    if (sizeof(R) == 4 && (n > (1 << 24) || n < -(1 << 24))) return (R)((double)n / (double)d);
    return (R)n / d;
}

// 00BE34D0 BSP_Profiler_EndFrame (thiscall Profiler*, ret 0). eax = (slot + 1) / 20 (idiv quotient, left in EAX).
// Profiler: +04 float scale  +0C i32 ring slot (0..19)  +14 Record[] (40 bytes: +00 i64 total, +10 i64 start,
//   +18 i64 end, +20 u32, +24 u32 count)  +18 float hist[slot + 20*i]  +1C float hist2[...]  +20 float last[i]
//   +28 Entry[] (28 bytes: +14 u32 count, +18 float).
// Globals: E15118 + 109CF18 = record count, 109D014 = reference record index, 109DB48 = double tick frequency.
template <class R, class E>
u32 profiler_endframe_be34d0(E& e, u32 s) {
    i32 i = 1;
    if ((i32)(e.r32(::game::exe::var::data::data_E15118) + e.r32(::game::exe::var::data::data_109CF18)) > 1) {
        double f;
        {
            const u32 lo = e.r32(::game::exe::var::data::data_109DB48), hi = e.r32(::game::exe::var::data::data_109DB4C);
            const u64 b = (u64)lo | ((u64)hi << 32);
            std::memcpy(&f, &b, 8);
        }
        const R c = (R)0.05000000074505806;
        u32 k = 0x1C, eo = 0x28, so = 0x14;
        do {
            const u32 recs = e.r32(s + 0x14);
            e.w32(k + e.r32(s + 0x28) + 0x14, e.r32(recs + eo + 0x24));
            const u32 r2 = e.r32(s + 0x14);
            const int64_t tot = (int64_t)((u64)e.r32(r2 + eo) | ((u64)e.r32(r2 + eo + 4) << 32));
            const u32 a1 = e.r32(s + 0x18) + (e.r32(s + 0xC) + so) * 4u;
            e.wf(a1, st<R>(qdiv<R>(tot, f)));
            const u32 a2 = e.r32(s + 0x18) + (e.r32(s + 0xC) + so) * 4u;
            e.w32(e.r32(s + 0x20) + (u32)i * 4u, x87copy(e.r32(a2)));
            const u32 r3 = e.r32(s + 0x14);
            e.w32(r3 + eo + 0x24, 0);
            e.w32(r3 + eo + 0x20, 0);
            e.w32(r3 + eo, 0);
            e.w32(r3 + eo + 4, 0);
            {
                const u32 ref = e.r32(::game::exe::var::data::data_109D014) * 40u;
                const u32 r4 = e.r32(s + 0x14);
                const u32 bl = e.r32(eo + r4 + 0x10), bh = e.r32(eo + r4 + 0x14);
                const u32 cl = e.r32(r4 + ref + 0x10), ch = e.r32(r4 + ref + 0x14);
                const int64_t d = (int64_t)((((u64)bh << 32) | bl) - (((u64)ch << 32) | cl));
                const u32 a3 = e.r32(s + 0x1C) + (e.r32(s + 0xC) + so) * 4u;
                e.wf(a3, st<R>(qdiv<R>(d, f) / (R)e.rf(s + 4) + c));
            }
            {
                const u32 r5 = e.r32(s + 0x14);
                const u32 bl = e.r32(eo + r5 + 0x18);
                const u32 ref = e.r32(::game::exe::var::data::data_109D014) * 40u;
                const u32 bh = e.r32(eo + r5 + 0x1C);
                const u32 cl = e.r32(r5 + ref + 0x10), ch = e.r32(r5 + ref + 0x14);
                const int64_t d = (int64_t)((((u64)bh << 32) | bl) - (((u64)ch << 32) | cl));
                const u32 ent = e.r32(s + 0x28);
                e.wf(k + 0x1C + ent - 4, st<R>(qdiv<R>(d, f) / (R)e.rf(s + 4) + c));
            }
            k += 0x1C;
            so += 0x14;
            eo += 0x28;
            ++i;
        } while (i < (i32)(e.r32(::game::exe::var::data::data_E15118) + e.r32(::game::exe::var::data::data_109CF18)));
    }
    e.w32(::game::exe::var::data::data_109CF18, 0);
    const i32 v = (i32)(e.r32(s + 0xC) + 1u);
    e.w32(s + 0xC, (u32)(v % 20));
    return (u32)(v / 20);
}

constexpr u32 kFrameStatsCounter = ::game::exe::var::data::data_E18E80;   // ProfilerCounterRecord of the frame-stats screen

// FPS min/max update shared by modes 1 and 2 (fld [+7C]; fcompi; fld [+80]; fcomi)
template <class E>
inline void stats_minmax(E& e, u32 s, float fps) {
    if (e.rf(s + 0x7C) > fps) e.wf(s + 0x7C, fps);
    if (fps > e.rf(s + 0x80)) e.wf(s + 0x80, fps);
}

// 0053C510 BSP_FrameStats_Accumulate (thiscall FrameStats*, ret 0; tail-jumps to Profiler_BeginCounterRecord 0xBE3260)
// FrameStats: +05 u8 enabled  +08 i32 mode (1 = per-system averages + FPS, 2 = FPS over 2 s, 3 = instant FPS)
//   +68/+6C/+70 float sums  +74 float seconds  +78 i32 frames  +7C float min FPS  +80 float max FPS.
// FormatLines (0x53BCC0, text building) stays in the exe.
template <class R, class E>
u32 framestats_accumulate_53c510(E& e, u32 s) {
    call_v(e, ::game::exe::fn::other::BSP_ProfilerCounterRecord_End, kFrameStatsCounter, {});
    const float secs = (float)call_d(e, ::game::exe::fn::mission::PerfCounter_TicksToSeconds, kFrameStatsCounter, {});
    const u32 mode = e.r8(s + 5) ? e.r32(s + 8) : 0;
    if (mode == 1) {
        u32 p = call_i(e, ::game::exe::fn::other::BSP_Profiler_GetInstance, 0, {});
        e.wf(s + 0x68, st<R>((R)e.rf(e.r32(p + 0x20) + e.r32(::game::exe::var::data::data_109D014) * 4u) + (R)e.rf(s + 0x68)));
        p = call_i(e, ::game::exe::fn::other::BSP_Profiler_GetInstance, 0, {});
        e.wf(s + 0x6C, st<R>((R)e.rf(e.r32(p + 0x20) + e.r32(::game::exe::var::data::data_109DB08) * 4u) + (R)e.rf(s + 0x6C)));
        const u32 p1 = call_i(e, ::game::exe::fn::other::BSP_Profiler_GetInstance, 0, {});
        const u32 p2 = call_i(e, ::game::exe::fn::other::BSP_Profiler_GetInstance, 0, {});
        const R a = (R)e.rf(e.r32(p2 + 0x20) + e.r32(::game::exe::var::data::data_109DB34) * 4u);
        const R ab = a + (R)e.rf(e.r32(p1 + 0x20) + e.r32(::game::exe::var::data::data_109DB14) * 4u);
        e.w32(s + 0x78, e.r32(s + 0x78) + 1);
        const i32 cnt = (i32)e.r32(s + 0x78);
        e.wf(s + 0x70, st<R>(ab + (R)e.rf(s + 0x70)));
        const float t = st<R>((R)secs + (R)e.rf(s + 0x74));
        e.wf(s + 0x74, t);
        if (t > 0.25f) {
            const float cf = (float)cnt;   // fild dword; fstp dword (rounded to float)
            const float fps = st<R>((R)cf / (R)t);
            stats_minmax(e, s, fps);
            e.wf(s + 0x68, st<R>((R)e.rf(s + 0x68) / (R)cf));
            e.wf(s + 0x6C, st<R>((R)e.rf(s + 0x6C) / (R)cf));
            e.wf(s + 0x70, st<R>((R)e.rf(s + 0x70) / (R)cf));
            call_v(e, ::game::exe::fn::app::BSP_FrameStats_FormatLines, s, {bitsf(fps)});
            e.w32(s + 0x74, 0);
            e.w32(s + 0x78, 0);
            e.w32(s + 0x68, 0);
            e.w32(s + 0x6C, 0);
            e.w32(s + 0x70, 0);
        }
    } else if (mode == 2) {
        e.w32(s + 0x78, e.r32(s + 0x78) + 1);
        const float t = st<R>((R)secs + (R)e.rf(s + 0x74));
        const i32 cnt = (i32)e.r32(s + 0x78);
        e.wf(s + 0x74, t);
        if (t > 2.0f) {
            const float fps = st<R>(idiv<R>(cnt, (R)t));
            stats_minmax(e, s, fps);
            call_v(e, ::game::exe::fn::app::BSP_FrameStats_FormatLines, s, {bitsf(fps)});
            e.w32(s + 0x74, 0);
            e.w32(s + 0x78, 0);
        }
    } else if (mode == 3) {
        call_v(e, ::game::exe::fn::app::BSP_FrameStats_FormatLines, s, {bitsf(st<R>((R)1.0 / (R)secs))});
    }
    call_v(e, ::game::exe::fn::mission::ProfilerCounterRecord_Reset, kFrameStatsCounter, {});
    return call_i(e, ::game::exe::fn::other::BSP_Profiler_BeginCounterRecord, kFrameStatsCounter, {});
}

}  // namespace appc
