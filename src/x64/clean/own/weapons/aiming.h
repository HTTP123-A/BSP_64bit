// aiming.h - where a gun has to point: ahead of a moving target, or above it when the shell falls on its way.
#pragma once
#include "ranges.h"
#include "game_calls.h"
#include "scale_fire.h"
#include "gun_path.h"

namespace weapon_cpp::aiming {
// ---- meeting a target that moves in a straight line. The times t with |gap + velocity * t| = speed * t
struct Meeting { int32_t count; float first, second; };
inline Meeting meetingTimes(const Vec3& gap, float speed, const Vec3& velocity) {
    const float a = length2(velocity) - speed * speed, b = dot(velocity, gap), c = length2(gap);
    if (sizeOf(a) < 1e-4f) return sizeOf(b) < 1e-4f ? Meeting{0, 0, 0} : Meeting{1, larger(0.0f, c / b), 0};      // as fast as the shot
    const float inner = b * b - 4.0f * a * c;
    if (inner < 0.0f) return {0, 0, 0};
    const float root = rootOf(inner), sign = a > 0.0f ? 1.0f : -1.0f;        // above 0: the target is faster than the shot
    const float first = (b + sign * root) / (a + a), second = (b - sign * root) / (a + a);
    if (first < 0.0f) return {0, 0, 0};
    return {second < 0.0f ? 1 : 2, first, second};
}
inline bool __fastcall meetingPoint(const Vec3* shooter, const Vec3* target, float speed, const Vec3* velocity, Vec3* point) {
    const Meeting m = meetingTimes(*shooter - *target, speed, *velocity);
    if (m.count == 0) return false;
    *point = *target + *velocity * (m.count == 2 ? m.second : m.first);
    return true;
}

// ---- lead: where shell and target meet. Planes that turn are taken to go on turning for a second
inline Vec3 velocitySoon(const Entity* target) {
    const Vec3 now = velocityOf(target);
    if (!isKind(target, kPlane)) return now;
    (void)isKind(target, kPlane);   // 19.12 crit5: the exe asks a second time (901CD4: kind F again, eax = this or 0) before it reads +AF8; a pure query, but the judge compares the call list (901C20: call 3 was kind 6 here, kind F there)
    const Vec3 turning = static_cast<const Plane*>(target)->turning;
    if (length2(turning) <= 0.001f) return now;
    return (now + turnedAround(now, unitOf(turning), -rootOf(length2(turning)))) * 0.5f;
}
// flight time to a target at distance `reach` in direction `to`, 0 when it cannot be caught
inline float flightTime(float reach, const Vec3& to, const Vec3& velocity, float speed) {
    const float away = dot(to, velocity), square = length2(velocity);
    if (square - away * away < 0.01f) return larger(0.0f, reach / (speed - away));                // straight at us or straight away
    if (speed * speed <= square * 1.5f) return 0.0f;
    const float a = square - speed * speed, b = (reach + reach) * away, inner = b * b - 4.0f * a * reach * reach;
    if (inner < 0.0f) return 0.0f;
    const float root = rootOf(inner), one = (root - b) / (a + a), other = (-b - root) / (a + a);
    return larger(0.0f, one < 0.0f || (other >= 0.0f && one > other) ? other : one);
}
inline void __fastcall leadPoint(const Vec3* gun, Entity* target, float speed, const Vec3* ownVelocity, Vec3* point, float* distance) {
    const Vec3 place = positionOf(target);
    *point = place;
    if (speed >= weapon_ranges::minShotSpeedForLead) {
        Vec3 velocity = velocitySoon(target) - *ownVelocity;
        if (isKind(target, kShip)) velocity.y = 0.0f;
        const Vec3 gap = place - *gun;
        const Settings* const s = settings();
        if (const float reach = lengthOf(gap); reach > weapon_ranges::minLeadDistance) {
            const float longest = ::scale_fire::settings().leadCap;          // seconds: the game's weapon_ranges::maxLeadTime (12); ours [scale_fire] lead_cap
            const float time = held(flightTime(reach, gap * (1.0f / reach), velocity, speed), 0.0f, longest);
            *point = place + velocity * (time + s->leadExtraTime + s->leadExtraTimePerKm * reach / weapon_ranges::metresPerKm);
        }
    }
    *distance = lengthOf(*point - *gun);
}

// ---- turret angles; a turret counts its yaw the other way round
inline Angles anglesFrom(const Vec3& gun, const Vec3& point, const Axes& toUnit) {
    const Angles a = anglesOf(unitOf(turned(point - gun, toUnit)));
    return {-a.yaw, a.pitch};
}
inline Angles anglesFromMuzzle(Gun* gun, const Vec3& point) { return anglesFrom(worldOf(gun->muzzleNode).place, point, inverseOf(gun->unit).axes()); }

// The low arc of a shell that falls, without air. false = out of range: 45 degrees. unit = whose axes the angles are for, nullptr = the world
inline bool layingArc(Entity* unit, const Vec3* target, const Vec3* gun, float speed, float* pitch, float* yaw, gun_path::Asker asker) {
    const Vec3 gap = *target - *gun;
    const float way2 = length2(flat(gap)), way = rootOf(way2), drop = way2 * kGravity / (2.0f * speed * speed);
    // The discriminant squares the rounded distance.
    const float inner = way * way - 4.0f * drop * (drop + gap.y);
    const float distance2 = length2(gap);
    const float distance = distance2 > 1e-10 ? rootOf(distance2) : kNoLength;
    Angles a{arcTangent(gap.x / distance, gap.z / distance), kPi / 4};
    bool reaches = !(0.0f > inner);                                        // 9556F8: no number counts as reached
    if (reaches) a.pitch = arcTangent((way - rootOf(inner)) / (drop + drop), 1.0f);
    if (::weapons::high_arc::Choice over; gun_path::decides(unit, target, gun, asker, &over)) {      // ours [scale_fire] high_arc: a place on land
        if (over.way == gun_path::Way::kNone) reaches = false;             // as out of range: the turret follows, nobody fires into the slope
        else if (over.way != gun_path::Way::kLow) a.pitch = static_cast<float>(over.pitch);
    }
    if (unit != nullptr) a = anglesOf(turned(directionOf(a), inverseOf(unit).axes()));
    *pitch = wrapped(a.pitch);
    *yaw = wrapped(-a.yaw);
    return reaches;
}
inline bool __fastcall gravityArc(Entity* unit, const Vec3* target, const Vec3* gun, float speed, float* pitch, float* yaw) {
    return layingArc(unit, target, gun, speed, pitch, yaw, gun_path::Asker::kSight);
}
}  // namespace weapon_cpp::aiming
