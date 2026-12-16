// mg_geom3.h - Env adapters of mgf_geom3.h (job stage11_wire_1412, agent D, 14/12/2026). CHUA THU trong game.
// NOT hooked yet (rest_lift rl_game32.cpp sites 11 / 17 / 41 / 47 and b8 fB63F10 still own these addresses).
// Each adapter: raw-bit loads (a signalling NaN stays signalling until the mgf:: code), child / virtual calls through
// the Env in the exe's order, store. R = float (PC24) | double (PC53).
#pragma once
#include "mg_geom2.h"
#include "mgf_geom3.h"

namespace mg {

// 00B63F10 BSP_Matrix_BuildLookAt (ecx = out, edx = eye, [4] = target, [8..10] = up by value; ret 10h) -> eax = out
template <class R, class E> inline u32 look_at_b63f10(E& e, u32 out, u32 eye, u32 target, u32 ux, u32 uy, u32 uz) {
    const u32 w[3] = {ux, uy, uz};
    mgf::Vec3f up;
    std::memcpy(&up, w, 12);
    stm(e, out, mgf::look_at<R>(ld_raw<mgf::Vec3f>(e, eye), ld_raw<mgf::Vec3f>(e, target), up));
    return out;
}

// 0085E4D0 BSP_Matrix_RotateByAngularVelocity (ecx = out, edx = in, [4..C] = w.x, w.y, w.z, [10] = dt; ret 10h).
// The look-at eye is the exe global vec3 at 0xF87574 (always zero, see mgf_geom3.h); out is untouched when |w| ~ 0.
constexpr u32 kZeroVec3 = ::game::exe::var::nowhere;
template <class R, class E> inline void rotate_angvel_85e4d0(E& e, u32 out, u32 in, u32 wx, u32 wy, u32 wz, u32 dt) {
    const u32 w[3] = {wx, wy, wz};
    mgf::Vec3f v;
    std::memcpy(&v, w, 12);
    mgf::Mat44f m;
    if (mgf::rotate_by_angular_velocity<R>(m, ldm(e, in), v, mgf::float_of(dt), ld_raw<mgf::Vec3f>(e, kZeroVec3)))
        stm(e, out, m);
}

// 00480A90 BSP_WeightedIndex_PickBySeed (ecx = seed, edx = std::vector<float>*: +4 begin, +8 end; ret 0) -> eax.
// ENV remains: the vector (begin / end; 0043EC30 size = begin ? (end - begin) >> 2 : 0; the CRT
// _invalid_parameter branch cannot be taken for i < size).
template <class R, class E> inline u32 weighted_pick_480a90(E& e, u32 seed, u32 vec) {
    const u32 begin = e.r32(vec + 4);
    const u32 count = begin ? static_cast<u32>(static_cast<int32_t>(e.r32(vec + 8) - begin) >> 2) : 0u;
    return mgf::weighted_index_pick<R>(seed, count, [&](u32 i) { return mgf::float_of(e.r32(begin + 4 * i)); });
}

// 006058A0 Owner168_ComputeWeightedScore (ecx = self; ret 0) -> ST0.
// ENV remains: the 5 virtual calls (child +5C / +210 / +220, owner +38 / +34), 00414DB0 RefreshWorld when pose +C8 is 0.
template <class R, class E> inline float weighted_score_6058a0(E& e, u32 self) {
    auto vt = [&](u32 obj, u32 off) { return e.r32(e.r32(obj) + off); };
    mgf::WeightedScoreIn in{};
    u32 c = e.r32(e.r32(self + 0x168) + 0x48);
    for (; c; c = e.r32(c + 0x44))
        if ((ci(e, vt(c, 0x5C), c, {0x25u}) & 0xFF) && (ci(e, vt(c, 0x210), c, {0x2Bu, 0u}) & 0xFF)) break;
    if (c) {
        const u32 res = ci(e, vt(c, 0x220), c, {0u});
        const u32 pose = e.r32(self + 0x168);
        if (!(e.r32(pose + 0xC8) & 0xFF)) cv(e, ::game::exe::fn::entity::refreshWorld, pose, {});
        in.has_child = true;
        in.num = mgf::float_of(e.r32(pose + 0x100));
        in.den = mgf::float_of(e.r32(res + 0xE0));
    }
    in.b54 = mgf::float_of(e.r32(e.r32(self + 0x168) + 0xB54));
    {
        const u32 o = e.r32(self + 0x168);
        in.speed = cd(e, vt(o, 0x38), o, {});
    }
    if (in.speed > 1.0) {
        const u32 mk = e.local_mark();
        const u32 tmp = e.local(12);
        const u32 o = e.r32(self + 0x168);
        in.velocity = ld_raw<mgf::Vec3f>(e, ci(e, vt(o, 0x34), o, {tmp}));
        const u32 pose = e.r32(self + 0x168);
        if (!(e.r32(pose + 0xC8) & 0xFF)) cv(e, ::game::exe::fn::entity::refreshWorld, pose, {});
        in.row = ld_raw<mgf::Vec3f>(e, pose + 0xDC);
        e.local_release(mk);
    }
    return mgf::weighted_score<R>(in);
}

// 0092D000 BSP_GroundRayMarch (ecx = self, [4] = step, [8] = start, [C] = out; ret 0Ch) -> eax = the last al of the query.
// ENV remains: 00903860 World_GroundHeightAt (ecx = [[self+1C]+30], point = out, &h; ret 8) per step; out is stored
// before each query (the exe's out holds the same bits there). step must not alias out (the exe re-reads it).
constexpr u32 kGroundHeightAt = ::game::exe::fn::planes::groundHeight;
template <class R, class E> inline u32 ground_march_92d000(E& e, u32 self, u32 step, u32 start, u32 out) {
    const mgf::Vec3f st = ld_raw<mgf::Vec3f>(e, step), s0 = ld_raw<mgf::Vec3f>(e, start);
    const u32 mk = e.local_mark();
    const u32 hp = e.local(4);
    u32 last = 0;
    auto ground = [&](const mgf::Vec3f& p, float& h) {
        st_raw(e, out, p);
        e.w32(hp, mgf::bits_of(h));
        last = ci(e, kGroundHeightAt, e.r32(e.r32(self + 0x1C) + 0x30), {out, hp});
        h = mgf::float_of(e.r32(hp));
        return (last & 0xFF) != 0;
    };
    mgf::Vec3f o;
    mgf::ground_ray_march<R>(o, st, s0, ground);
    st_raw(e, out, o);
    e.local_release(mk);
    return last;
}

}  // namespace mg
