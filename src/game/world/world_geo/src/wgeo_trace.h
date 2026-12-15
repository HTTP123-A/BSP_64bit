// wgeo_trace.h - NativeTraceline point ring (port_world_geo_1211, 11/12/2026). CHUA THU trong game.
// Reverse: capstone (asm\00af22b0_*.asm, 00af2630_*.asm); vanilla == hybrid bytes for both (the hybrid exe patches only
// 00AF26A0 FillAndSubmitGeometry and 00B55780, not these).
#pragma once
#include "wgeo_env.h"
#include "n3_scene_cull.h"

namespace wgeo {

namespace sc3 = n64::n3::scene_cull;
template <class R> constexpr sc3::Precision prec3() { return sizeof(R) == 8 ? sc3::Precision::PC53 : sc3::Precision::PC24; }

// traceline (ECX):  +184 desc*  (+14 float width0, +20 i32 ring size N, +24 float segment length)
//                   +188 rec*   (20-byte records {x, y, z, f0C width, f10 time})   +18C i32 head   +190 i32 count
//                   +194 u8 frozen   +195 u8 hidden
// The negative time is written as SSE `-0.0f - t` (subss with the constant 0xD7A208 = -0.0).
template <class E>
inline void trace_put_point(E& e, u32 self, u32 slot, u32 p, float t) {
    const u32 rec = e.r32(self + 0x188) + 20 * slot;
    e.w32(rec, x87copy(e.r32(p)));
    e.w32(rec + 4, x87copy(e.r32(p + 4)));
    e.w32(rec + 8, x87copy(e.r32(p + 8)));
    volatile float mz = -0.0f;   // keep the subtraction (not folded into a negation): -0 - (-0) = +0
    e.wf(e.r32(self + 0x188) + 20 * slot + 0x10, mz - t);
    e.w32(e.r32(self + 0x188) + 20 * slot + 0xC, x87copy(e.r32(e.r32(self + 0x184) + 0x14)));
}

// ---------------------------------------------------------------- 00AF22B0 BSP_NativeTraceline_AppendPoint
// ECX = traceline, EDX = const float3* p, stack: float t; ret 4 (MSVC __fastcall shape).
// Empty: first record. Else: drop the live tail point (count-1, unless count == 1), fill straight segments of
// desc+24 length from the last kept point towards p (time and width interpolated), then append p; the ring advances
// head when full.
template <class R, class E>
void trace_append_af22b0_t(E& e, u32 self, u32 p, u32 tb) {
    const float t = fbits(tb);
    u32 desc = e.r32(self + 0x184);
    i32 cnt = (i32)e.r32(self + 0x190);
    if (cnt == (i32)e.r32(desc + 0x20) || e.r8(self + 0x194) || e.r8(self + 0x195)) return;
    if (cnt == 0) {
        // AF22ED: count = 1 first, then the record at head
        e.w32(self + 0x190, 1);
        trace_put_point(e, self, e.r32(self + 0x18C), p, t);
        return;
    }
    i32 j;
    if (cnt == 1) {
        j = (i32)e.r32(self + 0x18C);
    } else {
        const i32 N = (i32)e.r32(desc + 0x20);
        j = (N + cnt + (i32)e.r32(self + 0x18C) - 2) % N;
        e.w32(self + 0x190, (u32)(cnt - 1));
    }
    const u32 pr = e.r32(self + 0x188) + 20 * (u32)j;
    const float p0x = x87copy_f(e.r32(pr)), p0y = x87copy_f(e.r32(pr + 4)), p0z = x87copy_f(e.r32(pr + 8));
    const u32 c_b = e.r32(pr + 0xC), t_b = e.r32(pr + 0x10);   // movss: raw bits
    const float dx = st<R>((R)e.rf(p) - (R)p0x), dy = st<R>((R)e.rf(p + 4) - (R)p0y), dz = st<R>((R)e.rf(p + 8) - (R)p0z);
    const float len = sc3::Length3(dx, dy, dz, prec3<R>());   // 00419440 (ported in N3)
    const R lenr = (R)len;
    const float ux = st<R>((R)dx / lenr), uy = st<R>((R)dy / lenr), uz = st<R>((R)dz / lenr);
    const i32 n = ftol2((double)(lenr / (R)e.rf(desc + 0x24)));
    if (n > 0) {
        const double dT = (double)(-(R)t - (R)fbits(t_b));   // fchs, fsub, FSTP qword
        const R c = (R)fbits(c_b);
        i32 i = 0;
        do {
            ++i;
            const float s = st<R>(mul_fi<R>((R)e.rf(desc + 0x24), i));
            e.w32(self + 0x190, e.r32(self + 0x190) + 1);
            j = (j + 1) % (i32)e.r32(desc + 0x20);
            const float frac = st<R>((R)s / lenr);
            const float ox = st<R>((R)ux * (R)s), oy = st<R>((R)uy * (R)s), oz = st<R>((R)s * (R)uz);
            const float nx = st<R>((R)ox + (R)p0x), ny = st<R>((R)oy + (R)p0y), nz = st<R>((R)oz + (R)p0z);
            const u32 rec = e.r32(self + 0x188) + 20 * (u32)j;
            e.wf(rec, nx);
            e.wf(rec + 4, ny);
            e.wf(rec + 8, nz);
            const float tt = st<R>((R)dT * (R)frac + (R)fbits(t_b));
            e.wf(e.r32(self + 0x188) + 20 * (u32)j + 0x10, tt);
            const R w0 = (R)e.rf(e.r32(self + 0x184) + 0x14);
            const float ww = st<R>((w0 - c) * (R)frac + c);
            e.wf(e.r32(self + 0x188) + 20 * (u32)j + 0xC, ww);
            desc = e.r32(self + 0x184);
            const i32 N = (i32)e.r32(desc + 0x20);
            if ((i32)e.r32(self + 0x190) == N) {
                const i32 h = ((i32)e.r32(self + 0x18C) + 1) % N;
                e.w32(self + 0x190, e.r32(self + 0x190) - 1);
                e.w32(self + 0x18C, (u32)h);
            }
        } while (i < n);
    }
    e.w32(self + 0x190, e.r32(self + 0x190) + 1);
    const i32 slot = (j + 1) % (i32)e.r32(e.r32(self + 0x184) + 0x20);
    trace_put_point(e, self, (u32)slot, p, t);
    const i32 N = (i32)e.r32(e.r32(self + 0x184) + 0x20);
    const i32 c2 = (i32)e.r32(self + 0x190);
    if (c2 == N) {
        const i32 h = ((i32)e.r32(self + 0x18C) + 1) % N;
        e.w32(self + 0x190, (u32)(c2 - 1));
        e.w32(self + 0x18C, (u32)h);
    }
}
template <class E>
void trace_append_af22b0(E& e, u32 self, u32 p, u32 tb) {
    if (pc_mode() == PC53) trace_append_af22b0_t<double>(e, self, p, tb);
    else trace_append_af22b0_t<float>(e, self, p, tb);
}

// ---------------------------------------------------------------- 00AF2630 BSP_NativeTraceline_SetPoint
// thiscall(traceline) (const float3* p, float t) ret 8: FLD/FSTP copy of t, tail into AppendPoint (EDX = p).
template <class E>
void trace_set_point_af2630(E& e, u32 self, u32 p, u32 tb) { trace_append_af22b0(e, self, p, x87copy(tb)); }

}  // namespace wgeo
