// weapon_aim.h - where a gun has to point: lead on a moving target, the arc of a falling shell, the aiming error of the gunners
// (stage 11 lane D). No game memory: the caller reads the positions, the random numbers and the settings.
#pragma once
#include "weapon_rotation.h"

namespace weapon64 {

constexpr double kTiny = 9.999999747378752e-05;            // 1e-4 as a float

// |v|, 0 below a length of 1e-5                                                       exe 0x42B2F0
template <class Reg> inline float length_or_zero(const Vec3& v) {
    const float square = store(dot_yxz<Reg>(v, v));
    return static_cast<double>(square) > 1e-10 ? square_root(square) : 0.0f;
}
// |v|, at least 1e-5: safe to divide by                                               exe 0x42B260
template <class Reg> inline float length_at_least_tiny(const Vec3& v) {
    const float square = store(dot_yxz<Reg>(v, v));
    return static_cast<double>(square) > 1e-10 ? square_root(square) : 1e-5f;
}

// ---------------------------------------------------------------------------------------------------------------- meeting a moving target
struct MeetingTimes { uint32_t count; float first, second; };   // count 1: only `first` is usable; 0 with first < 0: no meeting

// When does a shot of `speed` from `shooter` meet a target that moves in a straight line?   |gap + velocity t| = speed t       exe 0x8FB8D0
template <class Reg> inline MeetingTimes meeting_times(const Vec3& shooter, const Vec3& target, float speed, const Vec3& velocity) {
    const Vec3 gap = minus(shooter, target);
    const float a = store(dot_yxz<Reg>(velocity, velocity)) - speed * speed;
    const float b = store(dot_yxz<Reg>(velocity, gap)), c = store(dot_yxz<Reg>(gap, gap));
    MeetingTimes t{0, 0.0f, 0.0f};
    if (kTiny > a && a > -kTiny) {                                          // same speed: a straight equation
        if (kTiny > b && b > -kTiny) return t;
        const float only = c / b;
        return {1, 0.0f > only ? 0.0f : only, 0.0f};
    }
    const float inner = store(load<Reg>(b) * load<Reg>(b) - load<Reg>(a) * constant<Reg>(4.0) * load<Reg>(c));
    if (0.0f > inner) return t;
    const Reg root = load<Reg>(square_root(inner)), twoA = load<Reg>(a) + load<Reg>(a), rb = load<Reg>(b);
    const bool opens = a > 0.0f;                                            // the target is faster than the shot
    t.first = store((opens ? root + rb : rb - root) / twoA);
    if (0.0f > t.first) return t;
    t.second = store((opens ? rb - root : rb + root) / twoA);
    t.count = 0.0f > t.second ? 1 : 2;
    return t;
}
// the place of that meeting; false = none                                              exe 0x8FBB00
template <class Reg> inline bool meeting_point(const Vec3& shooter, const Vec3& target, float speed, const Vec3& velocity, Vec3& point) {
    const MeetingTimes m = meeting_times<Reg>(shooter, target, speed, velocity);
    if (!m.count) return false;
    const float t = m.count == 2 ? m.second : m.first;
    point = {target.x + velocity.x * t, target.y + velocity.y * t, target.z + velocity.z * t};
    return true;
}

// ---------------------------------------------------------------------------------------------------------------- lead of a gunner
struct LeadRequest {
    Vec3 gun, target;
    Vec3 targetVelocity, targetTurning;                    // turning: radians per second around x, y, z; only planes, 0 for the others
    Vec3 ownVelocity;                                      // of the unit that carries the gun; 0 for guns on ships
    float shellSpeed;
    float extraTime, extraTimePerKm;                       // game settings: gunners aim a little further ahead
    bool onWater;                                          // a ship: its up and down is ignored
};
struct Lead { Vec3 point; float distance; };

// the velocity of a plane that goes on turning with `rates` for a second
template <class Reg> inline Vec3 velocity_after_turn(const Vec3& now, const Vec3& rates) { return placed<Reg>(now, turned_for_a_second<Reg>(rates), {0, 0, 0}); }
inline Vec3 mean_velocity(const Vec3& now, const Vec3& later) { return {(later.x + now.x) * 0.5f, (later.y + now.y) * 0.5f, (now.z + later.z) * 0.5f}; }

namespace detail {
// flight time to a target at distance `reach` in direction `to`, 0 when it cannot be caught
template <class Reg> inline float lead_time(float reach, const Vec3& to, const Vec3& v, float speed) {
    const float away = store(load<Reg>(to.x) * load<Reg>(v.x) + load<Reg>(to.y) * load<Reg>(v.y) + load<Reg>(to.z) * load<Reg>(v.z));
    const float square = store(dot_yxz<Reg>(v, v));
    const float across = store(load<Reg>(square) - load<Reg>(away) * load<Reg>(away));
    if (0.01f > across) {                                                   // it comes straight at us or flies straight away
        const float t = store(load<Reg>(reach) / (load<Reg>(speed) - load<Reg>(away)));
        return 0.0f > t ? 0.0f : t;
    }
    const Reg shot = load<Reg>(speed) * load<Reg>(speed);
    if (!(shot > load<Reg>(square) * constant<Reg>(1.5))) return 0.0f;      // too fast for this shell
    const float a = store(load<Reg>(square) - shot), b = store((load<Reg>(reach) + load<Reg>(reach)) * load<Reg>(away)), c = store(load<Reg>(reach) * load<Reg>(reach));
    const float inner = store(load<Reg>(b) * load<Reg>(b) - load<Reg>(a) * constant<Reg>(4.0) * load<Reg>(c));
    float t1 = 0.0f, t2 = 0.0f;
    if (inner >= 0.0f) {
        const Reg root = load<Reg>(square_root(inner)), twoA = load<Reg>(a) + load<Reg>(a), minusB = load<Reg>(-b);
        t1 = store((minusB + root) / twoA);
        t2 = store((minusB - root) / twoA);
    }
    const float t = 0.0f > t1 || (t2 >= 0.0f && t1 > t2) ? t2 : t1;
    return 0.0f > t ? 0.0f : t;
}
}

// where to aim so that shell and target meet, and how far that is                        exe 0x901C20
template <class Reg> inline Lead lead_target(const LeadRequest& q) {
    if (2.0f > q.shellSpeed) return {q.target, length_or_zero<Reg>(minus(q.target, q.gun))};   // no shell worth the name: aim at the target itself
    Vec3 v = q.targetVelocity;
    if (store(dot_yxz<Reg>(q.targetTurning, q.targetTurning)) > 0.001f) v = mean_velocity(v, velocity_after_turn<Reg>(v, q.targetTurning));   // a turning plane: between now and a second later
    v = minus(v, q.ownVelocity);
    if (q.onWater) v.y = 0.0f;
    const Vec3 gap = minus(q.target, q.gun);
    const float reach = length_or_zero<Reg>(gap);
    Lead out{q.target, 0.0f};
    if (reach > 1.0f) {
        float t = detail::lead_time<Reg>(reach, {gap.x / reach, gap.y / reach, gap.z / reach}, v, q.shellSpeed);
        constexpr float kLongest = 12.0f;                                   // seconds
        if (0.0f > t) t = 0.0f; else if (t > kLongest) t = kLongest;
        t = q.extraTime + t;
        t = store(load<Reg>(q.extraTimePerKm) * (load<Reg>(reach) / constant<Reg>(1000.0)) + load<Reg>(t));
        out.point = {v.x * t + q.target.x, t * v.y + q.target.y, t * v.z + q.target.z};
    }
    out.distance = length_or_zero<Reg>(minus(out.point, q.gun));
    return out;
}

// ---------------------------------------------------------------------------------------------------------------- directions
template <class Reg> inline float arc_sine(float x) {                                                          // exe 0x42CF10, through atan
    if (x > 1.0f) return 1.57079637f;
    if (-1.0f > x) return -1.57079637f;
    const float root = square_root(1.0f - x * x);
    const float quotient = store(load<Reg>(x) / (load<Reg>(root) + constant<Reg>(1.0)));
    const float half = static_cast<float>(std::atan(static_cast<double>(quotient)));
    return half + half;
}
inline float arc_tangent(float y, float x) { return static_cast<float>(std::atan2(static_cast<double>(y), static_cast<double>(x))); }
template <class Reg> inline PitchYaw angles_of(const Vec3& direction) {                                         // exe 0x521370
    const float y = -1.0f > direction.y ? -1.0f : direction.y > 1.0f ? 1.0f : direction.y;
    return {arc_sine<Reg>(y), arc_tangent(direction.x, direction.z)};
}
inline Vec3 direction_of(const PitchYaw& a) {                                                                   // exe 0x4B4D80
    const float cp = static_cast<float>(std::cos(static_cast<double>(a.pitch))), sp = static_cast<float>(std::sin(static_cast<double>(a.pitch)));
    const float cy = static_cast<float>(std::cos(static_cast<double>(a.yaw))), sy = static_cast<float>(std::sin(static_cast<double>(a.yaw)));
    return {sy * cp, sp, cy * cp};
}

// turret angles that point from `gun` at `point`; toShip = world directions into the carrier's own axes             exe 0x8FDAF0
template <class Reg> inline PitchYaw turret_angles_to(const Vec3& point, const Vec3& gun, const Axes& toShip) {
    const Vec3 d = turned<Reg>(minus(point, gun), toShip);
    const float length = square_root(store(load<Reg>(d.x * d.x) + load<Reg>(d.y * d.y) + load<Reg>(d.z * d.z)));
    const float inverse = length > 0.0f ? 1.0f / length : 0.0f;
    PitchYaw a = angles_of<Reg>({d.x * inverse, d.y * inverse, d.z * inverse});
    a.yaw = -0.0f - a.yaw;
    return a;
}

// Elevation and bearing for a shell that falls (the low arc, g = 9.81, no air). false = out of range: 45 degrees.       exe 0x955630
// toShip: null = the angles stay in the world.
template <class Reg> inline bool gravity_arc(const Vec3& target, const Vec3& gun, float speed, const Axes* toShip, PitchYaw& turret) {
    const Vec3 gap = minus(target, gun);
    const float flat2 = store(load<Reg>(gap.z) * load<Reg>(gap.z) + load<Reg>(gap.x) * load<Reg>(gap.x));
    const float flat = square_root(flat2);
    const float length = length_at_least_tiny<Reg>(gap);
    PitchYaw a{0.0f, arc_tangent(gap.x / length, gap.z / length)};
    const Reg v = load<Reg>(speed);
    const float drop = store(load<Reg>(flat2) * constant<Reg>(9.8100004196166992) / (v * (v + v)));
    const float height = drop + gap.y;
    const float inner = store(load<Reg>(flat) * load<Reg>(flat) - load<Reg>(drop) * constant<Reg>(4.0) * load<Reg>(height));
    const bool reaches = !(0.0f > inner);
    if (reaches) {
        const Reg root = load<Reg>(square_root(inner));
        const float slope = store((load<Reg>(flat) - root) / (load<Reg>(drop) + load<Reg>(drop)));
        a.pitch = static_cast<float>(std::atan(static_cast<double>(slope)));
    } else a.pitch = 0.785398185f;
    if (toShip) a = angles_of<Reg>(turned<Reg>(direction_of(a), *toShip));
    turret = {wrap_angle(a.pitch), wrap_angle(-0.0f - a.yaw)};
    return reaches;
}

// ---------------------------------------------------------------------------------------------------------------- the gunners' mistakes
// A gun crew does not point exactly: its error drifts towards a new random error, which is drawn every few seconds.
struct AimError { float timeLeft, yaw, pitch, yawRate, pitchRate; };

// how long until the next new error; crews of a higher level correct themselves sooner. random = 3 .. 8 seconds           exe 0x902920, part
template <class Reg> inline float next_error_after(double random3to8, int32_t level) {
    return store(constant<Reg>(random3to8) * load<Reg>(ramp<Reg>(0.0f, 1.0f, 6.0f, 0.2f, static_cast<float>(level))));
}
// the size of the new error: part of the target's apparent size + a random angle, both by crew level
template <class Reg> inline float error_size(float fromTargetSize, double randomDegrees) {
    return store(constant<Reg>(randomDegrees) * load<Reg>(kPi) / constant<Reg>(180.0) + load<Reg>(fromTargetSize));
}
inline void start_new_error(AimError& e, float newYaw, float newPitch) {
    e.yawRate = (newYaw - e.yaw) / e.timeLeft;
    e.pitchRate = (newPitch - e.pitch) / e.timeLeft;
}
// the error moves on; it never points more than 25 m beside a target at `distance`
inline void drift_error(AimError& e, float dt, float distance) {
    e.yaw = e.yaw + e.yawRate * dt;
    e.pitch = dt * e.pitchRate + e.pitch;
    const float limit = 25.0f / distance;
    for (float* axis : {&e.yaw, &e.pitch}) {
        const float size = *axis > 0.0f ? *axis : -0.0f - *axis;
        if (!(size > limit)) continue;
        const float low = -0.0f - limit;
        if (low > *axis) *axis = low; else if (*axis > limit) *axis = limit;
        e.timeLeft = 1.0f;                                                  // and it turns back
        e.yawRate = e.yaw * -0.5f;
        e.pitchRate = -0.5f * e.pitch;
    }
}
inline PitchYaw with_error(PitchYaw wanted, const AimError& e) {
    const float yaw = angle_sum(wanted.yaw, e.yaw), pitch = angle_sum(wanted.pitch, e.pitch);
    return {0.0f > pitch ? pitch * 0.5f : pitch, yaw};
}
// may the gun fire: in 90 % of the range and within 5 degrees of the wanted angles
template <class Reg> inline bool worth_firing(float range, float distance, PitchYaw turret, PitchYaw wanted) {
    if (!(store(load<Reg>(range) * constant<Reg>(0.8999999761581421)) > distance)) return false;
    const float yaw = std::fabs(angle_difference(turret.yaw, wanted.yaw)), pitch = std::fabs(angle_difference(turret.pitch, wanted.pitch));
    return constant<Reg>(0.0872664675116539) > load<Reg>(pitch) + load<Reg>(yaw);
}

}  // namespace weapon64
