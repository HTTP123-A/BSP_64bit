// phy_port6_c7df4f0.h - luot 6 port_physics_1211. Dich tu ma may bsp_vanilla.exe (capstone). CHUA THU trong game.
//
// 007DF4F0 BSP_PlaneNeighbours_InsertCollisionBands(pilot) thiscall ret 4 (void). self = danh sach lang gieng cua 1 may
// bay: self[4] = may bay + 310h (pl = self[4] - 310h, 0 neu null), self[30h] = mang con tro, self[34h] = so phan tu.
// pilot (edi) = bo dai tranh va cham (PilotAvoidBands): +4 dai X, +CCh dai Y, +25Ch float, +260h bo qua, +26Ch co.
//  0. (pl+72Ch).vt+38h() == 0 && pl[900h] != 6 -> thoat; self[34h] == 0 -> thoat.
//  1. cls = pl[538h][50h]: limx = max(cls.34, -cls.28) * 1.2 ; limy = max(cls.38, -cls.2C) * 1.5.
//     P0 = pl.pos (+FCh), V0 = pl.vt+34h (van toc), spd = pl.vt+38h.
//  2. Ma tran nghich M (khung "nhin theo huong bay"):
//     spd > 10 && |pl+B04h| / spd > 0.1: f = Norm(V0 + pl[B04h]); z = Norm(pl+CCh); |f.z| < 0.99 -> M0 = I, hang 2 = f,
//        hang 0 = z, 85D770 OrthonormalizeFromRowZ, hang 3 = P0, inv = B632D0 InvertGeneral; khac inv = 414E10(pl).
//     khac: pl.b[10Ch] == 0 -> 414DB0, b[10Ch] = 1, B63D50(pl+110h; pl+CCh); inv = pl+110h.
//     M = copy(inv) (4134F0).
//  3. Moi o = self[30h][i] (o != 0, o != pilot[260h]); het vong doc lai self[30h]/[34h] moi lan (nhu exe):
//     o.vt+5Ch(0Fh) != 0 (may bay): nb_plane; khac: nb_other. Chi tiet o comment tung ham.
// Ham con goi qua exe (chua port, giu dung thu tu/thanh ghi): 414DB0, 42B2F0 (ecx = vec -> st0), 419510 (ecx = out,
// edx = in), 4134F0, 85D770, B632D0 (ecx out, edx in), 414E10, B63D50 (ecx, edx), 4142E0, 42D0D0 (ecx out, edx in,
// M, 0), 415620 (ecx = &v, edx = &lo, [&hi]), 415550 (ecx, edx), 419010 (5 float stdcall), 99B790 (ecx = dai, 2 float),
// 816410, 414D10 (ecx out, edx in, M), 42D7E0, vcall vt+34h/38h/5Ch.
// Khung: e.local(290h) = anh khung stack exe (offset = [esp+X] sau 3 push), chi dung cho du lieu truyen theo dia chi.
#pragma once
#include "phy_math.h"
#include "phy_port5.h"

