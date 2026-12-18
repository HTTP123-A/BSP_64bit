// mg_mat.h - 4x4 matrix leaves of the math_geom cluster (port_math_geom_1211, 11/12/2026). CHUA THU GAME.
// Matrices = 16 floats, row-vector convention (row 3 = translation). R = float (PC24) | double (PC53).
// stage11_math_1412 (14/12/2026): the arithmetic lives in mgf_mat.h (clean mgf:: functions over Mat44f / Vec3f / Vec4f /
// Sphere3f); every Env function below is a thin adapter (load raw bits, call mgf::, store) with the same name and
// signature as before. ENV remains: angle_vector_6e47a0 (exe child 0042D2E0), rotate_about_point_952340 (exe child
// 0085C3F0; its arithmetic is mgf::offset_from_pivot / add_to_pivot).
#pragma once
#include "mg_vec.h"
#include "mgf_mat.h"

namespace mg {

using M4 = mgf::Mat44f;   // same layout as before (float m[16]); M4{{...}} still works
// raw-bit loads / stores (no float conversion on the way: a signalling NaN stays signalling until the mgf:: code)
template <class E> inline M4 ldm(E& e, u32 a) {
    M4 r;
    for (int i = 0; i < 16; ++i) { const u32 b = e.r32(a + 4 * i); std::memcpy(&r.m[i], &b, 4); }
    return r;
}
template <class E> inline void stm(E& e, u32 a, const M4& r) { for (int i = 0; i < 16; ++i) e.w32(a + 4 * i, mgf::bits_of(r.m[i])); }
template <class E> inline void stm3x3(E& e, u32 a, const M4& r) {   // rows 0..2, columns 0..2
    for (int i = 0; i < 3; ++i)
        for (int k = 0; k < 3; ++k) e.w32(a + 16 * i + 4 * k, mgf::bits_of(r.m[4 * i + k]));
}
template <class E> inline mgf::Vec3f ldv3(E& e, u32 a) {
    mgf::Vec3f v; const u32 b[3] = {e.r32(a), e.r32(a + 4), e.r32(a + 8)}; std::memcpy(&v, b, 12); return v;
}
template <class E> inline void stv3(E& e, u32 a, const mgf::Vec3f& v) {
    e.w32(a, mgf::bits_of(v.x)); e.w32(a + 4, mgf::bits_of(v.y)); e.w32(a + 8, mgf::bits_of(v.z));
}
inline M4 m4_ident() { return mgf::identity_matrix(); }

// 004134F0 BSP_Matrix_Copy4x4X87 (ecx = dst, [4] = src; ret 4; eax = dst): 16 x (fld/fstp dword), in order
template <class E> inline u32 m4_copy_4134f0(E& e, u32 dst, u32 src) {
    M4 d;
    mgf::copy_matrix_x87(d, ldm(e, src));
    stm(e, dst, d);
    return dst;
}
// 00413920 BSP_Matrix_Multiply4x4 (ecx = A, [4] = out, [8] = B; ret 8; eax = out): out = A * B
template <class R> inline M4 m4_mul(const M4& A, const M4& B) { return mgf::multiply<R>(A, B); }
// memory form: exact for out == A / out == B (see mgf::multiply); a partial overlap of out with A or B is not modelled
template <class R, class E> inline u32 m4_mul_413920(E& e, u32 A, u32 out, u32 B) {
    stm(e, out, mgf::multiply<R>(ldm(e, A), ldm(e, B)));
    return out;
}
// 004142E0 BSP_Vector3f_TransformAffinePoint (ecx = p, [4] = out, [8] = M; ret 8; eax = out): out = p * M3x3 + M.row3
template <class R, class E> inline u32 xform_point_4142e0(E& e, u32 p, u32 out, u32 M) {
    stv3(e, out, mgf::transform_point<R>(ldv3(e, p), ldm(e, M)));
    return out;
}
template <class R> inline V3 xform_point(const V3& p, const M4& M) { return to_v3(mgf::transform_point<R>(to_vec3f(p), M)); }
// 00B62D10 BSP_Vector4f_Transform (ecx = v4, [4] = out, [8] = M; ret 8; eax = out): out = v4 * M
template <class R, class E> inline u32 vec4_xform_b62d10(E& e, u32 v, u32 out, u32 M) {
    mgf::Vec4f in;
    const u32 b[4] = {e.r32(v), e.r32(v + 4), e.r32(v + 8), e.r32(v + 12)};
    std::memcpy(&in, b, 16);
    const mgf::Vec4f o = mgf::transform_vec4<R>(in, ldm(e, M));
    e.w32(out, mgf::bits_of(o.x)); e.w32(out + 4, mgf::bits_of(o.y));
    e.w32(out + 8, mgf::bits_of(o.z)); e.w32(out + 12, mgf::bits_of(o.w));
    return out;
}
// 00439820 BSP_Vector3f_TransformProjectPoint (ecx = out, edx = p, [4] = M, [8] = float* w_out (may be 0); ret 8; eax = out)
template <class R, class E> inline u32 xform_project_439820(E& e, u32 out, u32 p, u32 M, u32 wout) {
    float inv_w;
    const mgf::Vec3f r = mgf::transform_project_point<R>(ldv3(e, p), ldm(e, M), inv_w);
    if (wout) e.w32(wout, mgf::bits_of(inv_w));   // the exe writes w_out first
    stv3(e, out, r);
    return out;
}
// 00B64640 / 00B646E0 / 00B64780 BSP_Matrix_BuildRotationX / Y / Z (ecx = out, edx = &angle; ret 0; eax = out)
inline void sincos_f(float a, float& s, float& c) { s = mgf::mat_detail::x87_sin_float(a); c = mgf::mat_detail::x87_cos_float(a); }
inline M4 rot_x(float a) { return mgf::rotation_x(a); }
inline M4 rot_y(float a) { return mgf::rotation_y(a); }
inline M4 rot_z(float a) { return mgf::rotation_z(a); }
template <class E> inline u32 rot_x_b64640(E& e, u32 out, u32 pa) { stm(e, out, mgf::rotation_x(ldf(e, pa))); return out; }
template <class E> inline u32 rot_y_b646e0(E& e, u32 out, u32 pa) { stm(e, out, mgf::rotation_y(ldf(e, pa))); return out; }
template <class E> inline u32 rot_z_b64780(E& e, u32 out, u32 pa) { stm(e, out, mgf::rotation_z(ldf(e, pa))); return out; }

// 00467050 BSP_Matrix_SetRotationFromEuler (ecx = M, a, b, c; ret 0Ch; eax = M): writes the 3x3 part only
template <class R, class E> inline u32 rot_from_euler_467050(E& e, u32 M, float a, float b, float c) {
    M4 m = ldm(e, M);
    mgf::set_rotation_from_euler<R>(m, a, b, c);
    stm3x3(e, M, m);
    return M;
}
// 0042B6E0 BSP_Matrix_PremultiplyYawThenPitch (ecx = M, [4] = pitch, [8] = yaw; ret 8; eax = M):
// M = RotX(-pitch) * (RotY(-yaw) * M)   (RotY uses the SECOND stack arg [esp+0xcc] after sub esp,0C4h)
template <class R, class E> inline u32 premul_yaw_pitch_42b6e0(E& e, u32 M, float pitch, float yaw) {
    M4 m = ldm(e, M);
    mgf::premultiply_yaw_then_pitch<R>(m, pitch, yaw);
    stm(e, M, m);
    return M;
}

// 0047C2A0 BSP_Matrix_BuildFromEulerYXZ (ecx = out, edx = float[3] angles; ret 0; eax = out): out = (RotZ(a2) * RotX(a1)) * RotY(a0)
template <class R, class E> inline u32 from_euler_yxz_47c2a0(E& e, u32 out, u32 ang) {
    stm(e, out, mgf::build_from_euler_yxz<R>(ldv3(e, ang)));
    return out;
}

// 007BB620 BSP_Matrix_GetMaximumBasisLengthSquared (ecx = M; ret 0) -> ST0 = max |row i|^2, i = 0..2
template <class R> inline float row_len2(const float* r) { return mgf::row_length_squared<R>(mgf::Vec3f{r[0], r[1], r[2]}); }
template <class R, class E> inline float max_basis_len2_7bb620(E& e, u32 M) { return mgf::max_basis_length_squared<R>(ldm(e, M)); }
// 007C1180 BSP_Sphere_TransformAffine (ecx = sphere {c3, r}, [4] = out, [8] = M; ret 8; eax = out)
template <class R, class E> inline u32 sphere_xform_7c1180(E& e, u32 sph, u32 out, u32 M) {
    mgf::Sphere3f s;
    s.centre = ldv3(e, sph);
    s.radius = ldf(e, sph + 0xC);
    const mgf::Sphere3f o = mgf::transform_sphere<R>(s, ldm(e, M));
    stv3(e, out, o.centre);
    e.w32(out + 0xC, mgf::bits_of(o.radius));
    return out;
}
// 006E47A0 BSP_Matrix_GetAngleVector (ecx = M, edx = out float3; ret 0; eax = out)
// ENV remains: the whole body is the exe child 0042D2E0 BSP_Matrix_ExtractNormalizedBasisAngles (ecx = M, edx = out,
// [4] = out+4, [8] = out+8; ret 8), no arithmetic of its own
template <class E> inline u32 angle_vector_6e47a0(E& e, u32 M, u32 out) {
    cv(e, ::game::exe::fn::matrix::extractNormalizedBasisAngles, M, {out + 4, out + 8}, out);
    return out;
}

// 00B0D720 BSP_Vector3f_TransformProjective (ecx = v in/out, edx = M; ret 0): (v,1) * M, divide by w (1/w not spilled)
template <class R, class E> inline void xform_projective_b0d720(E& e, u32 v, u32 M) {
    stv3(e, v, mgf::transform_projective<R>(ldv3(e, v), ldm(e, M)));
}
// 00952950 matrix_scale (ecx = out, sx, sy, sz; ret 0Ch; eax = out): out = diag(sx, sy, sz, 1) (via Copy4x4X87)
template <class E> inline u32 m4_scale_952950(E& e, u32 out, u32 sx, u32 sy, u32 sz) {
    float x, y, z;
    std::memcpy(&x, &sx, 4); std::memcpy(&y, &sy, 4); std::memcpy(&z, &sz, 4);
    stm(e, out, mgf::scale_matrix(x, y, z));
    return out;
}
// 00B62A10 BSP_Matrix_OrthoOffCenterLH (ecx = out, l, r, b, t, zn, zf; ret 18h; eax = out)
template <class R, class E> inline u32 ortho_lh_b62a10(E& e, u32 o, float l, float r, float b, float t, float zn, float zf) {
    stm(e, o, mgf::ortho_off_center_lh<R>(l, r, b, t, zn, zf));
    return o;
}
// 00952340 BSP_Vector3f_RotateAboutPoint (ecx = out, edx = pivot, [4] = axis*, [8] = p*, [C] = angle; ret 0Ch; eax = out)
// ENV remains: child 0085C3F0 BSP_Vector3f_RotateAboutAxis (ecx = out, edx = v, axis*, angle; ret 8) stays in exe (in
// place on the local d); the arithmetic around it is mgf::offset_from_pivot / mgf::add_to_pivot
template <class R, class E> inline u32 rotate_about_point_952340(E& e, u32 out, u32 pv, u32 axis, u32 p, u32 ang) {
    const u32 mk = e.local_mark();
    const u32 d = e.local(12);
    stv3(e, d, mgf::offset_from_pivot<R>(ldv3(e, p), ldv3(e, pv)));
    cv(e, ::game::exe::fn::turningGun::turnVector, d, {axis, xcopy(ang)}, d);
    const mgf::Vec3f rotated = ldv3(e, d);
    e.local_release(mk);
    stv3(e, out, mgf::add_to_pivot<R>(ldv3(e, pv), rotated));   // pivot read after the child call, like the exe
    return out;
}

// ---- orthonormalisation family (capstone 0085D3D0 / 0085DAD0 / 0085DC80 / 00B62F20): rows 0..2, x/y/z only
// 0085D3D0 BSP_Matrix_OrthonormalizeFromRowX / 00B62F20 BSP_Matrix_OrthonormalizeRows (ecx = M; ret 0)
template <class R, class E> inline void ortho_from_x_85d3d0(E& e, u32 M) {
    M4 m = ldm(e, M);
    mgf::orthonormalize_from_row_x<R>(m);
    stm3x3(e, M, m);
}
// 0085DAD0 BSP_Matrix_OrthonormalizeFromRowYThenZ (ecx = M; ret 0)
template <class R, class E> inline void ortho_from_yz_85dad0(E& e, u32 M) {
    M4 m = ldm(e, M);
    mgf::orthonormalize_from_row_y_then_z<R>(m);
    stm3x3(e, M, m);
}
// 0085DC80 BSP_Matrix_OrthonormalizeBasisRows (ecx = M; ret 0)
template <class R, class E> inline void ortho_basis_85dc80(E& e, u32 M) {
    M4 m = ldm(e, M);
    mgf::orthonormalize_basis_rows<R>(m);
    stm3x3(e, M, m);
}

}  // namespace mg
