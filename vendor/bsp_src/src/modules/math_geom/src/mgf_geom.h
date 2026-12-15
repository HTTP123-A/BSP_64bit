// mgf_geom.h - clean 2D/3D geometry of the math_geom cluster (job stage11_math_1412, 14/12/2026). CHUA THU trong game.
//
// Pure value functions over the mg_fast.h structs (no Env, no exe addresses, no globals). The Env functions of
// mg_geom.h are thin adapters over these. R = float <=> x87 PC24, R = double <=> PC53; F() = the exe's `fstp dword`.
// x87 load rule: a value the exe loads with `fld` is quiet (sNaN -> qNaN, x87_quiet below); a value used directly as
// a memory operand (`fsub dword [mem]`) stays raw, so the x87 NaN pick (X87Ops) sees it as the exe does (R = float).
// Outputs that can come from an op with two NaN operands: FastOps first, X87Ops only when an output is a NaN.
#pragma once
#include "mg_fast.h"
#include "mgf_vec.h"   // Rect2f {min_x, min_y, max_x, max_y} (merge 14/12)

namespace mgf {

struct Circle2f {   // centre then radius (BSP_Circle2f)
    Vec2f centre;
    float radius;
};
static_assert(sizeof(Circle2f) == 12, "Circle2f layout");

#ifndef MGF_X87_QUIET_DEFINED   // shared by mgf_geom.h / mgf_rand.h (mg_fast.h is not ours to edit)
#define MGF_X87_QUIET_DEFINED
// x87 `fld dword`: the same value, a signalling NaN comes out quiet
MGF_INLINE float x87_quiet(float v) { return float_of(x87_copy_bits(bits_of(v))); }
#endif

// 004F2FD0 BSP_Circle2f_ContainsPoint: r*r > dx^2 + dy^2 (dx, dy and the sum stored as float). Bool only: no NaN pick.
template <class Rin> inline bool circle_contains(const Circle2f& c, const Vec2f& p) { using R = ::mgf::reg_t<Rin>;
    const float dx = F(static_cast<R>(p.x) - static_cast<R>(c.centre.x));
    const float dy = F(static_cast<R>(p.y) - static_cast<R>(c.centre.y));
    const R r = c.radius;
    const float s = F(static_cast<R>(dx) * static_cast<R>(dx) + static_cast<R>(dy) * static_cast<R>(dy));
    return r * r > static_cast<R>(s);
}

// 004F3090 BSP_Rect2f_SeparationDistance: 0 if a and b overlap, else the distance between them (CRT sqrt, stored)
template <class Rin, template <class> class Ops> inline float rect_separation_with(const Rect2f& a, const Rect2f& b) { using R = ::mgf::reg_t<Rin>;
    using O = Ops<R>;
    const float a0 = x87_quiet(a.min_x), b2 = x87_quiet(b.max_x);           // fld + fstp copies
    const bool overlap_x = (b2 >= a0) && (a.max_x >= b.min_x);
    const float a1 = x87_quiet(a.min_y), b3 = x87_quiet(b.max_y);
    const bool overlap_y = (b3 >= a1) && (a.max_y >= b.min_y);
    if (overlap_x && overlap_y) return 0.0f;
    float dx = 0.0f, dy = 0.0f;
    if (!overlap_x) {
        const float e1 = F(O::sub(x87_quiet(b.min_x), a.max_x));            // fld b.min_x, fsub dword a.max_x
        const float e2 = F(O::sub(a0, b2));
        dx = e2 > e1 ? e2 : e1;
    }
    if (!overlap_y) {
        const float d1 = F(O::sub(x87_quiet(b.min_y), a.max_y));
        const float d2 = F(O::sub(a1, b3));
        dy = d2 > d1 ? d2 : d1;
    }
    return crt_sqrt_float(F(O::add(O::mul(dx, dx), O::mul(dy, dy))));
}
template <class Rin> inline float rect_separation(const Rect2f& a, const Rect2f& b) { using R = ::mgf::reg_t<Rin>;
    const float r = rect_separation_with<R, FastOps>(a, b);
    return r == r ? r : rect_separation_with<R, X87Ops>(a, b);
}

// 004F3730 BSP_Math_SegmentCrossing2D, part before the child 004F3630 SegmentParameters2D (which stays in the exe):
// p0c = stored copy of p0, d = p1 - p0, e = q1 - q0 (all stored as float). Read order p0.x, p1.x, p0.y, p1.y, q1, q0.
struct SegmentCrossingSetup {
    Vec2f p0c;   // [esp], [esp+4]
    Vec2f d;     // passed to the child in edx
    Vec2f e;     // passed to the child as the 2nd stack argument
};
template <class Rin, template <class> class Ops>
inline SegmentCrossingSetup segment_crossing_setup_with(const Vec2f& p0, const Vec2f& p1, const Vec2f& q0, const Vec2f& q1) { using R = ::mgf::reg_t<Rin>;
    using O = Ops<R>;
    SegmentCrossingSetup s;
    s.p0c.x = x87_quiet(p0.x);
    s.d.x = F(O::sub(x87_quiet(p1.x), s.p0c.x));
    s.p0c.y = x87_quiet(p0.y);
    s.d.y = F(O::sub(x87_quiet(p1.y), s.p0c.y));
    s.e.x = F(O::sub(x87_quiet(q1.x), q0.x));
    s.e.y = F(O::sub(x87_quiet(q1.y), q0.y));
    return s;
}
template <class Rin> inline SegmentCrossingSetup segment_crossing_setup(const Vec2f& p0, const Vec2f& p1, const Vec2f& q0, const Vec2f& q1) { using R = ::mgf::reg_t<Rin>;
    const SegmentCrossingSetup s = segment_crossing_setup_with<R, FastOps>(p0, p1, q0, q1);
    if (s.d.x != s.d.x || s.d.y != s.d.y || s.e.x != s.e.x || s.e.y != s.e.y)
        return segment_crossing_setup_with<R, X87Ops>(p0, p1, q0, q1);
    return s;
}
// 004F3730 part after the child: s and t (the child's outputs) both in [0, 1] -> out = p0 + s d, true; else false
template <class Rin, template <class> class Ops>
inline Vec2f segment_crossing_point_with(const SegmentCrossingSetup& su, float s) { using R = ::mgf::reg_t<Rin>;
    using O = Ops<R>;
    const float sx = F(O::mul(su.d.x, x87_quiet(s)));
    const float sy = F(O::mul(x87_quiet(s), su.d.y));
    return Vec2f{F(O::add(su.p0c.x, sx)), F(O::add(su.p0c.y, sy))};
}
template <class Rin> inline bool segment_crossing_finish(const SegmentCrossingSetup& su, float s, float t, Vec2f& out) { using R = ::mgf::reg_t<Rin>;
    if (!(s >= 0.0f) || !(1.0f >= s)) return false;
    if (!(t >= 0.0f) || !(1.0f >= t)) return false;
    Vec2f p = segment_crossing_point_with<R, FastOps>(su, s);
    if (p.x != p.x || p.y != p.y) p = segment_crossing_point_with<R, X87Ops>(su, s);
    out.x = p.x;
    out.y = p.y;
    return true;
}

// 004F4430 BSP_Circle2D_TangentPoints, part after the child 004F3810 TangentChord (stays in the exe):
// out1 = t1 + t2, out2 = t1 - t2 (stored as float), out1 written before out2
template <class Rin, template <class> class Ops> inline void tangent_points_with(const Vec2f& t1, const Vec2f& t2, Vec2f& out1, Vec2f& out2) { using R = ::mgf::reg_t<Rin>;
    using O = Ops<R>;
    const float t1x = x87_quiet(t1.x), t1y = x87_quiet(t1.y), t2x = x87_quiet(t2.x), t2y = x87_quiet(t2.y);
    out1.x = F(O::add(t1x, t2x));
    out1.y = F(O::add(t1y, t2y));
    out2.x = F(O::sub(t1x, t2x));
    out2.y = F(O::sub(t1y, t2y));
}
template <class Rin> inline void tangent_points_from_chord(const Vec2f& t1, const Vec2f& t2, Vec2f& out1, Vec2f& out2) { using R = ::mgf::reg_t<Rin>;
    Vec2f o1, o2;
    tangent_points_with<R, FastOps>(t1, t2, o1, o2);
    if (o1.x != o1.x || o1.y != o1.y || o2.x != o2.x || o2.y != o2.y) tangent_points_with<R, X87Ops>(t1, t2, o1, o2);
    out1 = o1;
    out2 = o2;
}

// 0085D020 BSP_Geometry_SegmentIntersectTriangle: Moller-Trumbore on the segment p0 + t (p1 - p0), t in [0, 1];
// |det| < 1e-4 -> miss; hit = the hit point. Every input is read before hit is written (out may alias an input).
// A NaN u / v / t fails no test (the exe compares with `0 > u`, `u > 1`), so a NaN hit point is possible.
template <class Rin, template <class> class Ops>
inline bool segment_triangle_with(const Vec3f& p0, const Vec3f& p1, const Vec3f& A, const Vec3f& B, const Vec3f& C, Vec3f& hit) { using R = ::mgf::reg_t<Rin>;
    using O = Ops<R>;
    const float ox = x87_quiet(p0.x), oy = x87_quiet(p0.y), oz = x87_quiet(p0.z);   // stored copies
    const float Dx = F(O::sub(x87_quiet(p1.x), ox)), Dy = F(O::sub(x87_quiet(p1.y), oy)), Dz = F(O::sub(x87_quiet(p1.z), oz));
    const float ax = x87_quiet(A.x), ay = x87_quiet(A.y), az = x87_quiet(A.z);      // stored copies
    const float e1x = F(O::sub(x87_quiet(B.x), ax)), e1y = F(O::sub(x87_quiet(B.y), ay)), e1z = F(O::sub(x87_quiet(B.z), az));
    const float e2x = F(O::sub(x87_quiet(C.x), ax)), e2y = F(O::sub(x87_quiet(C.y), ay));
    const float e2z = F(O::sub(C.z, az));                                             // fsubr dword C.z
    const float Px = F(O::sub(O::mul(Dy, e2z), O::mul(Dz, e2y)));
    const float Py = F(O::sub(O::mul(e2x, Dz), O::mul(Dx, e2z)));
    const float Pz = F(O::sub(O::mul(e2y, Dx), O::mul(Dy, e2x)));
    const float det = F(O::add(O::add(O::mul(Py, e1y), O::mul(Px, e1x)), O::mul(Pz, e1z)));
    if (static_cast<double>(det) > -9.9999997473787516e-05 && 9.9999997473787516e-05 > static_cast<double>(det)) return false;
    const float inv = F(O::div(static_cast<R>(1), det));
    const float Tx = F(O::sub(ox, ax));
    const float Ty = F(O::sub(oy, A.y));                                              // fsub dword A.y (raw)
    const float Tz = F(O::sub(oz, A.z));
    const float u0 = F(O::add(O::add(O::mul(Py, Ty), O::mul(Tx, Px)), O::mul(Tz, Pz)));
    const float u = F(O::mul(u0, inv));
    if (0.0f > u || u > 1.0f) return false;
    const float Qx = F(O::sub(O::mul(Ty, e1z), O::mul(Tz, e1y)));
    const float Qy = F(O::sub(O::mul(Tz, e1x), O::mul(e1z, Tx)));
    const float Qz = F(O::sub(O::mul(Tx, e1y), O::mul(Ty, e1x)));
    const float v0 = F(O::add(O::add(O::mul(Qy, Dy), O::mul(Qx, Dx)), O::mul(Qz, Dz)));
    const float v = F(O::mul(v0, inv));
    if (0.0f > v) return false;
    if (O::add(v, u) > static_cast<R>(1)) return false;
    const float t0 = F(O::add(O::add(O::mul(Qy, e2y), O::mul(Qx, e2x)), O::mul(Qz, e2z)));
    const float t = F(O::mul(inv, t0));
    if (0.0f > t || t > 1.0f) return false;
    const float hx = F(O::mul(Dx, t)), hy = F(O::mul(Dy, t)), hz = F(O::mul(Dz, t));
    hit.x = F(O::add(ox, hx));
    hit.y = F(O::add(oy, hy));
    hit.z = F(O::add(oz, hz));
    return true;
}
template <class Rin> inline bool segment_triangle(const Vec3f& p0, const Vec3f& p1, const Vec3f& A, const Vec3f& B, const Vec3f& C, Vec3f& hit) { using R = ::mgf::reg_t<Rin>;
    Vec3f h;
    if (!segment_triangle_with<R, FastOps>(p0, p1, A, B, C, h)) return false;   // branches: NaN-ness is the same in both
    if (h.x != h.x || h.y != h.y || h.z != h.z) segment_triangle_with<R, X87Ops>(p0, p1, A, B, C, h);
    hit = h;
    return true;
}

}  // namespace mgf
