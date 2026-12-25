// mr_rules4_solve.h - luot 4 part "solve" (port_mission_rules_1211 turn 4, 11/12/2026). CHUA THU trong game.
// 0094A140 BSP_SpawnRequest_SolvePlacement (fn 68), x87 placement solver. Included after mr_rules.h (r24/xadd/xmul/
// call_x/fcopy). Children stay in the exe and are called through their address:
//   8F8680 SpawnRefFrame_GetMatrix (ecx = this+10 -> eax = float[16]), 419440 Vector3f_Length (ecx -> ST0),
//   B646E0 Matrix_BuildRotationY (fastcall ecx = out, edx = &angle; returns ecx: `mov eax, ecx` at B646E7 - the port
//   reads the out buffer), 413920 Matrix_Multiply4x4 (ecx = A, out, B; ret 8, eax = out), 432650 GlobalConfig,
//   414DB0 EntityPose_RefreshWorld, 941350 SpawnRequest_MemberCount, 949300 SpawnRequest_TryFrame (fn 34, ret 8),
//   vt+18 of the first member class, BF6713 invalid_param.
// The exe stack frame (sub esp, 360h, offsets after the 4 register pushes) is mirrored by ONE local block of 0x370
// bytes at the same offsets: every pointer handed to a child points at the same slot as in the exe.
// x87: template R = float (PC24) / double (PC53) by the caller CW (MR_ENTER); r24 keeps the wide exponent at PC24.
#pragma once
#include "mr_rules.h"

