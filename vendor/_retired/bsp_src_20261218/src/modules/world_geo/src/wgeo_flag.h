// wgeo_flag.h - flag cloth (port_world_geo_1211, 11/12/2026). CHUA THU trong game.
// Reverse: capstone (agents\claude3\port_world_geo_1211\asm\00709ef0_*.asm, 0070a450_*.asm), bsp_vanilla == bsp_hybrid bytes.
// Float rule: template R = float (PC24 caller) | double (PC53 caller); every FSTP dword = st<R>(); values kept on the x87
// stack between ops stay R (see the comments: "kept" = not stored). Sum orders follow the exe (only commutative pairs swapped).
#pragma once
#include "wgeo_env.h"

namespace wgeo {

constexpr u32 kCrtSqrt = ::game::exe::fn::libcrt::sqrt;   // _CIsqrt (ST0 -> ST0); the port uses std::sqrt (correctly rounded, then FSTP dword)

// cloth object (ECX):
//   +04 i32 nverts       +18 float3* force      +1C float3* normal     +20 float3 wind
//   +3C i32 width (verts per row)               +40 i32 height (rows)
//   +4C float spring k   +50 float damping k    +54 float velocity drag  +58 float gravity (added to force.y)
//   +5C float rest length horizontal            +60 float rest length vertical

// one spring between vertex a and b (a -> b), rest = rest length. Shared by the horizontal (70A010..70A1F9) and the
// vertical (70A230..70A425) loops: same op sequence, only the temporaries' stack slots differ.
template <class R, class E>
inline void flag_spring(E& e, u32 self, u32 pos, u32 vel, u32 a, u32 b, u32 rest_off) {
    const u32 pa = pos + 12 * a, pb = pos + 12 * b;
    const float dx = st<R>((R)e.rf(pb) - (R)e.rf(pa));
    const float dy = st<R>((R)e.rf(pb + 4) - (R)e.rf(pa + 4));
    const float dz = st<R>((R)e.rf(pb + 8) - (R)e.rf(pa + 8));
    // (dy*dy + dx*dx) + dz*dz, FSTP dword
    const float l2 = st<R>(((R)dy * (R)dy + (R)dx * (R)dx) + (R)dz * (R)dz);
    float len;
    if ((double)l2 > 1e-10) len = std::sqrt(l2);   // fcomi with qword 1e-10; NaN -> jbe -> 0
    else len = 0.0f;
    const float inv = st<R>((R)1.0f / (R)len);     // fld1, fdivrp
    const float ux = st<R>((R)dx * (R)inv);
    const float uy = st<R>((R)dy * (R)inv);
    const float uz = st<R>((R)inv * (R)dz);
    const float ext = st<R>(((R)len - (R)e.rf(self + rest_off)) * (R)e.rf(self + 0x4C));
    const float ex = st<R>((R)ext * (R)ux), ey = st<R>((R)uy * (R)ext), ez = st<R>((R)ext * (R)uz);
    const u32 va = vel + 12 * a, vb = vel + 12 * b;
    const float vx = st<R>((R)e.rf(vb) - (R)e.rf(va));
    const float vy = st<R>((R)e.rf(vb + 4) - (R)e.rf(va + 4));
    const float vz = st<R>((R)e.rf(vb + 8) - (R)e.rf(va + 8));
    const float vd = st<R>(((R)vx * (R)ux + (R)vy * (R)uy) + (R)vz * (R)uz);
    const float g = st<R>((R)vd * (R)e.rf(self + 0x50));
    const float gx = st<R>((R)ux * (R)g), gy = st<R>((R)uy * (R)g), gz = st<R>((R)uz * (R)g);
    const float fx = st<R>((R)gx + (R)ex), fy = st<R>((R)gy + (R)ey), fz = st<R>((R)gz + (R)ez);
    const u32 F = e.r32(self + 0x18);
    const u32 fa = F + 12 * a;
    e.wf(fa, st<R>((R)fx + (R)e.rf(fa)));
    e.wf(fa + 4, st<R>((R)fy + (R)e.rf(fa + 4)));
    e.wf(fa + 8, st<R>((R)e.rf(fa + 8) + (R)fz));
    const u32 fb = e.r32(self + 0x18) + 12 * b;   // re-read +18 (exe reloads it)
    e.wf(fb, st<R>((R)e.rf(fb) - (R)fx));
    e.wf(fb + 4, st<R>((R)e.rf(fb + 4) - (R)fy));
    e.wf(fb + 8, st<R>((R)e.rf(fb + 8) - (R)fz));
}

// ---------------------------------------------------------------- 00709EF0 BSP_FlagCloth_ApplyWind
// thiscall(cloth) (float3* pos, float3* vel) ret 8.
// 1) per vertex: force = n * ((n.W) / |n|^2) (W = wind +20), force.y += +58, force += +54 * vel.
// 2) horizontal springs (row r, col c..c+1), rest +5C; 3) vertical springs (r..r+1, c), rest +60.
template <class R, class E>
void flag_apply_wind_709ef0_t(E& e, u32 self, u32 pos, u32 vel) {
    const i32 n = (i32)e.r32(self + 4);
    for (i32 i = 0; i < n; ++i) {
        const u32 N = e.r32(self + 0x1C) + 12 * (u32)i;
        const R nx = (R)e.rf(N), ny = (R)e.rf(N + 4), nz = (R)e.rf(N + 8);
        // (ny*W.y + W.x*nx) + nz*W.z  -> FSTP dword
        const float d = st<R>((ny * (R)e.rf(self + 0x24) + (R)e.rf(self + 0x20) * nx) + nz * (R)e.rf(self + 0x28));
        const float l2 = st<R>((ny * ny + nx * nx) + nz * nz);
        const float q = st<R>((R)d / (R)l2);
        const float tx = st<R>(nx * (R)q), ty = st<R>(ny * (R)q), tz = st<R>((R)q * (R)e.rf(N + 8));
        const u32 F = e.r32(self + 0x18) + 12 * (u32)i;
        e.wf(F, tx);
        e.wf(F + 4, ty);
        e.wf(F + 8, tz);
        const u32 F2 = e.r32(self + 0x18) + 12 * (u32)i;   // +18 reloaded
        e.wf(F2 + 4, st<R>((R)e.rf(self + 0x58) + (R)e.rf(F2 + 4)));
        const u32 F3 = e.r32(self + 0x18) + 12 * (u32)i;
        const float k = x87copy_f(e.r32(self + 0x54));
        const u32 V = vel + 12 * (u32)i;
        const float ax = st<R>((R)e.rf(V) * (R)k), ay = st<R>((R)e.rf(V + 4) * (R)k), az = st<R>((R)k * (R)e.rf(V + 8));
        e.wf(F3, st<R>((R)e.rf(F3) + (R)ax));
        e.wf(F3 + 4, st<R>((R)ay + (R)e.rf(F3 + 4)));
        e.wf(F3 + 8, st<R>((R)e.rf(F3 + 8) + (R)az));
    }
    const i32 h = (i32)e.r32(self + 0x40);
    for (i32 r = 0; r < h; ++r) {
        // exe tests width-1 at the row head (computed before the row loop / at the end of the previous row)
        if ((i32)e.r32(self + 0x3C) - 1 <= 0) continue;
        for (i32 c = 0; c < (i32)e.r32(self + 0x3C) - 1; ++c) {
            const i32 w = (i32)e.r32(self + 0x3C);
            const u32 a = (u32)(w * r + c);
            flag_spring<R>(e, self, pos, vel, a, a + 1, 0x5C);
        }
    }
    for (i32 r = 0; r < (i32)e.r32(self + 0x40) - 1; ++r) {
        if ((i32)e.r32(self + 0x3C) <= 0) continue;
        for (i32 c = 0; c < (i32)e.r32(self + 0x3C); ++c) {
            const i32 w = (i32)e.r32(self + 0x3C);
            flag_spring<R>(e, self, pos, vel, (u32)(w * r + c), (u32)(w * (r + 1) + c), 0x60);
        }
    }
}
template <class E>
void flag_apply_wind_709ef0(E& e, u32 self, u32 pos, u32 vel) {
    if (pc_mode() == PC53) flag_apply_wind_709ef0_t<double>(e, self, pos, vel);
    else flag_apply_wind_709ef0_t<float>(e, self, pos, vel);
}

// ---------------------------------------------------------------- 0070A450 BSP_FlagCloth_Integrate
// thiscall(cloth) (float3* outVel, float3* outPos, float3* vel, float3* pos, float3* force, float dt) ret 0x18.
// per i < +04: outVel = vel + force*dt; s = ((i % width) / (width-1)) * dt; outPos = pos + s * (+18)[i].
// (+18 is the force array that ApplyWind filled; the exe reads it as the per-vertex velocity source here.)
// The exe overwrites its own dt stack slot with temporaries (callee area, not visible to the caller after ret).
template <class R, class E>
void flag_integrate_70a450_t(E& e, u32 self, u32 ovel, u32 opos, u32 vel, u32 pos, u32 force, u32 dtb) {
    const i32 n = (i32)e.r32(self + 4);
    if (n <= 0) return;
    const R dt = (R)fbits(dtb);   // kept on the x87 stack for the whole loop (FLD dword: exact)
    for (i32 i = 0; i < n; ++i) {
        const u32 f = force + 12 * (u32)i, v = vel + 12 * (u32)i;
        const float fx = st<R>((R)e.rf(f) * dt), fy = st<R>((R)e.rf(f + 4) * dt), fz = st<R>((R)e.rf(f + 8) * dt);
        const float nvx = st<R>((R)e.rf(v) + (R)fx), nvy = st<R>((R)e.rf(v + 4) + (R)fy), nvz = st<R>((R)e.rf(v + 8) + (R)fz);
        const u32 ov = ovel + 12 * (u32)i;
        e.wf(ov, nvx);
        e.wf(ov + 4, nvy);
        e.wf(ov + 8, nvz);
        const i32 w = (i32)e.r32(self + 0x3C);
        const i32 col = i % w;            // idiv: width 0 = #DE in the exe as well
        const float ratio = st<R>((R)col / (R)(w - 1));   // fild / fidiv (ints < 2^24 exact in float)
        const float s = st<R>((R)ratio * dt);
        const u32 src = e.r32(self + 0x18) + 12 * (u32)i;
        const float sx = st<R>((R)s * (R)e.rf(src)), sy = st<R>((R)e.rf(src + 4) * (R)s), sz = st<R>((R)s * (R)e.rf(src + 8));
        const u32 p = pos + 12 * (u32)i;
        const float px = st<R>((R)e.rf(p) + (R)sx), py = st<R>((R)e.rf(p + 4) + (R)sy), pz = st<R>((R)e.rf(p + 8) + (R)sz);
        const u32 op = opos + 12 * (u32)i;
        e.wf(op, px);
        e.wf(op + 4, py);
        e.wf(op + 8, pz);
    }
}
template <class E>
void flag_integrate_70a450(E& e, u32 self, u32 ovel, u32 opos, u32 vel, u32 pos, u32 force, u32 dtb) {
    if (pc_mode() == PC53) flag_integrate_70a450_t<double>(e, self, ovel, opos, vel, pos, force, dtb);
    else flag_integrate_70a450_t<float>(e, self, ovel, opos, vel, pos, force, dtb);
}

}  // namespace wgeo