namespace phy {

namespace p6c7df4f0 {
inline double xr(double v) { return pc_mode() == PC24 ? (double)(float)v : v; }   // 1 phep x87 theo PC
template <class E>
inline CallRet cr(E& e, u32 t, u32 ecx, u32 edx, std::initializer_list<u32> a, int kind) {
    return e.call(t, ecx, a.begin(), (int)a.size(), kind, edx);
}
template <class E> inline void cp_raw(E& e, u32 d, u32 s, u32 n) {   // movss
    for (u32 i = 0; i < n; ++i) e.w32(d + 4 * i, e.r32(s + 4 * i));
}
template <class E> inline void cp_x87(E& e, u32 d, u32 s, u32 n) {   // fld/fstp dword
    for (u32 i = 0; i < n; ++i) e.w32(d + 4 * i, x87copy(e.r32(s + 4 * i)));
}
inline u32 xf(float f) { return x87copy(bitsf(f)); }
template <class E> inline float dot3(E& e, u32 a, u32 b) {   // (a0*b0 + a1*b1) + a2*b2, moi phep 1 lan lam tron
    const double p1 = xr((double)e.rf(a + 4) * e.rf(b + 4));
    const double p0 = xr((double)e.rf(a) * e.rf(b));
    return st(xr(xr(p0 + p1) + xr((double)e.rf(a + 8) * e.rf(b + 8))));
}
constexpr u32 kLen = ::game::exe::fn::math::length, kInterp = ::game::exe::fn::math::rampThroughTwo, kBand = ::game::exe::fn::planes::BSP_PilotAvoidBands_Insert, kRefresh = ::game::exe::fn::entity::refreshWorld, kTDir = ::game::exe::fn::entity::intoWorld;

// ---- o la may bay (7DF9AF..7DFE85). B = khung, pl = may bay minh, o = lang gieng, pv = pilot (edi).
//  P' = 4142E0(ecx = o.pos; out B+34h, M) (diem trong khung M), RV = 42D0D0(o.vel - V0; M, 0).
//  dot2 = P'.RV >= 0 -> bo. dist = |P'|, R = o[538h][500h] + pl[538h][500h], rsc = 415620 clamp(|RV|, 2, 80).
//  dist > R: rsc < 1e-4 hoac (dist-R)/rsc > 5 -> bo; tt = -dot2/rsc^2, dmin = |P' + RV*tt|.
//  ratio = dmin/R; k = 419010(.8,1.25,1.6,0,ratio) * 419010(.5,1.6,5,0,tt) (- 0.5 neu P'.z < 0); k <= 0 -> bo.
//  d = max(R, dmin); x = P'.x/d, y = P'.y/d: dai X [x-k, x+k], dai Y [y-k, y+k] -> 99B790 (roi co |= 2) theo dieu kien
//  chong lan; x,y trong (-0.3, 0.3) + rsc < 35 + P'.z > 0 + tt < 2 -> pv[25Ch] = 419010(3,1,15,-1,rsc).
template <class E> void nb_plane(E& e, u32 B, u32 pl, u32 o, u32 pv) {
    if (e.r8(o + 0xC8) == 0) call_v(e, kRefresh, o, {});
    cp_raw(e, B + 0x68, o + 0xFC, 3);
    call_i(e, vfn(e, o, 0x34), o, {B + 0x58});
    for (u32 i = 0; i < 3; ++i)
        e.wf(B + 0x58 + 4 * i, st(xr((double)e.rf(B + 0x58 + 4 * i) - e.rf(B + 0x8C + 4 * i))));
    call_i(e, ::game::exe::fn::ship::showImpact, B + 0x68, {B + 0x34, B + 0xE0});
    cp_raw(e, B + 0x68, B + 0x34, 3);
    const u32 r = cr(e, kTDir, B + 0x230, B + 0x58, {B + 0xE0, 0}, RET_EAX).eax;
    cp_x87(e, B + 0x58, r, 3);
    const float dot2 = dot3(e, B + 0x34, B + 0x58);
    if (dot2 >= 0.0f) return;                          // fcompi / jae (NaN di tiep)
    const float dist = st(call_d(e, kLen, B + 0x68, {}));
    const float R = st(xr((double)e.rf(e.r32(o + 0x538) + 0x500) + e.rf(e.r32(pl + 0x538) + 0x500)));
    e.wf(B + 0xBC, 80.0f);
    e.wf(B + 0xC0, 2.0f);
    e.wf(B + 0x10, st(call_d(e, kLen, B + 0x58, {})));
    const float rsc = st(cr(e, ::game::exe::fn::other::BSP_Math_ClampFloatByRef, B + 0x10, B + 0xC0, {B + 0xBC}, RET_ST0).st0);
    e.wf(B + 0x10, rsc);
    if (dist > R) {
        if (9.9999997473787516e-05 > (double)rsc) return;
        if (xr(xr((double)dist - R) / rsc) > 5.0) return;
    }
    cp_raw(e, B + 0x40, B + 0x34, 3);
    float dm = dist, tt = 0.0f;
    if (dist > R) {
        tt = st(-xr((double)dot2 / xr((double)rsc * rsc)));
        float D[3];
        for (u32 i = 0; i < 3; ++i) D[i] = st(xr((double)e.rf(B + 0x58 + 4 * i) * tt));
        for (u32 i = 0; i < 3; ++i) e.wf(B + 0x40 + 4 * i, st(xr((double)D[i] + e.rf(B + 0x34 + 4 * i))));
        dm = st(call_d(e, kLen, B + 0x40, {}));
    }
    const float ratio = st(xr((double)dm / R));
    const float k1 = st(call_d(e, kInterp, 0, {bitsf(0.8f), bitsf(1.25f), bitsf(1.6f), 0, xf(ratio)}));
    float k = st(xr(call_d(e, kInterp, 0, {bitsf(0.5f), bitsf(1.6f), bitsf(5.0f), 0, xf(tt)}) * k1));
    if (0.0f > e.rf(B + 0x3C)) k = st(xr((double)k - 0.5));
    if (!(k > 0.0f)) return;
    const float d = R > dm ? R : dm;
    const float a = st(xr((double)e.rf(B + 0x40) / d));
    const float b = st(xr((double)e.rf(B + 0x44) / d));
    e.wf(B + 0x40, a);
    e.wf(B + 0x44, b);
    e.wf(B + 0x48, st(xr((double)e.rf(B + 0x48) / d)));
    const float x0 = st(xr((double)a - k)), x1 = st(xr((double)a + k));
    const float y0 = st(xr((double)b - k)), y1 = st(xr((double)b + k));
    if (x0 > 0.0f || 0.0f > x1 || (y0 <= 0.0f && y1 >= 0.0f)) {
        call_v(e, kBand, pv + 4, {xf(x0), xf(x1)});
        e.w32(pv + 0x26C, e.r32(pv + 0x26C) | 2u);
    }
    if (y0 > 0.0f || 0.0f > y1 || (x0 <= 0.0f && x1 >= 0.0f)) {
        call_v(e, kBand, pv + 0xCC, {xf(y0), xf(y1)});
        e.w32(pv + 0x26C, e.r32(pv + 0x26C) | 2u);
    }
    if (!(x1 > -0.3f) || !(0.3f > x0) || !(y1 > -0.3f) || !(0.3f > y0)) return;
    if (!(35.0f > rsc) || !(e.rf(B + 0x3C) > 0.0f) || !(2.0f > tt)) return;
    e.wf(pv + 0x25C, st(call_d(e, kInterp, 0, {bitsf(3.0f), bitsf(1.0f), bitsf(15.0f), bitsf(-1.0f), xf(rsc)})));
}

// ---- o khong phai may bay (7DFE8A..7E070B; tau/vat can). W = o.pos (B+4Ch), Vt = o.vt+34h (B+160h).
//  DP = W - P0 (B+98h), DV = V0 - Vt (B+74h); DV.DP <= 0 -> bo. c2 = o[538h][50h]: pl[9B4h] > c2.38 - c2.2C + 5 -> bo.
//  g = |DP| - (pl[538h][500h] + 5); H = 816410(o; out B+26Ch, &P0) (diem tren hop than);
//  g2 = max(1, g - |W - H|); tc = g2 / 415550 max(1, |DV|); tc > 1.5 / pl[538h][1ACh] -> bo.
//  L = 414D10(W; M) (diem trong khung M): L.x, L.y tru lim (vung chet [-lim, lim] -> 0).
//  3 truc the gioi cua o (42D7E0 +20h/+10h/+0) va van toc o dua vao khung M (42D0D0): A, U, C, Vl (lay x,y);
//  tcl = 415620 clamp(tc*1.25, 0.7, 2); E1 = c2.34*C + c2.38*U + c2.3C*A; E0 = c2.28*C + c2.2C*U + c2.30*A (2D);
//  sc = 0.5/pl[538h][1ACh]*g2 (/1.4 neu pl[900h] == 6); X = sort((Vl.x + L.x + E1.x*tcl)/sc, (L.x + E0.x*tcl)/sc),
//  Y tuong tu, kep [-1.1, 1.1]; pl[900h] == 6 && X chua 0: X mo rong toi [-0.2, 0.2], pv[25Ch] = 419010(3,1,8,-1,spd).
//  Dai X / dai Y -> co |= 2 roi 99B790; dai Y chi khi (pl+72Ch).vt+38h() != 0.
template <class E> void nb_other(E& e, u32 B, u32 pl, u32 o, u32 pv, float limx, float limy) {
    if (e.r8(o + 0xC8) == 0) call_v(e, kRefresh, o, {});
    cp_x87(e, B + 0x4C, o + 0xFC, 3);
    call_i(e, vfn(e, o, 0x34), o, {B + 0x160});
    for (u32 i = 0; i < 3; ++i)
        e.wf(B + 0x98 + 4 * i, st(xr((double)e.rf(B + 0x4C + 4 * i) - e.rf(B + 0x80 + 4 * i))));
    for (u32 i = 0; i < 3; ++i)
        e.wf(B + 0x74 + 4 * i, st(xr((double)e.rf(B + 0x8C + 4 * i) - e.rf(B + 0x160 + 4 * i))));
    const float dd = dot3(e, B + 0x74, B + 0x98);
    if (!(dd > 0.0f)) return;
    const u32 c2 = e.r32(e.r32(o + 0x538) + 0x50);
    const double h = xr(xr((double)e.rf(c2 + 0x38) - e.rf(c2 + 0x2C)) + 5.0);
    if ((double)e.rf(pl + 0x9B4) > h) return;
    const double d2 = call_d(e, kLen, B + 0x98, {});
    const double rr = xr((double)e.rf(e.r32(pl + 0x538) + 0x500) + 5.0);
    const float g = st(xr(d2 - rr));
    const u32 H = call_i(e, ::game::exe::fn::ships::BSP_Unit_ClampPointToHullBox, o, {B + 0x26C, B + 0x80});
    for (u32 i = 0; i < 3; ++i)
        e.wf(B + 0x124 + 4 * i, st(xr((double)e.rf(B + 0x4C + 4 * i) - e.rf(H + 4 * i))));
    float g2 = st(xr((double)g - call_d(e, kLen, B + 0x124, {})));
    if (1.0f > g2) g2 = 1.0f;
    e.wf(B + 0x10, st(call_d(e, kLen, B + 0x74, {})));
    e.wf(B + 0xA8, 1.0f);
    const double mx = cr(e, ::game::exe::fn::other::BSP_Math_MaxFloatByRef, B + 0xA8, B + 0x10, {}, RET_ST0).st0;
    const float tc = st(xr((double)g2 / mx));
    e.wf(B + 0x10, tc);
    if ((double)tc > xr(1.5 / e.rf(e.r32(pl + 0x538) + 0x1AC))) return;
    {
        const u32 r = cr(e, ::game::exe::fn::other::BSP_Vector3f_TransformAffinePointViaScratch, B + 0x284, B + 0x4C, {B + 0xE0}, RET_EAX).eax;
        const u32 v0 = e.r32(r), v1 = e.r32(r + 4);
        e.w32(B + 0x4C, x87copy(v0));
        e.w32(B + 0x50, v1);
        e.w32(B + 0x54, e.r32(r + 8));
    }
    for (u32 j = 0; j < 2; ++j) {   // vung chet [-lim, lim]
        const u32 p = B + 0x4C + 4 * j;
        const float lim = j ? limy : limx, v = e.rf(p);
        if (v > lim) e.wf(p, st(xr((double)v - lim)));
        else if (-lim > v) e.wf(p, st(xr((double)lim + v)));
        else e.wf(p, 0.0f);
    }
    static constexpr u32 kAx[3][3] = {{0x20, 0x248, 0x13C}, {0x10, 0x278, 0x19C}, {0x00, 0x260, 0xD4}};
    for (const auto& ax : kAx) {
        const u32 wm = call_i(e, ::game::exe::fn::other::BSP_EntityPose_GetWorldMatrix, o, {});
        const u32 r = cr(e, kTDir, B + ax[1], wm + ax[0], {B + 0xE0, 0}, RET_EAX).eax;
        cp_raw(e, B + ax[2], r, 2);
    }
    {
        const u32 vv = call_i(e, vfn(e, o, 0x34), o, {B + 0x23C});
        const u32 r = cr(e, kTDir, B + 0x254, vv, {B + 0xE0, 0}, RET_EAX).eax;
        cp_raw(e, B + 0x130, r, 2);
    }
    e.wf(B + 0x10, st(xr((double)e.rf(B + 0x10) * 1.25)));
    e.wf(B + 0xD0, 2.0f);
    e.wf(B + 0xAC, 0.7f);
    const float tcl = st(cr(e, ::game::exe::fn::other::BSP_Math_ClampFloatByRef, B + 0x10, B + 0xAC, {B + 0xD0}, RET_ST0).st0);
    const u32 hb = c2 + 0x28;   // edi = c2 + 28h
    auto hv = [&](u32 off) { return fbits(x87copy(e.r32(hb + off))); };   // fld / fstp [esp+10h] / fld
    auto mul = [](float x, float y) { return st(xr((double)x * y)); };
    auto add = [](float x, float y) { return st(xr((double)x + y)); };
    const float a0 = e.rf(B + 0x13C), a1 = e.rf(B + 0x140), u0 = e.rf(B + 0x19C), u1 = e.rf(B + 0x1A0);
    const float c0 = e.rf(B + 0xD4), c1 = e.rf(B + 0xD8);
    const float h14 = hv(0x14), h10 = hv(0x10), h0c = hv(0xC);
    const float e1x = add(add(mul(c0, h0c), mul(u0, h10)), mul(a0, h14));
    const float e1y = add(add(mul(c1, h0c), mul(u1, h10)), mul(a1, h14));
    const float p148 = mul(e1x, tcl), p14c = mul(e1y, tcl);
    const float h08 = hv(8), h04 = hv(4), h00 = hv(0);
    const float e0x = add(add(mul(c0, h00), mul(u0, h04)), mul(a0, h08));
    const float e0y = add(add(mul(h00, c1), mul(u1, h04)), mul(a1, h08));
    const float q0 = mul(e0x, tcl), q1 = mul(e0y, tcl);
    float sc = st(xr(xr(0.5 / e.rf(e.r32(pl + 0x538) + 0x1AC)) * g2));
    const u32 mode = e.r32(pl + 0x900);
    if (mode == 6) sc = st(xr((double)sc / 1.3999999761581421));
    const double lx = e.rf(B + 0x4C), ly = e.rf(B + 0x50);
    float x0 = st(xr(xr(xr((double)e.rf(B + 0x130) + lx) + p148) / sc));
    float x1 = st(xr(xr(lx + q0) / sc));
    float y0 = st(xr(xr(xr((double)e.rf(B + 0x134) + ly) + p14c) / sc));
    float y1 = st(xr(xr(ly + q1) / sc));
    if (x0 > x1) { const float t = x0; x0 = x1; x1 = t; }
    if (y0 > y1) { const float t = y0; y0 = y1; y1 = t; }
    if (-1.1f > x0) x0 = -1.1f;
    if (x1 > 1.1f) x1 = 1.1f;
    if (-1.1f > y0) y0 = -1.1f;
    if (y1 > 1.1f) y1 = 1.1f;
    if (mode == 6 && 0.0f > x0 && x1 > 0.0f) {
        if ((double)x0 > -0.20000000298023224) x0 = -0.2f;
        if (0.20000000298023224 > (double)x1) x1 = 0.2f;
        const float sp = st(call_d(e, vfn(e, pl, 0x38), pl, {}));
        e.wf(pv + 0x25C, st(call_d(e, kInterp, 0, {bitsf(3.0f), bitsf(1.0f), bitsf(8.0f), bitsf(-1.0f), xf(sp)})));
    }
    if (x1 > -1.0f && 1.0f > x0 && 0.0f > y0 && y1 > 0.0f) {
        e.w32(pv + 0x26C, e.r32(pv + 0x26C) | 2u);
        call_v(e, kBand, pv + 4, {xf(x0), xf(x1)});
    }
    const u32 c = pl + 0x72C;
    if ((call_i(e, vfn(e, c, 0x38), c, {}) & 0xFFu) == 0) return;
    if (y1 > -1.0f && 1.0f > y0 && 0.0f > x0 && x1 > 0.0f) {
        e.w32(pv + 0x26C, e.r32(pv + 0x26C) | 2u);
        call_v(e, kBand, pv + 0xCC, {xf(y0), xf(y1)});
    }
}
}  // namespace p6c7df4f0

template <class E> void plane_neighbours_insert_bands(E& e, u32 s, u32 pv) {
    using p6c7df4f0::xr;
    using p6c7df4f0::cr;
    using p6c7df4f0::cp_raw;
    using p6c7df4f0::cp_x87;
    using p6c7df4f0::kLen;
    using p6c7df4f0::kRefresh;
    const u32 o4 = e.r32(s + 4);
    const u32 pl = o4 ? o4 - 0x310 : 0;
    {
        const u32 c = pl + 0x72C;
        if ((call_i(e, vfn(e, c, 0x38), c, {}) & 0xFFu) == 0 && e.r32(pl + 0x900) != 6) return;
    }
    if (e.r32(s + 0x34) == 0) return;
    const u32 mk = e.local_mark();
    const u32 B = e.local(0x290);
    const u32 cls = e.r32(e.r32(pl + 0x538) + 0x50);
    const float n2c = fbits(x87copy(e.r32(cls + 0x2C)) ^ 0x80000000u), c38 = e.rf(cls + 0x38);
    const float m1 = c38 > n2c ? c38 : n2c;
    const float n28 = -e.rf(cls + 0x28), c34 = e.rf(cls + 0x34);
    const float m0 = c34 > n28 ? c34 : n28;
    const float limx = st(xr((double)m0 * 1.2000000476837158));
    const float limy = st(xr((double)m1 * 1.5));
    if (e.r8(pl + 0xC8) == 0) call_v(e, kRefresh, pl, {});
    cp_raw(e, B + 0x80, pl + 0xFC, 3);                 // P0
    call_i(e, vfn(e, pl, 0x34), pl, {B + 0x8C});       // V0
    cp_raw(e, B + 0x68, pl + 0xB04, 3);
    const float spd = st(call_d(e, vfn(e, pl, 0x38), pl, {}));
    u32 inv = 0;
    bool done = false;
    if (spd > 10.0f && xr(call_d(e, kLen, B + 0x68, {}) / spd) > 0.10000000149011612) {
        for (u32 i = 0; i < 3; ++i) {
            const float t = st(xr((double)e.rf(B + 0x8C + 4 * i) + e.rf(B + 0x68 + 4 * i)));
            e.wf(B + 0x74 + 4 * i, t);
            e.wf(B + 0x34 + 4 * i, t);
        }
        u32 r = cr(e, ::game::exe::fn::other::BSP_Vector3f_Normalize, B + 0xC4, B + 0x34, {}, RET_EAX).eax;
        const bool c8 = e.r8(pl + 0xC8) == 0;
        cp_raw(e, B + 0x34, r, 3);
        if (c8) call_v(e, kRefresh, pl, {});
        cp_raw(e, B + 0x40, pl + 0xCC, 3);
        r = cr(e, ::game::exe::fn::other::BSP_Vector3f_Normalize, B + 0xC4, B + 0x40, {}, RET_EAX).eax;
        cp_x87(e, B + 0x40, r, 3);
        const float dt = p6c7df4f0::dot3(e, B + 0x40, B + 0x34);
        const float ad = dt > 0.0f ? dt : -dt;
        if (0.99000000953674316 > (double)ad) {
            static constexpr float kI[16] = {1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1};
            for (u32 i = 0; i < 16; ++i) e.wf(B + 0x1F0 + 4 * i, kI[i]);
            call_v(e, ::game::exe::fn::other::BSP_Matrix_Copy4x4X87, B + 0xE0, {B + 0x1F0});
            cp_raw(e, B + 0x100, B + 0x34, 3);
            cp_raw(e, B + 0xE0, B + 0x40, 3);
            call_v(e, ::game::exe::fn::other::BSP_Matrix_OrthonormalizeFromRowZ, B + 0xE0, {});
            cp_raw(e, B + 0x110, B + 0x80, 3);
            inv = cr(e, ::game::exe::fn::cameraInput::inverse, B + 0x1F0, B + 0xE0, {}, RET_EAX).eax;
        } else {
            inv = call_i(e, ::game::exe::fn::entity::inverseOf, pl, {});
        }
        done = true;
    }
    if (!done) {
        if (e.r8(pl + 0x10C) == 0) {
            call_v(e, kRefresh, pl, {});
            e.w8(pl + 0x10C, 1);
            cr(e, ::game::exe::fn::math::invertAffine, pl + 0x110, pl + 0xCC, {}, RET_EAX);
        }
        inv = pl + 0x110;
    }
    call_v(e, ::game::exe::fn::other::BSP_Matrix_Copy4x4X87, B + 0xE0, {inv});              // M
    u32 it = e.r32(s + 0x30);
    if (it != it + e.r32(s + 0x34) * 4u) {
        do {
            const u32 o = e.r32(it);
            if (o && o != e.r32(pv + 0x260)) {
                if (call_i(e, vfn(e, o, 0x5C), o, {0xF}) & 0xFFu) p6c7df4f0::nb_plane(e, B, pl, o, pv);
                else p6c7df4f0::nb_other(e, B, pl, o, pv, limx, limy);
            }
            it += 4;
        } while (it != e.r32(s + 0x30) + e.r32(s + 0x34) * 4u);
    }
    e.local_release(mk);
}

template <class E>
int dispatch6_c7df4f0(E& e, u32 fn, u32 self, const u32* a, int n, u32* eax, float* st0) {
    auto A = [&](int i) { return i < n ? a[i] : 0u; };
    auto F = [&](int i) { return fbits(A(i)); };
    (void)e; (void)self; (void)eax; (void)st0; (void)A; (void)F;
    switch (fn) {
    case ::game::exe::fn::planes::BSP_PlaneNeighbours_InsertCollisionBands: plane_neighbours_insert_bands(e, self, A(0)); return 0;
    default: return 1;
    }
}

}  // namespace phy
