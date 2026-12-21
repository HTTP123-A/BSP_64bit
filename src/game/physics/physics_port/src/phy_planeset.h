#ifdef X64_PORT
#include "own/camera_input/lens.h"
#endif
// phy_planeset.h - bo mat phang (PlaneSet: 16 mat x 0x14 byte {nx,ny,nz,d,flags}, so mat o +140h) dung cho
// cat cau/frustum cua may bay, camera va luoi bien. Dich tu ma may bsp_vanilla.exe (capstone, 11/12/2026).
// So thuc: tinh trong double roi lam tron float o cho exe FSTP dword (kiem theo NGUONG). CHUA THU trong game.
#pragma once
#include "phy_math.h"

namespace phy {

// 00B65070 PlaneSet_SetCount(n)  thiscall ret 4
template <class E> void planeset_set_count(E& e, u32 ps, u32 n) { e.w32(ps + 0x140, n); }

// 00B65700 PlaneSet_GetFlags(i) -> eax  thiscall ret 4
template <class E> u32 planeset_get_flags(E& e, u32 ps, u32 i) { return e.r32(ps + i * 0x14 + 0x10); }

// 00B65990 PlaneSet_Append(plane*, flags)  thiscall ret 8: chep 4 float (FLD/FSTP) + co.
template <class E> void planeset_append(E& e, u32 ps, u32 pl, u32 flags) {
    u32 n = e.r32(ps + 0x140);
    e.w32(ps + 0x140, n + 1);
    u32 d = ps + n * 0x14;
    for (int i = 0; i < 4; ++i) e.w32(d + 4 * i, x87copy(e.r32(pl + 4 * i)));
    e.w32(d + 0x10, flags);
}

// 00B651E0 NativePlaneSet_ClassifySphere(sphere* {x,y,z,r}, mask) -> eax  thiscall ret 8
// Moi mat i: t = float(float(n.c) - d). t < -r -> 0xAAA (ngoai hoan toan). t > r -> mask |= 1 << 2i.
// NaN: khong ngoai, khong dat co (fcomi unordered: ja/jbe).
template <class E> u32 planeset_classify_sphere(E& e, u32 ps, u32 sph, u32 mask) {
    const i32 n = (i32)e.r32(ps + 0x140);
    if (n <= 0) return mask;
    const double x = e.rf(sph), y = e.rf(sph + 4), z = e.rf(sph + 8);
    const float r = e.rf(sph + 12);
    const double nr = (double)(-0.0f - r);
    for (i32 i = 0; i < n; ++i) {
        const u32 p = ps + (u32)i * 0x14;
        float t = (float)(e.rf(p) * x + e.rf(p + 4) * y + e.rf(p + 8) * z);
        t = (float)((double)t - e.rf(p + 12));
        if (nr > (double)t) return 0xAAA;
        if ((double)t > (double)r) mask |= 1u << (2 * i);
    }
    return mask;
}

// 00B62D10 Vector4f_Transform(out, M) thiscall ret 8 (ecx = v4): out = v * M (hang). Tra ve out.
template <class E> u32 vec4_transform(E& e, u32 v, u32 out, u32 m) {
    const double vx = e.rf(v), vy = e.rf(v + 4), vz = e.rf(v + 8), vw = e.rf(v + 12);
    const bool pc24 = pc_mode() == PC24;
    auto x = [pc24](double d) { return pc24 ? (double)(float)d : d; };   // one x87 operation at the caller's precision
    float r[4];
    for (int j = 0; j < 4; ++j)
        r[j] = (float)x(x(x(x(vy * e.rf(m + 0x10 + 4 * j)) + x(vx * e.rf(m + 4 * j))) + x(vz * e.rf(m + 0x20 + 4 * j))) +
                        x(vw * e.rf(m + 0x30 + 4 * j)));
    for (int j = 0; j < 4; ++j) e.wf(out + 4 * j, r[j]);
    return out;
}

// 00B65BA0 Plane_Transform(out, M) thiscall ret 8: out = plane(ecx) * M (4 thanh phan). Tra ve out.
template <class E> u32 plane_transform(E& e, u32 pl, u32 out, u32 m) {
    u32 mk = e.local_mark();
    u32 tmp = e.local(16), v = e.local(16);
    for (int i = 0; i < 4; ++i) e.w32(v + 4 * i, e.r32(pl + 4 * i));
    vec4_transform(e, v, tmp, m);
    for (int i = 0; i < 4; ++i) e.w32(out + 4 * i, e.r32(tmp + 4 * i));
    e.local_release(mk);
    return out;
}

// 00B250B0 PlaneSet_CopyInlineRecords(src) thiscall ret 4: chep 16 ban ghi (0x140 byte); 4 float qua x87, co nguyen.
template <class E> u32 planeset_copy_records(E& e, u32 d, u32 s) {
    for (u32 i = 0; i < 16; ++i) {
        const u32 o = i * 0x14;
        for (u32 k = 0; k < 4; ++k) e.w32(d + o + 4 * k, x87copy(e.r32(s + o + 4 * k)));
        e.w32(d + o + 0x10, e.r32(s + o + 0x10));
    }
    return d;
}

// 00B6FBF0 Camera_SetNearPlane(float) thiscall ret 4: xoa co bang 0xFFFFFF41 o +2F0, near = +1D4.
template <class E> void camera_set_near(E& e, u32 cam, u32 fbits_) {
    e.w32(cam + 0x2F0, e.r32(cam + 0x2F0) & 0xFFFFFF41u);
#ifdef X64_PORT
    optics::atAddress(cam).nearest = std::bit_cast<float>(fbits_);
    e.w32(cam + 0x1D4, fbits_);
#else
    e.w32(cam + 0x1D4, fbits_);
#endif
}

// 00B70410 Camera_SetExtraClipPlane(plane*) thiscall ret 4: +2E0 = plane; bo mat +2F4: count = 6, Append(plane, 3);
// co |= 0x40.
template <class E> void camera_set_extra_clip(E& e, u32 cam, u32 pl) {
    for (int i = 0; i < 4; ++i) e.w32(cam + 0x2E0 + 4 * i, x87copy(e.r32(pl + 4 * i)));
    planeset_set_count(e, cam + 0x2F4, 6);
    planeset_append(e, cam + 0x2F4, pl, 3);
    e.w32(cam + 0x2F0, e.r32(cam + 0x2F0) | 0x40);
}

}  // namespace phy
