// formation.h - how planes fly in a squadron: keep apart, hold the place next to the leader, catch up with it, look whether a friend is in the way.
#pragma once
#include <cstdint>
#include "geometry.h"

namespace ai {
// ---- how hard the others push a plane aside
struct Neighbour { Vec3 place; int32_t rank; };                              // in the plane's own axes; rank = number in the squadron
struct Push { Vec3 both, strongest; };                                       // per axis: the pushes from both sides together, the size of the stronger one
// reach: further away nobody counts. gap: wanted room; who is closer counts as if at the gap, on the side the two ranks say
inline Push keepApart(const Neighbour* others, int count, int32_t rank, const Vec3& reach, const Vec3& gap) {
    struct Axis { float reach, gap, nearPlus, nearMinus; } axis[3] = {{reach.x, gap.x, reach.x, reach.x}, {reach.y, gap.y, reach.y, reach.y}, {reach.z, gap.z, reach.z, reach.z}};
    for (const Neighbour* o = others; o != others + count; ++o) {
        const float place[3] = {o->place.x, o->place.y, o->place.z};
        if (!(std::abs(place[0]) < reach.x && std::abs(place[1]) < reach.y && std::abs(place[2]) < reach.z)) continue;
        for (int k = 0; k < 3; ++k) {
            Axis& a = axis[k];
            const float away = std::abs(place[k]), least = a.gap > 0.0f ? away / a.reach * a.gap + 1.0f : 0.0f;
            const bool height = k == 1, plus = away < least ? (height ? o->rank > rank : o->rank < rank) : place[k] >= 0.0f;
            float& nearest = plus ? a.nearPlus : a.nearMinus;
            nearest = std::min(nearest, std::max(away, least));
        }
    }
    float both[3], strongest[3];
    for (int k = 0; k < 3; ++k) {
        const float plus = 1.0f - axis[k].nearPlus / axis[k].reach, minus = 1.0f - axis[k].nearMinus / axis[k].reach;
        both[k] = plus - minus;
        strongest[k] = std::max(plus, minus);
    }
    return {{both[0], both[1], both[2]}, {strongest[0], strongest[1], strongest[2]}};
}

// Near enough and pointing the same way: the plane holds its place by stick
inline bool isNearStation(const Vec3& plane, const Vec3& station, float nearDistance) { return distance(plane, station) < nearDistance; }
inline bool isSameWay(const Vec3& nose, const Vec3& leaderNose, float leastCosine) { return dot(nose, leaderNose) > leastCosine; }
// From the wanted speed to the squadron's. squadronShare = the least share any member asks for
inline float blendedSpeed(float wanted, float squadron, float distance, float nearDistance, float farDistance, float squadronShare) {
    return squadron + (wanted - squadron) * std::max(blend(nearDistance, 0.0f, farDistance, 0.5f, distance), squadronShare);
}

// ---- holding the place
struct Attitude { float heading, pitch, bank, slip, speed; };
struct Stick { float bank, pitch, yaw; };                                    // where the controls stand
struct FollowGains {                                                         // one set per kind of plane
    float closest;                                                           // catching up: never aim nearer than this
    float nearDistance;                                                      // up to here the plane holds its place by stick
    float offCourse, onCourse;                                               // cosines between which the speed goes from the leader's to the highest
    float chaseSpeed;                                                        // times the leader's speed, far behind
    float yawHeading, yawStick, yawSide, yawLeader;
    float pitchAngle, pitchStick, pitchHeight, pitchLeader;
    float bankAngle, bankStick, bankHeading, bankSlip;
    float gasDistance, gasSpeed;
};
struct StationInput {
    Attitude own, leader;
    Stick ownStick, leaderStick;
    Vec3 station;                                                            // the place, in the plane's own axes (like the next three)
    Vec3 leaderNose;                                                         // where the leader points
    Vec3 aim;                                                                // the point ahead of the place
    bool blocked;                                                            // a friend was seen in front
    Vec3 obstacle;                                                           // and where
    float topSpeed;
};
struct StationControls {
    float pitch, yaw;
    bool bankByStick;                                                        // gentle turns: stick; steep ones: the bank of the leader
    float bank, bankAngle;
    float gas, brake;
    float fromSpeed, fromDistance;                                           // the two parts of the throttle, kept for the next time
    bool blocked;
};
// so close and so alike that the plane simply does what its leader does
inline bool fliesInStep(const Attitude& own, const Attitude& leader, const Vec3& station) {
    const auto alike = [](float a, float b, float limit) { return std::abs(angleDifference(a, b)) < limit; };
    return dot(station, station) < 180.0f && alike(leader.pitch, own.pitch, 5.0f * kDegree) && alike(leader.bank, own.bank, 8.0f * kDegree) && alike(leader.heading, own.heading, 5.0f * kDegree) &&
           std::abs(leader.speed - own.speed) < 1.5f;
}
inline float softened(float v) {                                             // small differences count less; 5 -> 2, 10 -> 10
    const float size = std::abs(v);
    return size >= 10.0f ? v : size <= 5.0f ? v * 0.4f : std::copysign(size - (10.0f - size) * 0.6f, v);
}
inline StationControls holdStation(const StationInput& in, const FollowGains& k) {
    const Attitude &own = in.own, &leader = in.leader;
    StationControls out{};
    const float turn = angleDifference(leader.heading, own.heading), steepness = std::abs(leader.bank);
    const float level = blend(0.2f, 1.0f, 0.8f, 0.0f, steepness);            // 1 = the leader flies level, 0 = in a steep turn

    out.yaw = turn * level * k.yawHeading + (in.leaderStick.yaw - in.ownStick.yaw) * k.yawStick + in.station.x * k.yawSide + in.leaderNose.x * k.yawLeader;
    out.pitch = angleDifference(leader.pitch, own.pitch) * level * k.pitchAngle + (in.leaderStick.pitch * level - in.ownStick.pitch) * k.pitchStick +
                (in.station.y * k.pitchHeight + in.leaderNose.y * k.pitchLeader) * (0.4f + 0.6f * level);
    out.bank = angleDifference(leader.bank, own.bank) * k.bankAngle + (in.leaderStick.bank - in.ownStick.bank) * k.bankStick + turn * level * k.bankHeading +
               angleDifference(leader.slip, own.slip) * level * k.bankSlip;

    out.blocked = in.blocked;
    if (in.blocked && in.obstacle.z > 1.0f) {                                // steer away from the friend in front, if it is still there
        const float side = in.obstacle.x / in.obstacle.z, height = in.obstacle.y / in.obstacle.z;
        out.blocked = std::abs(side) < 0.15f && std::abs(height) < 0.15f;
        if (out.blocked) {
            out.yaw += limited(side * 30.0f, -1.2f, 1.2f);
            out.pitch += limited(height * 20.0f, -1.0f, 1.0f);
        }
    }
    if (steepness > 0.5f) {                                                  // a steep turn: more and more simply towards the point ahead
        const Vec3 way = unit(Vec3{in.aim.x, in.aim.y, std::max(in.aim.z, 80.0f)});
        out.yaw = blend(0.5f, out.yaw, 0.8f, limited(way.x * 8.0f, -1.0f, 1.0f), steepness);
        out.pitch = blend(0.5f, out.pitch, 0.8f, limited(way.y * 8.0f, -1.0f, 1.0f), steepness);
    }
    out.bankByStick = steepness < 0.75f;
    if (!out.bankByStick) out.bankAngle = wrapped(leader.bank - in.leaderStick.bank);

    out.fromSpeed = softened(leader.speed - own.speed) * k.gasSpeed;
    out.fromDistance = softened(in.station.z) * k.gasDistance;
    // full brake is allowed 30 km/h above the top speed, full gas up to 20 km/h below it
    const float least = blend(in.topSpeed - 20.0f / 3.6f, 1.0f, in.topSpeed + 30.0f / 3.6f, -1.0f, own.speed), throttle = std::max(out.fromDistance + out.fromSpeed, least);
    out.gas = limited(throttle, 0.0f, 1.0f);
    out.brake = limited(-throttle, 0.0f, 1.0f);
    return out;
}

// ---- catching up
struct ChaseInput {
    Vec3 own, ownNose, station, aim;                                         // aim = the point ahead of the place
    float leaderSpeed, cruiseSpeed, topSpeed;
};
struct ChaseOrder { float climb, reach, speed; };                            // metres up within so many metres ahead, and how fast
inline ChaseOrder catchUp(const ChaseInput& in, const FollowGains& k) {
    const auto onMap = [](const Vec3& v) { return Vec2{v.x, v.z}; };
    const Vec2 way = onMap(in.station - in.own);
    const float away = length(way), toAim = length(onMap(in.aim - in.own)), part = toAim > away ? away / toAim : 1.0f;
    const float height = in.station.y + (in.aim.y - in.station.y) * part;    // on the line from the place to the point ahead
    const float byDistance = blend(0.0f, in.leaderSpeed, k.nearDistance, k.chaseSpeed * std::max(in.leaderSpeed, in.cruiseSpeed), away);
    return {height - in.own.y, std::max(away, k.closest), blend(k.offCourse, byDistance, k.onCourse, in.topSpeed * 0.9f, dot(onMap(in.ownNose), unit(way)))};
}

// ---- is a friend in front of the squadron?
struct InTheWay { bool found; float offAxis, ahead; };                       // the one nearest to the line of flight
inline void lookAt(InTheWay& best, const Vec3& place, float gunRange, float gunCone) {      // place in the leader's axes
    if (!(place.z > 1.0f && place.z < gunRange * 1.2f)) return;
    const float off = length(Vec2{place.x, place.y}) / place.z;
    if (off < gunCone * 1.5f && (!best.found || off < best.offAxis)) best = {true, off, place.z};
}
// the leader in a gentle turn leaves room: how much the plane may lag, 1 = level flight, 0 = half a radian of bank
struct LagRoom { bool gentle; float value; };
inline LagRoom lagRoom(float leaderBank, bool leaderShoots) {
    const float bank = std::abs(leaderBank);
    return bank <= 0.5f && !leaderShoots ? LagRoom{true, 1.0f - 2.0f * bank} : LagRoom{false, 0.0f};
}
}  // namespace ai
