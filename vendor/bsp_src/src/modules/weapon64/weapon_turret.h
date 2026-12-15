// weapon_turret.h - a turret turns towards its target angles (stage 11 lane D). No game memory.
#pragma once
#include "weapon_arcs.h"

namespace weapon64 {

constexpr float kOnTarget = 0.0001745329354889691f;       // 0.01 degree: closer than this = there
constexpr float kSlowDownArc = 0.1745329350233078f;       // 10 degrees before the target a turret starts to slow down, to half speed

// The turret's angles: `now` is recomputed from `settled` by every step, also by the in-between steps of a picture frame;
// the end of the fixed step makes it the new settled value.
struct TurretMotion { TurretAngles now, settled, target; };
struct TurretSpeed { float yaw, pitch; };                 // radians per second; 0 or less = jumps to the target
struct TurretStep { float yawLeft, pitchLeft; bool there; };

// 1st half: what is left to turn                                                     exe 0x85AD80 (start)
inline TurretStep begin_turret_step(TurretMotion& m, const TurretSpeed& speed) {
    m.now = m.settled;
    m.target = {wrap_angle(m.target.yaw), wrap_angle(m.target.pitch)};
    if (0.0f >= speed.yaw) m.now.yaw = m.target.yaw;
    if (0.0f >= speed.pitch) m.now.pitch = m.target.pitch;
    TurretStep s;
    s.yawLeft = std::fabs(angle_difference(m.target.yaw, m.now.yaw));
    s.pitchLeft = std::fabs(angle_difference(m.target.pitch, m.now.pitch));
    s.there = kOnTarget > s.yawLeft && kOnTarget > s.pitchLeft;
    return s;
}

namespace detail {
template <class Reg> inline float limit_turn(float turn, float speed, float dt) {
    if (!(load<Reg>(std::fabs(turn)) > load<Reg>(speed) * load<Reg>(dt))) return turn;
    const float direction = 0.0f > turn ? -1.0f : turn > 0.0f ? 1.0f : 0.0f;
    return store(load<Reg>(speed) * load<Reg>(direction) * load<Reg>(dt));
}
}

// 2nd half, only when not there yet                                                   exe 0x85AD80 (rest)
template <class Reg> inline void finish_turret_step(TurretMotion& m, const TurretStep& s, const TurretSpeed& speed, const TurretArcs& arcs, bool slowsDown, float dt) {
    const TurretAngles turn = turn_to_make<Reg>(arcs, m.now, m.target);
    float yaw = detail::limit_turn<Reg>(turn.yaw, speed.yaw, dt), pitch = detail::limit_turn<Reg>(turn.pitch, speed.pitch, dt);
    if (slowsDown) {
        yaw = ramp<Reg>(0.0f, 0.5f, kSlowDownArc, 1.0f, s.yawLeft) * yaw;
        pitch = ramp<Reg>(0.0f, 0.5f, kSlowDownArc, 1.0f, s.pitchLeft) * pitch;
    }
    const float yawBefore = m.now.yaw;
    m.now.yaw = wrap_angle(yawBefore + yaw);
    m.now.pitch = wrap_angle(m.now.pitch + pitch);
    if (!arc_allows<Reg>(arcs, m.now.yaw, m.now.pitch, kMayTurn)) m.now.yaw = yawBefore;
}

// the end of a fixed step                                                            exe 0x859920
inline void settle_turret(TurretMotion& m) { m.settled = {wrap_angle(m.now.yaw), wrap_angle(m.now.pitch)}; }

// may the turret be ordered to these angles? `target` gets them wrapped              exe 0x85ABA0, 0x85A8B0 (reach only)
template <class Reg> inline bool can_reach(const TurretArcs& arcs, TurretAngles wish, TurretAngles& target) {
    target = {wrap_angle(wish.yaw), wrap_angle(wish.pitch)};
    return arc_allows<Reg>(arcs, target.yaw, target.pitch, kMayTurn);
}
template <class Reg> inline bool accepts_target(const TurretArcs& arcs, const TurretSpeed& speed, TurretAngles wish, TurretAngles& target) {
    return can_reach<Reg>(arcs, wish, target) && speed.pitch != 0.0f && speed.yaw != 0.0f;
}

}  // namespace weapon64
