// mgf_mat.h - clean C++ of the 4x4 matrix leaves of math_geom (mg_mat.h), job stage11_math_1412, 14/12/2026.
// CHUA THU trong game (not tried in game). Bit-identical to bsp_vanilla.exe at x87 PC24 (R = float) and PC53 (R = double).
//
// Matrices are mgf::Mat44f: 16 floats, row-major, row-vector convention (p' = p * M, row 3 = translation).
// Rules (BRIEF): one rounded op per x87 op, every `fstp dword` = F(), /fp:precise, no FMA, pure (no Env / addresses).
// NaN: every function whose output can come from an op with TWO NaN operands is written once as `..._with<R, Ops>` and
// run with FastOps; only when an output is a NaN it is run again with X87Ops (identical for every non-NaN value, NaN
// intermediates that end in a non-NaN output behave the same in both). sin / cos / sqrt never see a NaN (guarded).
// Aliasing: the exe's read order makes every value form here exact for out == in (noted per function); adapters in
// mg_mat.h load the inputs, call, store.
#pragma once
#include "mg_fast.h"

namespace mgf {

// ------------------------------------------------------------------ helpers (private to the matrix group)
namespace mat_detail {
inline float quiet_float(float v) { return float_of(bits_of(v) | 0x00400000u); }
// `movss xmm, [-0]; subss xmm, x`: -x for numbers, a NaN keeps its sign and comes out quiet (SSE one-NaN rule)
inline float sse_negate(float v) { return v != v ? quiet_float(v) : -0.0f - v; }
// x87_reduce_large / x87_sin_float / x87_cos_float: moved to mg_fast.h (merge 14/12), shared with mgf_vec.h
using mgf::x87_reduce_large; using mgf::x87_sin_float; using mgf::x87_cos_float;
inline bool any_nan(const float* v, int n) {
    for (int i = 0; i < n; ++i)
        if (v[i] != v[i]) return true;
    return false;
}
// 00419440 BSP_Vector3f_Length as inlined by the orthonormalisers: x*x, y*y stored, sum kept, z*z stored, total stored
template <class Rin, template <class> class Ops> inline float length_spilled(const Vec3f& v) { using R = ::mgf::reg_t<Rin>;
    using O = Ops<R>;
    const float xx = F(O::mul(v.x, v.x));
    const float yy = F(O::mul(v.y, v.y));
    const R sum_xy = O::add(xx, yy);
    const float zz = F(O::mul(v.z, v.z));
    return crt_sqrt_float(F(O::add(sum_xy, zz)));
}
// 00419510 BSP_Vector3f_Normalize (and the inline copy of it): inv = |v| > 0 ? 1/|v| : 0; (x*inv, y*inv, inv*z)
template <class Rin, template <class> class Ops> inline void normalize_in_place(Vec3f& v) { using R = ::mgf::reg_t<Rin>;
    using O = Ops<R>;
    const float length = length_spilled<R, Ops>(v);
    const float inv = (length > 0.0f) ? F(O::div(R(1), length)) : 0.0f;
    const float x = F(O::mul(v.x, inv)), y = F(O::mul(v.y, inv)), z = F(O::mul(inv, v.z));
    v.x = x;
    v.y = y;
    v.z = z;
}
// v -= n * d, d = (v.y*n.y + v.x*n.x) + v.z*n.z stored
template <class Rin, template <class> class Ops> inline void reject_axis(Vec3f& v, const Vec3f& n) { using R = ::mgf::reg_t<Rin>;
    using O = Ops<R>;
    const float d = F(O::add(O::add(O::mul(v.y, n.y), O::mul(v.x, n.x)), O::mul(v.z, n.z)));
    const float tx = F(O::mul(d, n.x)), ty = F(O::mul(d, n.y)), tz = F(O::mul(d, n.z));
    v.x = F(O::sub(v.x, tx));
    v.y = F(O::sub(v.y, ty));
    v.z = F(O::sub(v.z, tz));
}
// 004F9B30 BSP_Vector3f_Cross into a temporary (no aliasing)
template <class Rin, template <class> class Ops> inline Vec3f cross(const Vec3f& a, const Vec3f& b) { using R = ::mgf::reg_t<Rin>;
    using O = Ops<R>;
    return Vec3f{F(O::sub(O::mul(a.y, b.z), O::mul(a.z, b.y))), F(O::sub(O::mul(a.z, b.x), O::mul(a.x, b.z))),
                 F(O::sub(O::mul(a.x, b.y), O::mul(a.y, b.x)))};
}
inline Vec3f& row3(Mat44f& m, int r) { return *reinterpret_cast<Vec3f*>(&m.m[4 * r]); }
inline const Vec3f& row3(const Mat44f& m, int r) { return *reinterpret_cast<const Vec3f*>(&m.m[4 * r]); }
// one element of a row x column product: ((a0*b0 + a1*b1) + a2*b2) + a3*b3
template <class Rin, template <class> class Ops> inline float dot4(float a0, float b0, float a1, float b1, float a2, float b2,
                                                                  float a3, float b3) { using R = ::mgf::reg_t<Rin>;
    using O = Ops<R>;
    return F(O::add(O::add(O::add(O::mul(a0, b0), O::mul(a1, b1)), O::mul(a2, b2)), O::mul(a3, b3)));
}
template <class Rin> inline float dot4_x87(float a0, float b0, float a1, float b1, float a2, float b2, float a3, float b3) { using R = ::mgf::reg_t<Rin>;
    const float v = dot4<R, FastOps>(a0, b0, a1, b1, a2, b2, a3, b3);
    return v == v ? v : dot4<R, X87Ops>(a0, b0, a1, b1, a2, b2, a3, b3);
}
}  // namespace mat_detail

// ------------------------------------------------------------------ constructors
inline Mat44f identity_matrix() {
    Mat44f r{};
    r.m[0] = r.m[5] = r.m[10] = r.m[15] = 1.0f;
    return r;
}

// 004134F0 BSP_Matrix_Copy4x4X87: dst = src element by element through fld/fstp (a signalling NaN comes out quiet)
inline void copy_matrix_x87(Mat44f& dst, const Mat44f& src) {
    for (int i = 0; i < 16; ++i) {
        const u32 b = x87_copy_bits(bits_of(src.m[i]));
        std::memcpy(&dst.m[i], &b, 4);
    }
}

// 00413920 BSP_Matrix_Multiply4x4: a * b, element ((a_i0*b_0j + a_i1*b_1j) + a_i2*b_2j) + a_i3*b_3j.
// Exact for out == a or out == b: the exe reads row 0 of a and all of b before it writes a value either one still needs.
template <class Rin> inline Mat44f multiply(const Mat44f& a, const Mat44f& b) { using R = ::mgf::reg_t<Rin>;
    Mat44f o;
    for (int i = 0; i < 4; ++i)
        for (int j = 0; j < 4; ++j)
            o.m[4 * i + j] = mat_detail::dot4_x87<R>(a.m[4 * i], b.m[j], a.m[4 * i + 1], b.m[4 + j], a.m[4 * i + 2],
                                                      b.m[8 + j], a.m[4 * i + 3], b.m[12 + j]);
    return o;
}

// 004142E0 BSP_Vector3f_TransformAffinePoint: p * M3x3 + M.row3, element ((M0c*x + M1c*y) + M2c*z) + M3c.
// p is read first (exact for out == p).
template <class Rin, template <class> class Ops> inline float transform_point_column(const Vec3f& p, const Mat44f& M, int c) { using R = ::mgf::reg_t<Rin>;
    using O = Ops<R>;
    return F(O::add(O::add(O::add(O::mul(M.m[c], p.x), O::mul(M.m[4 + c], p.y)), O::mul(M.m[8 + c], p.z)), M.m[12 + c]));
}
template <class Rin> inline Vec3f transform_point(const Vec3f& p, const Mat44f& M) { using R = ::mgf::reg_t<Rin>;
    float o[3];
    for (int c = 0; c < 3; ++c) {
        o[c] = transform_point_column<R, FastOps>(p, M, c);
        if (o[c] != o[c]) o[c] = transform_point_column<R, X87Ops>(p, M, c);
    }
    return Vec3f{o[0], o[1], o[2]};
}

// 00B62D10 BSP_Vector4f_Transform: v * M, element ((x*M0c + y*M1c) + z*M2c) + w*M3c. v is read first (out == v exact).
template <class Rin> inline Vec4f transform_vec4(const Vec4f& v, const Mat44f& M) { using R = ::mgf::reg_t<Rin>;
    float o[4];
    for (int c = 0; c < 4; ++c)
        o[c] = mat_detail::dot4_x87<R>(v.x, M.m[c], v.y, M.m[4 + c], v.z, M.m[8 + c], v.w, M.m[12 + c]);
    return Vec4f{o[0], o[1], o[2], o[3]};
}

// 00439820 BSP_Vector3f_TransformProjectPoint: (p, 1) * M = (x, y, z, w) (stored); inv_w = 1/w (stored);
// result (x*inv_w, y*inv_w, inv_w*z). The exe writes inv_w (when asked) before the result.
template <class Rin, template <class> class Ops> inline Vec3f project_scale(const Vec4f& h, float inv_w) { using R = ::mgf::reg_t<Rin>;
    using O = Ops<R>;
    return Vec3f{F(O::mul(h.x, inv_w)), F(O::mul(h.y, inv_w)), F(O::mul(inv_w, h.z))};
}
template <class Rin> inline Vec3f transform_project_point(const Vec3f& p, const Mat44f& M, float& inv_w) { using R = ::mgf::reg_t<Rin>;
    const Vec4f h = transform_vec4<R>(Vec4f{p.x, p.y, p.z, 1.0f}, M);
    inv_w = F(static_cast<R>(1) / static_cast<R>(h.w));   // one NaN operand at most: plain op
    Vec3f r = project_scale<R, FastOps>(h, inv_w);
    if (r.x != r.x || r.y != r.y || r.z != r.z) r = project_scale<R, X87Ops>(h, inv_w);
    return r;
}

// 00B0D720 BSP_Vector3f_TransformProjective: (v, 1) * M, divided by w; 1/w stays in the register (not stored)
template <class Rin, template <class> class Ops> inline Vec3f projective_scale(const Vec4f& h) { using R = ::mgf::reg_t<Rin>;
    using O = Ops<R>;
    const R inv = O::div(R(1), h.w);
    return Vec3f{F(O::mul(h.x, inv)), F(O::mul(h.y, inv)), F(O::mul(inv, h.z))};
}
template <class Rin> inline Vec3f transform_projective(const Vec3f& v, const Mat44f& M) { using R = ::mgf::reg_t<Rin>;
    const Vec4f h = transform_vec4<R>(Vec4f{v.x, v.y, v.z, 1.0f}, M);
    Vec3f r = projective_scale<R, FastOps>(h);
    if (r.x != r.x || r.y != r.y || r.z != r.z) r = projective_scale<R, X87Ops>(h);
    return r;
}

// 00B64640 BSP_Matrix_BuildRotationX: s = sin a, c = cos a (stored); rows (1,0,0,0) (0,c,s,0) (0,-s,c,0) (0,0,0,1)
inline Mat44f rotation_x(float angle) {
    const float s = mat_detail::x87_sin_float(angle), c = mat_detail::x87_cos_float(angle);
    return Mat44f{{1.f, 0.f, 0.f, 0.f, 0.f, c, s, 0.f, 0.f, mat_detail::sse_negate(s), c, 0.f, 0.f, 0.f, 0.f, 1.f}};
}
// 00B646E0 BSP_Matrix_BuildRotationY: rows (c,0,-s,0) (0,1,0,0) (s,0,c,0) (0,0,0,1)
inline Mat44f rotation_y(float angle) {
    const float s = mat_detail::x87_sin_float(angle), c = mat_detail::x87_cos_float(angle);
    return Mat44f{{c, 0.f, mat_detail::sse_negate(s), 0.f, 0.f, 1.f, 0.f, 0.f, s, 0.f, c, 0.f, 0.f, 0.f, 0.f, 1.f}};
}
// 00B64780 BSP_Matrix_BuildRotationZ: rows (c,s,0,0) (-s,c,0,0) (0,0,1,0) (0,0,0,1)
inline Mat44f rotation_z(float angle) {
    const float s = mat_detail::x87_sin_float(angle), c = mat_detail::x87_cos_float(angle);
    return Mat44f{{c, s, 0.f, 0.f, mat_detail::sse_negate(s), c, 0.f, 0.f, 0.f, 0.f, 1.f, 0.f, 0.f, 0.f, 0.f, 1.f}};
}

// 00467050 BSP_Matrix_SetRotationFromEuler: writes the 3x3 part of M from sin/cos of a, b, c (row 3 and column 3 kept)
template <class Rin, template <class> class Ops> inline void euler_3x3(float out[9], float sa, float ca, float sb, float cb,
                                                                      float sc, float cc) { using R = ::mgf::reg_t<Rin>;
    using O = Ops<R>;
    const R sc_sa = O::mul(sc, sa);
    out[0] = F(O::add(O::mul(cb, cc), O::mul(sb, sc_sa)));
    out[1] = F(O::mul(ca, sc));
    out[2] = F(O::sub(O::mul(sc_sa, cb), O::mul(cc, sb)));
    const R cc_sa = O::mul(cc, sa);
    out[3] = F(O::sub(O::mul(cc_sa, sb), O::mul(sc, cb)));
    out[4] = F(O::mul(cc, ca));
    out[5] = F(O::add(O::mul(sc, sb), O::mul(cb, cc_sa)));
    out[6] = F(O::mul(sb, ca));
    out[7] = mat_detail::sse_negate(sa);
    out[8] = F(O::mul(cb, ca));
}
template <class Rin> inline void set_rotation_from_euler(Mat44f& M, float a, float b, float c) { using R = ::mgf::reg_t<Rin>;
    using namespace mat_detail;
    const float sa = x87_sin_float(a), ca = x87_cos_float(a);
    const float sb = x87_sin_float(b), cb = x87_cos_float(b);
    const float sc = x87_sin_float(c), cc = x87_cos_float(c);
    float o[9];
    euler_3x3<R, FastOps>(o, sa, ca, sb, cb, sc, cc);
    if (any_nan(o, 9)) euler_3x3<R, X87Ops>(o, sa, ca, sb, cb, sc, cc);
    for (int r = 0; r < 3; ++r)
        for (int k = 0; k < 3; ++k) M.m[4 * r + k] = o[3 * r + k];
}

// 0042B6E0 BSP_Matrix_PremultiplyYawThenPitch: M = RotX(-pitch) * (RotY(-yaw) * M)
template <class Rin> inline void premultiply_yaw_then_pitch(Mat44f& M, float pitch, float yaw) { using R = ::mgf::reg_t<Rin>;
    M = multiply<R>(rotation_y(mat_detail::sse_negate(yaw)), M);
    M = multiply<R>(rotation_x(mat_detail::sse_negate(pitch)), M);
}

// 0047C2A0 BSP_Matrix_BuildFromEulerYXZ: (RotZ(angles.z) * RotX(angles.y)) * RotY(angles.x)
template <class Rin> inline Mat44f build_from_euler_yxz(const Vec3f& angles) { using R = ::mgf::reg_t<Rin>;
    const Mat44f y = rotation_y(angles.x), x = rotation_x(angles.y), z = rotation_z(angles.z);
    return multiply<R>(multiply<R>(z, x), y);
}

// 007BB620 BSP_Matrix_GetMaximumBasisLengthSquared: max over rows 0..2 of (x*x + y*y) + z*z (each stored)
template <class Rin, template <class> class Ops> inline float row_length_squared_with(const Vec3f& r) { using R = ::mgf::reg_t<Rin>;
    using O = Ops<R>;
    return F(O::add(O::add(O::mul(r.x, r.x), O::mul(r.y, r.y)), O::mul(r.z, r.z)));
}
template <class Rin> inline float row_length_squared(const Vec3f& r) { using R = ::mgf::reg_t<Rin>;
    const float v = row_length_squared_with<R, FastOps>(r);
    return v == v ? v : row_length_squared_with<R, X87Ops>(r);
}
template <class Rin> inline float max_basis_length_squared(const Mat44f& M) { using R = ::mgf::reg_t<Rin>;
    using mat_detail::row3;
    const float l0 = row_length_squared<R>(row3(M, 0)), l1 = row_length_squared<R>(row3(M, 1)),
                l2 = row_length_squared<R>(row3(M, 2));
    if (l0 >= l1) return (l0 >= l2) ? l0 : l2;
    return (l1 >= l2) ? l1 : l2;
}

// 007C1180 BSP_Sphere_TransformAffine: radius * sqrt(max basis length^2), centre = TransformAffinePoint(centre, M).
// The radius and the centre are read before anything is written (exact for out == sphere).
template <class Rin> inline Sphere3f transform_sphere(const Sphere3f& s, const Mat44f& M) { using R = ::mgf::reg_t<Rin>;
    const float k = crt_sqrt_float(max_basis_length_squared<R>(M));
    float radius = F(FastOps<R>::mul(k, s.radius));
    if (radius != radius) radius = F(X87Ops<R>::mul(k, s.radius));   // k and the radius can both be NaN
    Sphere3f o;
    o.centre = transform_point<R>(s.centre, M);
    o.radius = radius;
    return o;
}

// 00952950 matrix_scale: diag(sx, sy, sz, 1), the three scales copied through fld/fstp (sNaN -> quiet)
inline Mat44f scale_matrix(const float& sx, const float& sy, const float& sz) {
    Mat44f o{};
    const u32 bx = x87_copy_bits(bits_of(sx)), by = x87_copy_bits(bits_of(sy)), bz = x87_copy_bits(bits_of(sz));
    std::memcpy(&o.m[0], &bx, 4);
    std::memcpy(&o.m[5], &by, 4);
    std::memcpy(&o.m[10], &bz, 4);
    o.m[15] = 1.0f;
    return o;
}

// 00B62A10 BSP_Matrix_OrthoOffCenterLH: 2/(r-l), 2/(t-b), 1/(zf-zn), (l+r)/(l-r), (b+t)/(b-t), zn/(zn-zf), rest 0, [15] = 1
template <class Rin, template <class> class Ops> inline Mat44f ortho_off_center_lh_with(float l, float r, float b, float t,
                                                                                      float zn, float zf) { using R = ::mgf::reg_t<Rin>;
    using O = Ops<R>;
    Mat44f o{};
    o.m[15] = 1.0f;
    o.m[0] = F(O::div(R(2), O::sub(r, l)));
    o.m[5] = F(O::div(R(2), O::sub(t, b)));
    o.m[10] = F(O::div(R(1), O::sub(zf, zn)));
    o.m[12] = F(O::div(O::add(l, r), O::sub(l, r)));
    o.m[13] = F(O::div(O::add(b, t), O::sub(b, t)));
    o.m[14] = F(O::div(static_cast<R>(zn), O::sub(zn, zf)));
    return o;
}
template <class Rin> inline Mat44f ortho_off_center_lh(float l, float r, float b, float t, float zn, float zf) { using R = ::mgf::reg_t<Rin>;
    const Mat44f o = ortho_off_center_lh_with<R, FastOps>(l, r, b, t, zn, zf);
    return mat_detail::any_nan(o.m, 16) ? ortho_off_center_lh_with<R, X87Ops>(l, r, b, t, zn, zf) : o;
}

// 00952340 BSP_Vector3f_RotateAboutPoint, the arithmetic around the exe child RotateAboutAxis (0085C3F0):
// offset = p - pivot before the rotation, result = (pivot.x + d.x, d.y + pivot.y, pivot.z + d.z) after it.
template <class Rin, template <class> class Ops> inline Vec3f offset_from_pivot_with(const Vec3f& p, const Vec3f& pivot) { using R = ::mgf::reg_t<Rin>;
    using O = Ops<R>;
    return Vec3f{F(O::sub(p.x, pivot.x)), F(O::sub(p.y, pivot.y)), F(O::sub(p.z, pivot.z))};
}
template <class Rin> inline Vec3f offset_from_pivot(const Vec3f& p, const Vec3f& pivot) { using R = ::mgf::reg_t<Rin>;
    const Vec3f d = offset_from_pivot_with<R, FastOps>(p, pivot);
    return (d.x != d.x || d.y != d.y || d.z != d.z) ? offset_from_pivot_with<R, X87Ops>(p, pivot) : d;
}
template <class Rin, template <class> class Ops> inline Vec3f add_to_pivot_with(const Vec3f& pivot, const Vec3f& d) { using R = ::mgf::reg_t<Rin>;
    using O = Ops<R>;
    return Vec3f{F(O::add(pivot.x, d.x)), F(O::add(d.y, pivot.y)), F(O::add(pivot.z, d.z))};
}
template <class Rin> inline Vec3f add_to_pivot(const Vec3f& pivot, const Vec3f& d) { using R = ::mgf::reg_t<Rin>;
    const Vec3f o = add_to_pivot_with<R, FastOps>(pivot, d);
    return (o.x != o.x || o.y != o.y || o.z != o.z) ? add_to_pivot_with<R, X87Ops>(pivot, d) : o;
}

// ------------------------------------------------------------------ orthonormalisation (rows 0..2, x/y/z only)
// 0085D3D0 BSP_Matrix_OrthonormalizeFromRowX (= 00B62F20 BSP_Matrix_OrthonormalizeRows):
// X = norm(X); Y = norm(Y - X (X.Y)); Z = norm(X x Y)
template <class Rin, template <class> class Ops> inline void orthonormalize_from_row_x_with(Mat44f& M) { using R = ::mgf::reg_t<Rin>;
    using namespace mat_detail;
    Vec3f &x = row3(M, 0), &y = row3(M, 1), &z = row3(M, 2);
    normalize_in_place<R, Ops>(x);
    reject_axis<R, Ops>(y, x);
    normalize_in_place<R, Ops>(y);
    z = cross<R, Ops>(x, y);   // movss copy of the temporary (raw bits)
    normalize_in_place<R, Ops>(z);
}
// 0085DAD0 BSP_Matrix_OrthonormalizeFromRowYThenZ: Y = norm(Y); Z = norm(Z - Y (Y.Z)); X = norm(Y x Z)
template <class Rin, template <class> class Ops> inline void orthonormalize_from_row_y_then_z_with(Mat44f& M) { using R = ::mgf::reg_t<Rin>;
    using namespace mat_detail;
    Vec3f &x = row3(M, 0), &y = row3(M, 1), &z = row3(M, 2);
    normalize_in_place<R, Ops>(y);
    reject_axis<R, Ops>(z, y);
    normalize_in_place<R, Ops>(z);
    x = cross<R, Ops>(y, z);
    normalize_in_place<R, Ops>(x);
}
// 0085DC80 BSP_Matrix_OrthonormalizeBasisRows: Z = norm(Z); d = Y.Z;
// |d| > 0.999: X = norm(X - Z (X.Z)), Y = norm(-(X x Z))   else: Y = norm(Y - Z d), X = norm(Y x Z)
template <class Rin, template <class> class Ops> inline void orthonormalize_basis_rows_with(Mat44f& M) { using R = ::mgf::reg_t<Rin>;
    using namespace mat_detail;
    using O = Ops<R>;
    Vec3f &x = row3(M, 0), &y = row3(M, 1), &z = row3(M, 2);
    normalize_in_place<R, Ops>(z);
    const float d = F(O::add(O::add(O::mul(y.y, z.y), O::mul(y.x, z.x)), O::mul(y.z, z.z)));
    const float abs_d = float_of(bits_of(d) & 0x7FFFFFFFu);
    if (abs_d > 0.99900001287460327f) {
        reject_axis<R, Ops>(x, z);
        normalize_in_place<R, Ops>(x);
        const Vec3f c = cross<R, Ops>(x, z);
        y = Vec3f{sse_negate(c.x), sse_negate(c.y), sse_negate(c.z)};
        normalize_in_place<R, Ops>(y);
    } else {
        const float tx = F(O::mul(d, z.x)), ty = F(O::mul(z.y, d)), tz = F(O::mul(d, z.z));
        y.x = F(O::sub(y.x, tx));
        y.y = F(O::sub(y.y, ty));
        y.z = F(O::sub(y.z, tz));
        normalize_in_place<R, Ops>(y);
        x = cross<R, Ops>(y, z);
        normalize_in_place<R, Ops>(x);
    }
}
#define MGF_MAT_X87_RERUN(name)                                                       \
    template <class Rin> inline void name(Mat44f& M) { using R = ::mgf::reg_t<Rin>;                                  \
        Mat44f t = M;                                                                 \
        name##_with<R, FastOps>(t);                                                   \
        if (mat_detail::any_nan(t.m, 12)) {                                           \
            t = M;                                                                    \
            name##_with<R, X87Ops>(t);                                                \
        }                                                                             \
        M = t;                                                                        \
    }
MGF_MAT_X87_RERUN(orthonormalize_from_row_x)
MGF_MAT_X87_RERUN(orthonormalize_from_row_y_then_z)
MGF_MAT_X87_RERUN(orthonormalize_basis_rows)
#undef MGF_MAT_X87_RERUN

}  // namespace mgf
