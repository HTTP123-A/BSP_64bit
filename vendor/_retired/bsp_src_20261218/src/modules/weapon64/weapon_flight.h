// weapon_flight.h - how shells, bombs, rockets, depth charges and torpedoes move in one step, and when a flak shell bursts (stage 11 lane D, group 2).
// No game memory: the caller reads the state, the height of the waves and the settings. Times in seconds, angles in radians, metres.
#pragma once
#include "weapon_aim.h"

namespace weapon64 {

constexpr double kGravity = 9.8100004196166992;

// ---------------------------------------------------------------------------------------------------------------- shells         exe 0x6E65C0, 0x6E65F0
template <class Reg> inline void shell_falls(Vec3& v, float dt) { v.y = store(load<Reg>(v.y) - load<Reg>(dt) * constant<Reg>(kGravity)); }
inline void water_brakes(Vec3& v, float dt) { v = plus(v, times({-v.x, -v.y, -v.z}, dt)); }

// ---------------------------------------------------------------------------------------------------------------- axes of a body
// makes the axes square again: forward keeps its direction, up is corrected; if up lies along forward, right is taken instead         exe 0x85DC80
template <class Reg> inline void square_to_forward(Axes& a) {
    a.forward = unit<Reg>(a.forward);
    const float along = store(dot_yxz<Reg>(a.up, a.forward));
    if (load<Reg>(std::fabs(along)) > constant<Reg>(0.9990000128746033)) {
        a.right = unit<Reg>(minus(a.right, times(a.forward, store(dot_yxz<Reg>(a.forward, a.right)))));
        const Vec3 down = cross<Reg>(a.right, a.forward);
        a.up = unit<Reg>({-0.0f - down.x, -0.0f - down.y, -0.0f - down.z});
    } else {
        a.up = unit<Reg>(minus(a.up, times(a.forward, along)));
        a.right = unit<Reg>(cross<Reg>(a.up, a.forward));
    }
}
// v turned around `axis` (length 1)                                                    exe 0x85C3F0
template <class Reg> inline Vec3 turned_around(const Vec3& v, const Vec3& axis, float angle) {
    const Vec3 along = times(axis, store(dot_yxz<Reg>(v, axis))), across = minus(v, along);
    if (kTiny > static_cast<double>(store(dot_yxz<Reg>(across, across)))) return v;
    const float s = static_cast<float>(std::sin(static_cast<double>(angle))), c = static_cast<float>(std::cos(static_cast<double>(angle)));
    return plus(plus(times(across, c), along), times(cross<Reg>(axis, across), s));
}
template <class Reg> inline void turn_body(Axes& a, const Vec3& axis, float angle) {    // axis: a copy of one of its own axes        exe 0x85E880
    const Vec3 k = axis;
    a.forward = turned_around<Reg>(a.forward, k, angle);
    a.up = turned_around<Reg>(a.up, k, angle);
    square_to_forward<Reg>(a);
}
inline float held_within(float x, float most) { const float y = x > most ? most : x; return -most > y ? -most : y; }

// ---------------------------------------------------------------------------------------------------------------- bombs, rockets, depth charges in the air     exe 0x6E1510
// They fall (unless the class floats), feel the acceleration they got when they were dropped, and their nose follows the flight slowly.
template <class Reg> inline void bomb_flies(Vec3& v, Axes& a, const Vec3& acceleration, bool falls, float dt) {
    if (falls) { shell_falls<Reg>(v, dt); v = plus(v, times(acceleration, dt)); }
    const float speed = length_of<Reg>(v), inverse = speed > 0.0f ? 1.0f / speed : 0.0f;
    a.forward.y = store(load<Reg>(a.forward.y) * constant<Reg>(0.8999999761581421) + load<Reg>(inverse * v.y) * constant<Reg>(0.10000000149011612));
    square_to_forward<Reg>(a);
}

// ---------------------------------------------------------------------------------------------------------------- torpedoes in the water
constexpr float kNoHeading = 10000.0f;
struct TorpedoLaw {
    float thrust, brakeAlong, brakeAcross;                 // per second
    float runDepth, depthGain, waveGain;                   // how hard it holds its depth, how much of the waves it follows
    float turnRate;                                        // degrees per second
};
// the nose comes back to level                                                         exe 0x857480, part
template <class Reg> inline void torpedo_levels(Axes& a, float dt) {
    a.forward.y = store(load<Reg>(a.forward.y) + (load<Reg>(0.0f) - load<Reg>(a.forward.y)) * (load<Reg>(dt) * constant<Reg>(3.0)));
    square_to_forward<Reg>(a);
}
// climbs or sinks to its depth, at most 5 m/s                                          exe 0x856BB0, part
template <class Reg> inline float torpedo_depth(const TorpedoLaw& law, float climb, float y, float waveHeight, float dt) {
    const float below = y - law.runDepth;
    const float push = store(load<Reg>(0.0f) - (load<Reg>(below) * load<Reg>(law.depthGain) - load<Reg>(law.waveGain) * load<Reg>(waveHeight)));
    return held_within(store(load<Reg>(push) * load<Reg>(dt) + load<Reg>(climb)), 5.0f);
}
// turns towards its heading. yaw: where it points now; factor: the game's difficulty settings                        exe 0x856BB0, part
template <class Reg> inline void torpedo_turns(Axes& a, const TorpedoLaw& law, float yaw, float heading, float factor, float dt) {
    const float most = store(load<Reg>(law.turnRate) * load<Reg>(kPi) / constant<Reg>(180.0) * load<Reg>(factor));
    turn_body<Reg>(a, a.up, held_within(-angle_difference(yaw, heading), most) * dt);
}
// a homing torpedo points at its target: first up or down, then to the side. rates in radians per second              exe 0x856BB0, part
template <class Reg> inline void torpedo_homes(Axes& a, PitchYaw is, PitchYaw wanted, float pitchRate, float yawRate, float dt) {
    turn_body<Reg>(a, a.right, held_within(angle_difference(is.pitch, wanted.pitch), pitchRate * dt));
    turn_body<Reg>(a, a.up, held_within(-angle_difference(is.yaw, wanted.yaw), yawRate * dt));
}
// the water brakes it, more across than along; the engine pushes it forward             exe 0x857480, part
template <class Reg> inline void torpedo_swims(Vec3& v, const Vec3& forward, const TorpedoLaw& law, float factor, float dt) {
    const Vec3 along = times(forward, store(dot_yxz<Reg>(forward, v))), across = minus(v, along);
    const float keepAcross = store(load<Reg>(1.0f) - load<Reg>(law.brakeAcross) * load<Reg>(dt)), keepAlong = store(load<Reg>(1.0f) - load<Reg>(law.brakeAlong) * load<Reg>(dt));
    v = plus(plus(times(along, keepAlong), times(across, keepAcross)), times(times(times(forward, law.thrust), factor), dt));
}
// The whole step in the exe's order: level, steer, swim.
struct TorpedoHoming { bool on, dives; PitchYaw wanted; float pitchRate, yawRate; };   // dives: its target is a submarine under water, it may leave its depth
template <class Reg> inline void torpedo_step(Vec3& v, Axes& a, const TorpedoLaw& law, const TorpedoHoming& home, PitchYaw is, float yaw, float heading, float y, float waveHeight,
                                              float turnFactor, float pushFactor, float dt) {
    torpedo_levels<Reg>(a, dt);
    if (home.on && home.dives) torpedo_homes<Reg>(a, is, home.wanted, home.pitchRate, home.yawRate, dt);
    else {
        if (home.on) turn_body<Reg>(a, a.right, is.pitch); // no target under water: back to level
        v.y = torpedo_depth<Reg>(law, v.y, y, waveHeight, dt);
        torpedo_turns<Reg>(a, law, yaw, heading, turnFactor, dt);
    }
    torpedo_swims<Reg>(v, a.forward, law, pushFactor, dt);
}
// squared distance; the exe stores every square                                        exe 0x4193E0
template <class Reg> inline float distance2(const Vec3& a, const Vec3& b) { const Vec3 d = minus(a, b); return store(load<Reg>(d.x * d.x) + load<Reg>(d.y * d.y) + load<Reg>(d.z * d.z)); }

// ---------------------------------------------------------------------------------------------------------------- flak shells    exe 0x70C370
// The way of one step, from the last place to this one.
struct FlakStep { float length; Vec3 direction, middle; };
template <class Reg> inline FlakStep flak_step(const Vec3& last, const Vec3& now) {
    const Vec3 way = minus(now, last); const float n = length_or_zero<Reg>(way);
    return {n, {way.x / n, way.y / n, way.z / n}, times(plus(now, last), 0.5f)};
}
// how near (squared) a plane must be for this shell to arm itself: burst radius + half a step, at most 300 m
template <class Reg> inline float flak_reach2(float length, float burstRadius) {
    const Reg r = load<Reg>(length) * constant<Reg>(0.5) + load<Reg>(burstRadius + burstRadius); const float r2 = store(r * r);
    return 90000.0f > r2 ? r2 : 90000.0f;
}
template <class Reg> inline float flak_gap2(const Vec3& plane, const Vec3& middle) { const Vec3 d = minus(plane, middle); return store(dot_yxz<Reg>(d, d)); }
// the way the shell still flies until it bursts; meeting: where it meets the plane, extra: how much later this shell bursts
template <class Reg> inline float flak_fuse(const FlakStep& s, const Vec3& last, const Vec3& meeting, float extra) {
    const float fuse = extra + store(dot_yxz<Reg>(minus(meeting, last), s.direction));
    return 0.0f > fuse ? 0.0f : fuse;
}

// ---------------------------------------------------------------------------------------------------------------- the line of one step, for the hit test     exe 0x84BF00, part
struct FlightLine { Vec3 direction; bool moves; };
template <class Reg> inline FlightLine flight_line(const Vec3& from, const Vec3& to) {
    const Vec3 way = minus(to, from);
    return {unit<Reg>(way), !(static_cast<double>(store(dot_yxz<Reg>(way, way))) <= 1.0000000116860974e-07)};
}

}  // namespace weapon64