namespace mr {
namespace solve94a {

constexpr u32 kFrame = 0x370;                                                // the 0x360 and the 4 pushes below which the exe counts its offsets: the matrix at 330 ends at 370

template <class R> inline double xdiv(double a, double b) { return sizeof(R) == 4 ? r24(a / b) : a / b; }
template <class R> inline double xsub(double a, double b) { return xadd<R>(a, -b); }

template <class E>
inline void copy16(E& e, u32 dst, u32 src) {
    for (u32 k = 0; k < 16; ++k) e.w32(dst + 4 * k, e.r32(src + 4 * k));
}
// B646E0 into F+buf with angle slot F+slot, then movss copy of the 16 floats to F+dst
template <class E>
inline void rot_y(E& e, u32 F, u32 dst, u32 buf, u32 slot, u32 angle) {
    e.w32(F + slot, angle);
    call_x(e, ::game::exe::fn::matrix::buildRotationY, F + buf, F + slot, {}, RET_VOID);
    copy16(e, F + dst, F + buf);
}
// translation matrix at F+D0: identity, [14] (row 3 z) = z
template <class E>
inline void trans_z(E& e, u32 F, u32 z) {
    for (u32 k = 0; k < 16; ++k) e.w32(F + 0xD0 + 4 * k, (k % 5 == 0) ? 0x3F800000u : 0u);
    e.w32(F + 0xD0 + 0x38, z);
}
// three chained 413920 calls: ecx of the next = eax of the previous (as the exe)
template <class E>
inline u32 mul3(E& e, u32 F, u32 a, u32 o1, u32 b1, u32 o2, u32 b2, u32 o3, u32 b3) {
    u32 r = call_i(e, ::game::exe::fn::ship::multiplied, F + a, {F + o1, F + b1});
    r = call_i(e, ::game::exe::fn::ship::multiplied, r, {F + o2, F + b2});
    return call_i(e, ::game::exe::fn::ship::multiplied, r, {F + o3, F + b3});
}
// vector at this+4 (16-byte elements) must not be empty, then vt+18(k) of element 0's object -> al
template <class E>
inline u32 first_class_vt18(E& e, u32 s, u32 k) {
    const u32 b = e.r32(s + 4);
    if (b == 0 || ((i32)(e.r32(s + 8) - b) >> 4) == 0) invalid_param(e);
    const u32 c = e.r32(e.r32(s + 4));
    return call_i(e, vfn(e, c, 0x18), c, {k}) & 0xFF;
}
// 94B1FF / 94B542: member count != 0 and class kind 6 -> frame row 3 y (L20C) = 0; then TryFrame(L1D8, &L158).
// true = request done ([this+C0] set)
template <class E>
inline bool try_commit(E& e, u32 s, u32 F) {
    if (call_i(e, ::game::exe::fn::other::fn_941350, s, {}) != 0 && first_class_vt18(e, s, 6)) e.w32(F + 0x20C, 0);
    call_i(e, ::game::exe::fn::app::BSP_SpawnRequest_TryFrame, s, {F + 0x1D8, F + 0x158});
    return e.r8(s + 0xC0) != 0;
}

// 94A6E9..94B1FE: push the candidate frame away from own-side entities ([[Game+19CC]+13C] list) that are closer
// than GlobalConfig+2E0 (planar, |dy| < 500), stepping L2C by -GlobalConfig+2E4; at most 12 passes, stops when a
// pass changes nothing. Frame = rotY(L1C) * T(L2C + L20) * rotY(L150) * M.
template <class R, class E>
void avoid(E& e, u32 s, u32 F, u32 c20, u32 a1C, u32 a150) {
    copy16(e, F + 0x110, F + 0x1D8);
    u32 cfg = call_i(e, ::game::exe::fn::score::settings, 0, {});
    const float d = fbits(fcopy(e.r32(cfg + 0x2E0)));
    u32 l2c = 0;              // float bits
    u32 l154 = ::game::exe::floatBits(-1.0f);   // -1.0f
    const float lim2 = (float)xmul<R>((double)d, (double)d);
    for (i32 cnt = 12;;) {
        if (fbits(l154) == fbits(l2c)) break;   // fucompi + lahf/jnp: ordered equal
        l154 = l2c;
        rot_y(e, F, 0x50, 0x2F0, 0x180, a150);
        const float z = (float)xadd<R>((double)fbits(l2c), (double)fbits(c20));
        trans_z(e, F, bitsf(z));
        rot_y(e, F, 0x90, 0x270, 0x17C, a1C);
        copy16(e, F + 0x110, mul3(e, F, 0x90, 0x2B0, 0xD0, 0x330, 0x50, 0x230, 0x198));
        for (u32 n = e.r32(e.r32(e.r32(G_GAME) + 0x19CC) + 0x13C); n; n = e.r32(n + 4)) {
            const u32 o = e.r32(n + 8);
            if (e.r32(o + 0x54) != e.r32(s + 0x78)) continue;
            if (e.r8(o + 0xC8) == 0) {
                if (e.r32(o + 0x3C)) call_v(e, ::game::exe::fn::entity::refreshWorld, e.r32(o + 0x3C), {});
                u32 src = o + 0x74;
                if (e.r32(o + 0x3C)) src = call_i(e, ::game::exe::fn::ship::multiplied, o + 0x74, {F + 0x2B0, e.r32(o + 0x3C) + 0xCC});
                for (u32 k = 0; k < 16; ++k) e.w32(o + 0xCC + 4 * k, fcopy(e.r32(src + 4 * k)));
                e.w8(o + 0xC8, 1);
                e.w8(o + 0x10C, 0);
            }
            const double y = (double)fbits(fcopy(e.r32(o + 0x100)));
            const double x = (double)e.rf(o + 0xFC), zz = (double)e.rf(o + 0x104);
            const double fy = (double)e.rf(F + 0x144);
            const float dy = (float)xsub<R>(y, fy);
            if (!(500.0f > fbits(bitsf(dy) & 0x7FFFFFFFu))) continue;
            const double dx = (double)(float)xsub<R>(x, (double)e.rf(F + 0x140));
            const double dy0 = (double)(float)(fy - fy);   // fsubr st0, st0: 0 (NaN for inf/NaN)
            const double dz = (double)(float)xsub<R>(zz, (double)e.rf(F + 0x148));
            const double s2 = xadd<R>(xmul<R>(dx, dx), xmul<R>(dy0, dy0));
            const float d2 = (float)xadd<R>(s2, xmul<R>(dz, dz));
            if (!(lim2 > d2)) continue;
            cfg = call_i(e, ::game::exe::fn::score::settings, 0, {});
            l2c = bitsf((float)xsub<R>((double)fbits(l2c), (double)e.rf(cfg + 0x2E4)));
            rot_y(e, F, 0x50, 0x2B0, 0x15C, a150);
            const float z2 = (float)xadd<R>((double)fbits(l2c), (double)fbits(c20));
            trans_z(e, F, bitsf(z2));
            rot_y(e, F, 0x90, 0x2F0, 0x184, a1C);
            copy16(e, F + 0x110, mul3(e, F, 0x90, 0x330, 0xD0, 0x230, 0x50, 0x270, 0x198));
        }
        if (--cnt <= 0) break;
    }
    copy16(e, F + 0x1D8, F + 0x110);
}

// 1/|row| scaling of the 3 basis rows of M (L198): 419440 -> FSTP, > 0 ? 1/len : 0, row *= inv (FSTP each)
template <class R, class E>
void normalize_rows(E& e, u32 F) {
    for (u32 r = 0; r < 3; ++r) {
        const u32 v = F + 0x198 + 0x10 * r;
        const float len = (float)call_d(e, ::game::exe::fn::other::BSP_Vector3f_Length, v, {});
        const float inv = len > 0.0f ? (float)xdiv<R>(1.0, (double)len) : 0.0f;
        for (u32 k = 0; k < 3; ++k) e.wf(v + 4 * k, (float)xmul<R>((double)e.rf(v + 4 * k), (double)inv));
    }
}

template <class R, class E>
void solve_t(E& e, u32 s) {
    const u32 mk = e.local_mark();
    const u32 F = e.local(kFrame);
    e.w32(F + 0x158, 0);
    copy16(e, F + 0x198, call_i(e, ::game::exe::fn::spawnRefFrame::getMatrix, s + 0x10, {}));
    normalize_rows<R>(e, F);
    // arc [a, b] = this+68 / +6C: centre h, half width hw
    const double a = (double)fbits(fcopy(e.r32(s + 0x68)));
    const double b = (double)fbits(fcopy(e.r32(s + 0x6C)));
    const float h = (float)xmul<R>(xadd<R>(a, b), 0.5);
    const float dw = (float)xsub<R>(b, a);
    const float w = dw > 0.0f ? dw : -0.0f - dw;
    const bool flag = e.r32(e.r32(G_GAME) + 0x1FE4) != 0;
    const float hw = (float)xmul<R>(0.5, (double)w);
    float c = fbits(fcopy(e.r32(s + 0x70)));   // radius L20, steps of 250 up to this+74
    if (!(e.rf(s + 0x74) >= c)) { e.local_release(mk); return; }
    for (;;) {
        const float p = (float)xmul<R>((double)c, (double)hw);   // half arc length L14 / L30
        float q = 0.0f;                                          // L48
        if (p >= 0.0f) {
            for (;;) {
                const double t = xdiv<R>((double)q, (double)c);
                const float lo = (float)xsub<R>((double)h, t);   // L14
                const float hi = (float)xadd<R>(t, (double)h);   // L1C
                const float nhi = -0.0f - hi;                    // L150 / L194
                rot_y(e, F, 0x90, 0x330, 0x194, bitsf(nhi));
                trans_z(e, F, bitsf(c));
                rot_y(e, F, 0x50, 0x230, 0x190, bitsf(hi));
                mul3(e, F, 0x50, 0x2F0, 0xD0, 0x270, 0x90, 0x1D8, 0x198);
                if (first_class_vt18(e, s, 0xF) && flag) avoid<R>(e, s, F, bitsf(c), bitsf(hi), bitsf(nhi));
                if (try_commit(e, s, F)) { e.local_release(mk); return; }
                if (q > 0.0f) {   // mirrored candidate h - q/c
                    rot_y(e, F, 0x50, 0x2B0, 0x178, bitsf(-0.0f - lo));
                    trans_z(e, F, bitsf(c));
                    rot_y(e, F, 0x90, 0x2F0, 0x188, bitsf(lo));
                    mul3(e, F, 0x90, 0x230, 0xD0, 0x270, 0x50, 0x1D8, 0x198);
                    if (try_commit(e, s, F)) { e.local_release(mk); return; }
                }
                q = (float)xadd<R>((double)q, 250.0);
                if (!((double)p >= (double)q)) break;
            }
        }
        c = (float)xadd<R>((double)c, 250.0);
        if (!(e.rf(s + 0x74) >= c)) break;
    }
    e.local_release(mk);
}

}  // namespace solve94a

// 0094A140 SpawnRequest_SolvePlacement (thiscall, no stack args, ret): walks radius this+70..+74 (step 250) and
// arc offsets 0..radius*|b-a|/2 (step 250, both sides of the centre angle) and hands each candidate frame to
// TryFrame until it sets [this+C0].
template <class E>
void spawn_solve_94a140(E& e, u32 s) {
    if (pc_mode() == PC53) solve94a::solve_t<double>(e, s);
    else solve94a::solve_t<float>(e, s);
}

}  // namespace mr
